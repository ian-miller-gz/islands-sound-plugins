// SPDX-License-Identifier: AGPL-3.0-or-later
#include "voice.internal.hpp"

void SOUND::PLUGINS::PLUCK::render(
  void *instance, AUDIO::PLUGIN::Sample *const *lanes, Whole frames,
  const AUDIO::PLUGIN::Event *events, Whole count) {
  CORE::BLOCK::denormals();
  auto &synth = *static_cast<Synth *>(instance);
  const auto land = [&synth](const AUDIO::PLUGIN::Event &event) {
    apply(synth, event);
  };
  CORE::BLOCK::Cursor cursor;
  Float peak = 0;
  for (Whole frame = 0; frame < frames; ++frame) {
    CORE::BLOCK::due(cursor, events, count, frame, land);
    const CORE::STEREO::Pair pair = sound(synth);
    const Float volume = synth.rows[VOLUME] * HEADROOM;
    CORE::STEREO::pour(
      lanes, synth.channels, frame, {pair.left * volume, pair.right * volume});
    const Float size = CORE::BLOCK::loudest(lanes, synth.channels, frame);
    if (size > peak) peak = size;
  }
  CORE::BLOCK::rest(cursor, events, count, land);
  CORE::BLOCK::publish(synth.meter, CORE::BLOCK::clipped(peak));
}
