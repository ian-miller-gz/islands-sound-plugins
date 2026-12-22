// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdio>

#include "../../core/clock/clock.hpp"

namespace {
using namespace SOUND::PLUGINS;
using CORE::CLOCK::Clock;
namespace TRANSPORT = SOUND::PLUGIN::TRANSPORT;

constexpr Whole RATE = 48000;
constexpr Float DIVISION = 4;
constexpr Float OWN = 90;
constexpr Float HOST = 120;
constexpr Float SLOW = 60;
constexpr Whole SECOND = RATE;
constexpr Whole ROOM = 64;

void settle(Clock &clock) {
  CORE::CLOCK::settle(clock, ::OWN, ::DIVISION, 0, ::RATE);
}

void told(Clock &clock, Whole state, Float tempo, Float beats) {
  const Whole kind = AUDIO::PLUGIN::Event::TRANSPORT;
  CORE::CLOCK::heard(clock, {kind, 0, state, tempo});
  ::settle(clock);
  CORE::CLOCK::heard(clock, {kind, 0, TRANSPORT::POSITION, beats});
}

auto stepped(Clock &clock, Whole frames) -> Whole {
  Whole count = 0;
  CORE::CLOCK::Edge edges[::ROOM];
  for (Whole frame = 0; frame < frames; ++frame)
    count += CORE::CLOCK::advance(clock, 1, edges, ::ROOM);
  return count;
}

auto made(Flag following) -> Clock {
  Clock clock;
  CORE::CLOCK::follow(clock, following);
  ::settle(clock);
  CORE::CLOCK::run(clock);
  return clock;
}

void alone(STRING::Hot name, Flag following) {
  Clock clock = ::made(following);
  std::printf("%s %zu\n", name, ::stepped(clock, 4 * ::SECOND));
}

void hosted(STRING::Hot name, Flag following) {
  Clock clock = ::made(following);
  ::told(clock, TRANSPORT::PLAYING, ::HOST, 0);
  std::printf("%s %zu", name, ::stepped(clock, 4 * ::SECOND));
  ::told(clock, TRANSPORT::PLAYING, ::SLOW, 8);
  const Whole slowed = ::stepped(clock, 4 * ::SECOND);
  std::printf(" %zu %zu", slowed, clock.step);
  ::told(clock, TRANSPORT::STOPPED, ::SLOW, 12);
  std::printf(" %zu\n", ::stepped(clock, ::SECOND));
}

void located(STRING::Hot name, Flag following) {
  Clock clock = ::made(following);
  ::told(clock, TRANSPORT::STOPPED, ::HOST, 0);
  ::told(clock, TRANSPORT::PLAYING, ::HOST, 16);
  std::printf("%s %zu", name, clock.step);
  ::stepped(clock, ::SECOND);
  ::told(clock, TRANSPORT::PLAYING, ::HOST, 4);
  std::printf(" %zu\n", clock.step);
}

void rejoined() {
  Clock clock = ::made(false);
  ::told(clock, TRANSPORT::PLAYING, ::HOST, 0);
  ::stepped(clock, 4 * ::SECOND);
  CORE::CLOCK::follow(clock, true);
  ::settle(clock);
  const Float song = CORE::CLOCK::song(clock);
  std::printf("rejoined %zu %.4f\n", clock.step, static_cast<double>(song));
}

}  // namespace

namespace SOUND::PLUGINS::HARNESS::CLOCK {

void run() {
  ::alone("bare", true);
  ::alone("barely", false);
  ::hosted("following", true);
  ::hosted("apart", false);
  ::located("locate", true);
  ::located("relocate", false);
  ::rejoined();
}

}  // namespace SOUND::PLUGINS::HARNESS::CLOCK
