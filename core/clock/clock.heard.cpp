// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "clock.hpp"

namespace {
using Clock = SOUND::PLUGINS::CORE::CLOCK::Clock;

constexpr Float NEAR = 1.0e-3f;

void place(Clock &clock, Float beats) {
  const Float steps = (beats < 0 ? 0 : beats) * clock.division;
  const Float next = std::ceil(steps - ::NEAR);
  clock.step = Whole(next);
  clock.left = next > steps ? (next - steps) * clock.frames : 0;
}

}  // namespace

auto SOUND::PLUGINS::CORE::CLOCK::heard(
  Clock &clock, const AUDIO::PLUGIN::Event &event) -> Flag {
  if (event.kind != AUDIO::PLUGIN::Event::TRANSPORT) return false;
  clock.hosted = true;
  if (event.index == SOUND::PLUGIN::TRANSPORT::POSITION) {
    ::place(clock, event.value);
    return true;
  }
  clock.rolling = event.index == SOUND::PLUGIN::TRANSPORT::PLAYING;
  if (event.value > 0) clock.tempo = event.value;
  return true;
}

auto SOUND::PLUGINS::CORE::CLOCK::paced(const Clock &clock, Float own)
  -> Float {
  return clock.hosted && clock.tempo > 0 ? clock.tempo : own;
}
