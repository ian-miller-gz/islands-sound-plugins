// SPDX-License-Identifier: AGPL-3.0-or-later
#include "voice.internal.hpp"

namespace {
using namespace SOUND::PLUGINS;

using Surface = CORE::TABLE::Surface<AUTOPAN::Effect, AUTOPAN::SHEET>;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  auto *effect = new AUTOPAN::Effect;
  effect->rate = rate;
  effect->channels = channels;
  CORE::TABLE::rest(AUTOPAN::SHEET, effect->rows);
  AUTOPAN::build(*effect);
  AUTOPAN::settle(*effect);
  return effect;
}

auto meter(void *instance) -> Float {
  return CORE::BLOCK::read(static_cast<AUTOPAN::Effect *>(instance)->meter);
}

void destroy(void *instance) {
  delete static_cast<AUTOPAN::Effect *>(instance);
}

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = AUTOPAN::render,
  .meter = meter,
  .destroy = destroy,
  .parameters = Surface::parameters,
  .name = Surface::name,
  .reading = Surface::reading,
  .held = Surface::held,
  .control = Surface::control,
  .ins = {{AUDIO::PLUGIN::Port::AUDIO}, {AUDIO::PLUGIN::Port::CONTROL}},
  .outs = {{AUDIO::PLUGIN::Port::AUDIO}}};

[[maybe_unused]] const Flag offered = SOUND::PLUGIN::offer(
  {.name = "autopan",
   .type = "effect",
   .surface = &surface,
   .clocked = true,
   .pace = {.tempo = AUTOPAN::TEMPO, .follow = AUTOPAN::FOLLOW}});

}  // namespace

void SOUND::PLUGINS::AUTOPAN::apply(
  Effect &effect, const AUDIO::PLUGIN::Event &event) {
  if (event.kind == AUDIO::PLUGIN::Event::TRANSPORT)
    return hosted(effect, event);
  if (event.kind != AUDIO::PLUGIN::Event::CONTROLLER) return;
  if (event.index >= PARAMETERS) return;
  effect.rows[event.index] =
    CORE::TABLE::clamped(SHEET, event.index, event.value);
  if (event.index == FOLLOW) follow(effect);
  settle(effect);
}
