// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <island/audio.hpp>
#include <island/midi.hpp>
#include <threads/shared.hpp>

#include "surfaces.hpp"

namespace SOUND::PLUGINS::SURFACES {

constexpr Float PEAK = 127.0f;
constexpr Float FULL = 32768.0f;
constexpr Whole ROOM = 1024;
constexpr Whole SPARED = 4 * ROOM;
constexpr Whole CHANNELS = 16;
constexpr Whole NUMBERS = 128;
constexpr Whole UNSENT = ~Whole{0};

struct Input {
  Whole rate = 0, channels = 0;
  AUDIO::Handle stream = AUDIO::INPUT::NONE;
  Whole lanes = 0;
  /// @brief Frames kept waiting behind each block: the device brings its own in
  /// larger steps than the host asks. Twice as many after each time it ran dry.
  Whole spare = 0;
  Flag dry = true;
  /// @brief The most that waited at a block in the last half second, which is
  /// just after the device brought some; and the count towards the next.
  THREADS::Shared<Whole> waits{0};
  Whole most = 0, seen = 0;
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
auto waits(void *instance) -> Whole;
auto sound(void *instance, const String &device, Whole lane) -> Flag;
auto speak(void *instance, const String &device, Whole lane) -> Flag;

}  // namespace SOUND::PLUGINS::SURFACES
