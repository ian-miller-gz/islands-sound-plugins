// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <island/audio.hpp>
#include <island/midi.hpp>

#include "surfaces.internal.hpp"

namespace {
using namespace SOUND::PLUGINS;
using namespace SOUND::PLUGINS::SURFACES;
using Event = AUDIO::PLUGIN::Event;

constexpr Whole UNSTATED = 0;
constexpr Whole HIGHEST = 127;
constexpr Whole CENTRE = 8192;
constexpr Whole BITS = 7;
constexpr Whole TOP = 2 * CENTRE - 1;

using Writer = auto (*)(Midiout &, const Event &, MIDI::Message &) -> Flag;

struct Row {
  Whole event = Event::NOTE_ON;
  Whole message = MIDI::Message::NOTE_ON;
  Writer writer = nullptr;
};

auto byte(Float value) -> Whole {
  return Whole(std::lround(std::clamp(value, 0.0f, Float(HIGHEST))));
}

auto lifted(Midiout &out, const Event &, MIDI::Message &message) -> Flag {
  message.kind = MIDI::Message::NOTE_OFF;
  return SURFACES::lifted(out, message.channel, message.first);
}

auto struck(Midiout &out, const Event &event, MIDI::Message &message) -> Flag {
  message.second = ::byte(event.value * PEAK);
  if (message.second == 0) return ::lifted(out, event, message);
  SURFACES::struck(out, message.channel, message.first);
  return true;
}

auto turned(Midiout &out, const Event &event, MIDI::Message &message) -> Flag {
  message.second = ::byte(event.value);
  Whole &last = out.last[message.channel][message.first];
  if (last == message.second) return false;
  last = message.second;
  return true;
}

auto chosen(Midiout &, const Event &, MIDI::Message &) -> Flag { return true; }

auto told(Midiout &out, const Event &event, MIDI::Message &) -> Flag {
  if (event.index == SOUND::PLUGIN::TRANSPORT::STOPPED) SURFACES::ended(out);
  return false;
}

auto bent(Midiout &, const Event &event, MIDI::Message &message) -> Flag {
  const Float centre = Float(CENTRE);
  const Float held = std::clamp(event.value, -1.0f, 1.0f);
  const Whole bend = std::min(TOP, Whole(std::lround(centre + held * centre)));
  message.first = bend & HIGHEST;
  message.second = bend >> BITS;
  return true;
}

constexpr Row ROWS[] = {
  {Event::NOTE_ON, MIDI::Message::NOTE_ON, struck},
  {Event::NOTE_OFF, MIDI::Message::NOTE_OFF, lifted},
  {Event::CONTROLLER, MIDI::Message::CONTROL, turned},
  {Event::PROGRAM, MIDI::Message::PROGRAM, chosen},
  {Event::BEND, MIDI::Message::BEND, bent},
  {Event::TRANSPORT, MIDI::Message::NOTE_OFF, told}};

auto channel(const Event &event) -> Whole {
  return event.channel < CHANNELS ? event.channel : UNSTATED;
}

void write(Midiout &out, const Event &event) {
  const Row *row = std::ranges::find(ROWS, event.kind, &Row::event);
  if (row == std::end(ROWS) || event.index > HIGHEST) return;
  MIDI::Message message = {
    .kind = row->message, .channel = ::channel(event), .first = event.index};
  if (row->writer(out, event, message)) MIDI::OUTPUT::send(out.output, message);
}

}  // namespace

void SOUND::PLUGINS::SURFACES::spoken(
  void *instance, AUDIO::PLUGIN::Sample *const *, Whole,
  const AUDIO::PLUGIN::Event *events, Whole count) {
  auto &out = *static_cast<Midiout *>(instance);
  if (out.output == MIDI::OUTPUT::NONE) return;
  for (Whole at = 0; at < count; ++at) ::write(out, events[at]);
}
