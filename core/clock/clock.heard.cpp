// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "clock.hpp"

namespace {
using Clock = SOUND::PLUGINS::CORE::CLOCK::Clock;

constexpr Float NEAR = 1.0e-3f;
constexpr Float REACH = 0.05f;
constexpr Float NOWHERE = -1.0f;

void place(Clock &clock, Float beats) {
  const Float steps = (beats < 0 ? 0 : beats) * clock.division;
  const Float next = std::ceil(steps - ::NEAR);
  clock.step = Whole(next);
  clock.left = next > steps ? (next - steps) * clock.frames : 0;
}

void stand(Clock &clock, Float beats) {
  clock.beats = beats;
  clock.since = 0;
}

}  // namespace

auto SOUND::PLUGINS::CORE::CLOCK::heard(
  Clock &clock, const AUDIO::PLUGIN::Event &event) -> Flag {
  if (event.kind != AUDIO::PLUGIN::Event::TRANSPORT) return false;
  clock.hosted = true;
  if (event.index == SOUND::PLUGIN::TRANSPORT::POSITION) {
    if (!onward(clock, event)) ::place(clock, led(clock, event.value));
    ::stand(clock, event.value);
    return true;
  }
  ::stand(clock, clock.rolling ? song(clock) : ::NOWHERE);
  clock.rolling = event.index == SOUND::PLUGIN::TRANSPORT::PLAYING;
  if (event.value > 0) clock.tempo = event.value;
  return true;
}

auto SOUND::PLUGINS::CORE::CLOCK::paced(const Clock &clock, Float own)
  -> Float {
  return clock.hosted && !clock.apart && clock.tempo > 0 ? clock.tempo : own;
}

void SOUND::PLUGINS::CORE::CLOCK::follow(Clock &clock, Flag following) {
  const Flag back = clock.apart && following;
  clock.apart = !following;
  if (back && clock.rolling && !clock.keyed) ::place(clock, song(clock));
}

auto SOUND::PLUGINS::CORE::CLOCK::song(const Clock &clock) -> Float {
  if (clock.rate == 0) return clock.beats;
  const Float seconds = Float(clock.since) / Float(clock.rate);
  return clock.beats + seconds * clock.tempo / MINUTE;
}

auto SOUND::PLUGINS::CORE::CLOCK::led(const Clock &clock, Float beats)
  -> Float {
  if (!clock.apart || clock.tempo <= 0) return beats;
  return beats * clock.own / clock.tempo;
}

auto SOUND::PLUGINS::CORE::CLOCK::onward(
  const Clock &clock, const AUDIO::PLUGIN::Event &event) -> Flag {
  if (event.index != SOUND::PLUGIN::TRANSPORT::POSITION) return false;
  return clock.apart && clock.rolling &&
         std::abs(event.value - song(clock)) < ::REACH;
}
