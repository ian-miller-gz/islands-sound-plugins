// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "voice.internal.hpp"
#include "../../core/clock/clock.hpp"

namespace {
using namespace SOUND::PLUGINS;

constexpr Float TURN = 4294967296.0f;

auto paced(const AUTOPAN::Effect &effect) -> Float {
  return effect.tempo > 0 ? effect.tempo : effect.rows[AUTOPAN::TEMPO];
}

}  // namespace

void SOUND::PLUGINS::AUTOPAN::hosted(
  Effect &effect, const AUDIO::PLUGIN::Event &event) {
  if (event.index != SOUND::PLUGIN::TRANSPORT::POSITION) {
    if (event.value > 0) effect.tempo = event.value;
    return settle(effect);
  }
  if (effect.rows[SYNC] <= 0) return;
  const Float turns = event.value * BEATS[Whole(effect.rows[DIVISION])];
  const Float along = turns - std::floor(turns);
  effect.lfo.phase = CORE::PHASE::Wheel(double(along) * double(::TURN));
}

void SOUND::PLUGINS::AUTOPAN::build(Effect &effect) {
  effect.smoother.time = SMOOTHING;
  CORE::MODULATOR::settle(effect.smoother, effect.rate);
  CORE::MODULATOR::jump(effect.smoother, 0);
  CORE::MODULATOR::reset(effect.lfo);
}

void SOUND::PLUGINS::AUTOPAN::settle(Effect &effect) {
  const Float *rows = effect.rows;
  const Float beats = BEATS[Whole(rows[DIVISION])];
  effect.lfo.wave = WAVES[Whole(rows[SHAPE])];
  effect.lfo.hertz = rows[RATE];
  effect.lfo.period =
    rows[SYNC] > 0 ? CORE::CLOCK::frames(::paced(effect), beats, effect.rate)
                   : 0;
  CORE::MODULATOR::settle(effect.lfo, effect.rate);
}
