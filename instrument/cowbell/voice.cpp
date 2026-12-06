// SPDX-License-Identifier: AGPL-3.0-or-later
#include "voice.internal.hpp"
#include "cowbell.panels.hpp"

namespace {
using namespace SOUND::PLUGINS;

using Surface = CORE::TABLE::Surface<COWBELL::Voice, COWBELL::SHEET>;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  auto *voice = new COWBELL::Voice{.rate = rate, .channels = channels};
  CORE::TABLE::rest(COWBELL::SHEET, voice->rows);
  COWBELL::settle(*voice);
  return voice;
}

auto meter(void *instance) -> Float {
  return CORE::BLOCK::read(static_cast<COWBELL::Voice *>(instance)->meter);
}

void destroy(void *instance) { delete static_cast<COWBELL::Voice *>(instance); }

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = COWBELL::render,
  .meter = meter,
  .destroy = destroy,
  .parameters = Surface::parameters,
  .name = Surface::name,
  .reading = Surface::reading,
  .held = Surface::held,
  .control = Surface::control,
  .ins = {{AUDIO::PLUGIN::Port::NOTES}, {AUDIO::PLUGIN::Port::CONTROL}},
  .outs = {{AUDIO::PLUGIN::Port::AUDIO}}};

[[maybe_unused]] const Flag offered = SOUND::PLUGIN::offer(
  {.name = "cowbell",
   .type = "instrument",
   .voicing = SOUND::PLUGIN::MONO,
   .surface = &surface,
   .panels = COWBELL::PANELS});

}  // namespace
