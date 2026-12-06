// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>
#include <island/midi.hpp>

#include "surfaces.internal.hpp"

namespace {
using namespace SOUND::PLUGINS;
using namespace SOUND::PLUGINS::SURFACES;

void off(const Midiout &out, Whole channel, Whole key) {
  if (out.output == MIDI::OUTPUT::NONE) return;
  MIDI::OUTPUT::send(
    out.output,
    {.kind = MIDI::Message::NOTE_OFF, .channel = channel, .first = key});
}

}  // namespace

auto SOUND::PLUGINS::SURFACES::speaking(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  auto *out = new Midiout{};
  std::fill_n(&out->last[0][0], CHANNELS * NUMBERS, UNSENT);
  return out;
}

void SOUND::PLUGINS::SURFACES::unspoken(void *instance) {
  auto *out = static_cast<Midiout *>(instance);
  SURFACES::ended(*out);
  if (out->output != MIDI::OUTPUT::NONE) MIDI::OUTPUT::remove(out->output);
  delete out;
}

void SOUND::PLUGINS::SURFACES::struck(Midiout &out, Whole channel, Whole key) {
  ++out.held[channel][key];
}

auto SOUND::PLUGINS::SURFACES::lifted(Midiout &out, Whole channel, Whole key)
  -> Flag {
  Whole &count = out.held[channel][key];
  if (count == 0) return false;
  return --count == 0;
}

void SOUND::PLUGINS::SURFACES::ended(Midiout &out) {
  for (Whole channel = 0; channel < CHANNELS; ++channel)
    for (Whole key = 0; key < NUMBERS; ++key)
      if (std::exchange(out.held[channel][key], 0) != 0)
        ::off(out, channel, key);
}
