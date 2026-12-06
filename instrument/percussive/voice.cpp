// SPDX-License-Identifier: AGPL-3.0-or-later
#include "voice.internal.hpp"
#include "percussive.panels.hpp"

namespace {
using namespace SOUND::PLUGINS;

using Surface = CORE::TABLE::Surface<PERCUSSIVE::Machine, PERCUSSIVE::SHEET>;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  auto *machine = new PERCUSSIVE::Machine{.rate = rate, .channels = channels};
  CORE::TABLE::rest(PERCUSSIVE::SHEET, machine->rows);
  PERCUSSIVE::settle(*machine);
  return machine;
}

auto meter(void *instance) -> Float {
  return CORE::BLOCK::read(static_cast<PERCUSSIVE::Machine *>(instance)->meter);
}

void destroy(void *instance) {
  delete static_cast<PERCUSSIVE::Machine *>(instance);
}

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = PERCUSSIVE::render,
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
  {.name = "percussive",
   .type = "instrument",
   .voicing = SOUND::PLUGIN::POLY,
   .surface = &surface,
   .panels = PERCUSSIVE::PANELS});

}  // namespace
