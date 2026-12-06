// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "channel.hpp"

namespace {
using namespace SOUND::PLUGINS;
using AUDIO::PLUGIN::Event;

constexpr Whole PASSED[] = {
  Event::NOTE_ON, Event::NOTE_OFF, Event::BEND, Event::PROGRAM};

auto clamped(Float value) -> Float {
  const Float most = static_cast<Float>(CHANNEL::CHANNELS);
  return std::round(
    value < CHANNEL::SAME ? CHANNEL::SAME
    : value > most        ? most
                          : value);
}

auto renumbered(const CHANNEL::Renumber &plug, Event event) -> Event {
  const Whole step = static_cast<Whole>(plug.out);
  if (plug.out != CHANNEL::SAME) event.channel = step - CHANNEL::FIRST;
  return event;
}

auto moved(CHANNEL::Renumber &plug, const Event &event, Event *out, Whole room)
  -> Whole {
  if (event.kind == Event::CONTROLLER) {
    if (event.index == CHANNEL::OUT) plug.out = ::clamped(event.value);
    return 0;
  }
  if (!std::ranges::contains(::PASSED, event.kind) || room == 0) return 0;
  out[0] = ::renumbered(plug, event);
  return 1;
}

auto answer(
  void *instance, const Event *events, Whole count, Event *out,
  Whole room) -> Whole {
  auto &plug = *static_cast<CHANNEL::Renumber *>(instance);
  Whole written = 0;
  for (Whole at = 0; at < count; ++at)
    written += ::moved(plug, events[at], out + written, room - written);
  return written;
}

const AUDIO::PLUGIN::Plug surface = {
  .create = CHANNEL::create,
  .render = nullptr,
  .meter = nullptr,
  .destroy = CHANNEL::destroy,
  .parameters = CHANNEL::SURFACE::parameters,
  .name = CHANNEL::SURFACE::name,
  .reading = CHANNEL::SURFACE::reading,
  .held = CHANNEL::SURFACE::held,
  .control = CHANNEL::SURFACE::control,
  .ins = {{AUDIO::PLUGIN::Port::NOTES}, {AUDIO::PLUGIN::Port::PROGRAM}},
  .outs = {{AUDIO::PLUGIN::Port::NOTES}, {AUDIO::PLUGIN::Port::PROGRAM}}};

[[maybe_unused]] const Flag offered = SOUND::PLUGIN::offer(
  {.name = "channel", .type = "notes", .surface = &surface, .answer = answer});

}  // namespace
