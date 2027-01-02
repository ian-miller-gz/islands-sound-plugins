// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/audio.hpp>
#include <island/midi.hpp>

#include "surfaces.internal.hpp"

namespace {
using namespace SOUND::PLUGINS;
using namespace SOUND::PLUGINS::SURFACES;

/// @brief Read up to ROOM frames onto the lanes from @p at on, or nowhere.
auto taken(
  Input &input, AUDIO::PLUGIN::Sample *const *lanes, Whole at, Whole frames)
  -> Whole {
  input.scratch.resize(std::min(frames, ROOM) * input.lanes);
  const Whole got = AUDIO::INPUT::read(input.stream, input.scratch);
  for (Whole frame = 0; lanes != nullptr && frame < got; ++frame)
    for (Whole channel = 0; channel < input.channels; ++channel) {
      const Whole lane = std::min(channel, input.lanes - 1);
      lanes[channel][at + frame] =
        Float(input.scratch[frame * input.lanes + lane]) / FULL;
    }
  return got;
}

void noted(Input &input, Whole waits, Whole frames) {
  input.most = std::max(input.most, waits);
  input.waits.store(std::max(input.most, input.waits.load()));
  input.seen += frames;
  if (input.seen < input.rate / 2) return;
  input.waits.store(input.most);
  input.most = input.seen = 0;
}

/// @brief What waits beyond the block and its spare is late sound: let go.
void trimmed(Input &input, Whole waits, Whole frames) {
  const Whole kept = frames + input.spare;
  if (waits <= kept + SPARED) return;
  for (Whole late = waits - kept; late > 0;) {
    const Whole got = ::taken(input, nullptr, 0, late);
    if (got == 0) return;
    late -= got;
  }
}

}  // namespace

void SOUND::PLUGINS::SURFACES::heard(
  void *instance, AUDIO::PLUGIN::Sample *const *lanes, Whole frames,
  const AUDIO::PLUGIN::Event *, Whole) {
  auto &input = *static_cast<Input *>(instance);
  for (Whole channel = 0; channel < input.channels; ++channel)
    std::fill_n(lanes[channel], frames, 0.0f);
  if (input.stream == AUDIO::INPUT::NONE) return;
  const Whole waits = AUDIO::GET::arrived(input.stream);
  input.spare = std::max(input.spare, frames);
  if (input.dry && waits < frames + input.spare) return;
  input.dry = false;
  ::trimmed(input, waits, frames);
  ::noted(input, std::min(waits, frames + input.spare + SPARED), frames);
  Whole at = 0;
  while (at < frames) {
    const Whole got = ::taken(input, lanes, at, frames - at);
    if (got == 0) break;
    at += got;
  }
  if (at == frames) return;
  input.dry = true;
  input.spare = std::min(input.spare * 2, SPARED);
}

void SOUND::PLUGINS::SURFACES::sounded(
  void *instance, AUDIO::PLUGIN::Sample *const *lanes, Whole frames,
  const AUDIO::PLUGIN::Event *, Whole) {
  auto &output = *static_cast<Output *>(instance);
  if (output.stream == AUDIO::OUTPUT::NONE || output.lanes == 0) return;
  const Whole room =
    std::min<Whole>(frames, output.scratch.capacity() / output.lanes);
  output.scratch.assign(room * output.lanes, 0);
  for (Whole frame = 0; frame < room; ++frame)
    for (Whole channel = 0; channel < output.channels; ++channel) {
      const Whole lane = std::min(output.lane + channel, output.lanes - 1);
      const Float held = std::clamp(lanes[channel][frame], -1.0f, 1.0f);
      output.scratch[frame * output.lanes + lane] =
        static_cast<AUDIO::Sample>(held * (FULL - 1.0f));
    }
  AUDIO::OUTPUT::feed(output.stream, output.scratch);
}

auto SOUND::PLUGINS::SURFACES::waits(void *instance) -> Whole {
  return static_cast<Input *>(instance)->waits.load();
}
