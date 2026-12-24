// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "voice.internal.hpp"

namespace {
using namespace SOUND::PLUGINS;

constexpr Float TURN = 4294967296.0f;

auto beats(const AUTOPAN::Effect &effect) -> Float {
  return AUTOPAN::BEATS[Whole(effect.rows[AUTOPAN::DIVISION])];
}

void place(AUTOPAN::Effect &effect, Float at) {
  if (effect.rows[AUTOPAN::SYNC] <= 0) return;
  const Float turns = at * ::beats(effect);
  const Float along = turns - std::floor(turns);
  effect.lfo.phase = CORE::PHASE::Wheel(double(along) * double(::TURN));
}

}  // namespace

void SOUND::PLUGINS::AUTOPAN::hosted(
  Effect &effect, const AUDIO::PLUGIN::Event &event) {
  const Flag onward = CORE::CLOCK::onward(effect.clock, event);
  CORE::CLOCK::heard(effect.clock, event);
  if (event.index != SOUND::PLUGIN::TRANSPORT::POSITION) return settle(effect);
  if (!onward) ::place(effect, CORE::CLOCK::led(effect.clock, event.value));
}

void SOUND::PLUGINS::AUTOPAN::follow(Effect &effect) {
  const Flag back = effect.clock.apart && effect.rows[FOLLOW] > 0;
  CORE::CLOCK::follow(effect.clock, effect.rows[FOLLOW] > 0);
  if (back && effect.clock.rolling)
    ::place(effect, CORE::CLOCK::song(effect.clock));
}

void SOUND::PLUGINS::AUTOPAN::build(Effect &effect) {
  effect.smoother.time = SMOOTHING;
  CORE::MODULATOR::settle(effect.smoother, effect.rate);
  CORE::MODULATOR::jump(effect.smoother, 0);
  CORE::MODULATOR::reset(effect.lfo);
}

void SOUND::PLUGINS::AUTOPAN::settle(Effect &effect) {
  const Float *rows = effect.rows;
  effect.lfo.wave = WAVES[Whole(rows[SHAPE])];
  effect.lfo.hertz = rows[RATE];
  CORE::CLOCK::settle(
    effect.clock, rows[TEMPO], ::beats(effect), STRAIGHT, effect.rate);
  effect.lfo.period = rows[SYNC] > 0 ? effect.clock.frames : 0;
  CORE::MODULATOR::settle(effect.lfo, effect.rate);
}
