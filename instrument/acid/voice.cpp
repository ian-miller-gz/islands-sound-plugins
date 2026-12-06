// SPDX-License-Identifier: AGPL-3.0-or-later
#include "voice.internal.hpp"
#include "acid.panels.hpp"

namespace {
using namespace SOUND::PLUGINS;

using Surface = CORE::TABLE::Surface<ACID::Synth, ACID::SHEET>;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  auto *synth = new ACID::Synth{.rate = rate, .channels = channels};
  CORE::TABLE::rest(ACID::SHEET, synth->rows);
  ACID::settle(*synth);
  return synth;
}

auto meter(void *instance) -> Float {
  return CORE::BLOCK::read(static_cast<ACID::Synth *>(instance)->meter);
}

void destroy(void *instance) { delete static_cast<ACID::Synth *>(instance); }

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = ACID::render,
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
  {.name = "acid",
   .type = "instrument",
   .voicing = SOUND::PLUGIN::MONO,
   .surface = &surface,
   .panels = ACID::PANELS});

}  // namespace
