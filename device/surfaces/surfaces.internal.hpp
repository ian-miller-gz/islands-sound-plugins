// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <island/audio.hpp>
#include <island/midi.hpp>

#include "surfaces.hpp"

namespace SOUND::PLUGINS::SURFACES {

constexpr Float PEAK = 127.0f;
constexpr Float FULL = 32768.0f;
constexpr Whole ROOM = 1024;
constexpr Whole CHANNELS = 16;
constexpr Whole NUMBERS = 128;
constexpr Whole UNSENT = ~Whole{0};

struct Input {
  Whole rate = 0, channels = 0;
  AUDIO::Handle stream = AUDIO::INPUT::NONE;
  Whole lanes = 0;
  Whole lane = 0;
  Vector<AUDIO::Sample> scratch;
};

struct Output {
  Whole rate = 0, channels = 0;
  AUDIO::Handle stream = AUDIO::OUTPUT::NONE;
  Whole lanes = 0;
  Whole lane = 0;
  Vector<AUDIO::Sample> scratch;
};

struct Midiout {
  MIDI::Handle output = MIDI::OUTPUT::NONE;
  Whole last[CHANNELS][NUMBERS];
  Whole held[CHANNELS][NUMBERS] = {};
};

void heard(
  void *instance, AUDIO::PLUGIN::Sample *const *lanes, Whole frames,
  const AUDIO::PLUGIN::Event *events, Whole count);
void sounded(
  void *instance, AUDIO::PLUGIN::Sample *const *lanes, Whole frames,
  const AUDIO::PLUGIN::Event *events, Whole count);
void spoken(
  void *instance, AUDIO::PLUGIN::Sample *const *lanes, Whole frames,
  const AUDIO::PLUGIN::Event *events, Whole count);

auto speaking(Whole rate, Whole channels) -> void *;
void unspoken(void *instance);
void struck(Midiout &out, Whole channel, Whole key);
auto lifted(Midiout &out, Whole channel, Whole key) -> Flag;
void ended(Midiout &out);

auto hear(void *instance, const String &device, Whole lane) -> Flag;
auto sound(void *instance, const String &device, Whole lane) -> Flag;
auto speak(void *instance, const String &device, Whole lane) -> Flag;

}  // namespace SOUND::PLUGINS::SURFACES
