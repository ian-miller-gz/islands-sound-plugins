// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/audio.hpp>
#include <island/midi.hpp>
#include "surfaces.hpp"
#include "surfaces.internal.hpp"

namespace {
using namespace SOUND::PLUGINS;
using namespace SOUND::PLUGINS::SURFACES;

auto hearing(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  return new Input{.rate = rate, .channels = channels, .lanes = channels};
}
auto sounding(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  return new Output{.rate = rate, .channels = channels};
}

void unheard(void *instance) {
  auto *input = static_cast<Input *>(instance);
  if (input->stream != AUDIO::INPUT::NONE) AUDIO::INPUT::remove(input->stream);
  delete input;
}
void unsounded(void *instance) {
  auto *output = static_cast<Output *>(instance);
  if (output->stream != AUDIO::OUTPUT::NONE)
    AUDIO::OUTPUT::remove(output->stream);
  delete output;
}

auto parameters(void *) -> Whole { return 0; }
auto name(void *, Whole) -> String { return {}; }
auto reading(void *, Whole) -> String { return {}; }
auto held(void *, Whole) -> Float { return 0.0f; }
auto control(void *, Whole, AUDIO::PLUGIN::Control &) -> Flag { return false; }

const AUDIO::PLUGIN::Plug input = {
  .create = hearing,
  .render = SURFACES::heard,
  .meter = nullptr,
  .destroy = unheard,
  .parameters = parameters,
  .name = name,
  .reading = reading,
  .held = held,
  .control = control,
  .ins = {},
  .outs = {{AUDIO::PLUGIN::Port::AUDIO}}};
const AUDIO::PLUGIN::Plug output = {
  .create = sounding,
  .render = SURFACES::sounded,
  .meter = nullptr,
  .destroy = unsounded,
  .parameters = parameters,
  .name = name,
  .reading = reading,
  .held = held,
  .control = control,
  .ins = {{AUDIO::PLUGIN::Port::AUDIO}},
  .outs = {}};
const AUDIO::PLUGIN::Plug midiout = {
  .create = speaking,
  .render = SURFACES::spoken,
  .meter = nullptr,
  .destroy = unspoken,
  .parameters = parameters,
  .name = name,
  .reading = reading,
  .held = held,
  .control = control,
  .ins =
    {{AUDIO::PLUGIN::Port::NOTES},
     {AUDIO::PLUGIN::Port::CONTROL},
     {AUDIO::PLUGIN::Port::PROGRAM}},
  .outs = {}};

const SOUND::PLUGIN::Offer OFFERS[] = {
  {.name = INPUT,
   .type = "device",
   .surface = &input,
   .bind = hear,
   .waits = SURFACES::waits},
  {.name = OUTPUT, .type = "device", .surface = &output, .bind = sound},
  {.name = MIDIOUT,
   .type = "device",
   .surface = &midiout,
   .bind = speak,
   .clocked = true}};

[[maybe_unused]] const Flag offers =
  std::ranges::all_of(OFFERS, SOUND::PLUGIN::offer);

}  // namespace
