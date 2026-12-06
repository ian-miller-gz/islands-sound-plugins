// SPDX-License-Identifier: AGPL-3.0-or-later
#include "voice.internal.hpp"
#include "machine.panels.hpp"

namespace {
using namespace SOUND::PLUGINS;

using Surface = CORE::TABLE::Surface<MACHINE::Machine, MACHINE::SHEET>;

auto create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  auto *machine = new MACHINE::Machine{.rate = rate, .channels = channels};
  CORE::TABLE::rest(MACHINE::SHEET, machine->rows);
  CORE::PERCUSSION::HYBRID::build(machine->hat, rate);
  CORE::PERCUSSION::HYBRID::build(machine->cymbal, rate);
  MACHINE::settle(*machine);
  return machine;
}

auto meter(void *instance) -> Float {
  return CORE::BLOCK::read(static_cast<MACHINE::Machine *>(instance)->meter);
}

void destroy(void *instance) {
  delete static_cast<MACHINE::Machine *>(instance);
}

const AUDIO::PLUGIN::Plug surface = {
  .create = create,
  .render = MACHINE::render,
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
  {.name = "machine",
   .type = "instrument",
   .voicing = SOUND::PLUGIN::POLY,
   .surface = &surface,
   .panels = MACHINE::PANELS});

}  // namespace
