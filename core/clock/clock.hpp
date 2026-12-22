// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../../plugin.hpp"

namespace SOUND::PLUGINS::CORE::CLOCK {

constexpr Float MINUTE = 60.0f;
constexpr Float SLOWEST = 1.0f;
constexpr Float LOOSEST = 0.9f;

struct Clock {
  Whole rate = 0;
  Float frames = 0;
  Float swing = 0;
  Float left = 0;
  Whole step = 0;
  Flag running = false;
  Flag hosted = false, rolling = false;
  Flag keyed = false;
  Flag apart = false;
  Float tempo = 0;
  Float own = 0;
  Float division = 0;
  Float beats = 0;
  Whole since = 0;
};

struct Edge {
  Whole offset = 0;
  Whole step = 0;
};

auto frames(Float tempo, Float division, Whole rate) -> Float;
void settle(Clock &clock, Float tempo, Float division, Float swing, Whole rate);
auto length(const Clock &clock, Whole step) -> Float;
auto position(const Clock &clock) -> Float;

auto heard(Clock &clock, const AUDIO::PLUGIN::Event &event) -> Flag;

auto paced(const Clock &clock, Float own) -> Float;

void follow(Clock &clock, Flag following);
auto song(const Clock &clock) -> Float;
auto led(const Clock &clock, Float beats) -> Float;
auto onward(const Clock &clock, const AUDIO::PLUGIN::Event &event) -> Flag;

void run(Clock &clock);
void stop(Clock &clock);
void reset(Clock &clock);

void pass(Clock &clock, Whole frames);

auto advance(Clock &clock, Whole frames, Edge *edges, Whole room) -> Whole;

}  // namespace SOUND::PLUGINS::CORE::CLOCK
