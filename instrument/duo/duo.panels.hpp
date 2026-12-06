// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "duo.hpp"

namespace SOUND::PLUGINS::DUO {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 1"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 2"), 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Pulse"), 3},
  {PLUGIN::PANEL::MIXER, 3},
  {PLUGIN::PANEL::LFO, 6},
  {PLUGIN::PANEL::FILTER, 9},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Envelope 2"), 2},
  {PLUGIN::PANEL::OUTPUT, 4},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::VOICING, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::DUO
