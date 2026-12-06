// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "operator.hpp"

namespace SOUND::PLUGINS::OPERATOR {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Algorithm"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 1"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 1"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 1"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 2"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 2"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 2"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 3"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 3"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 3"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 4"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 4"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 4"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 5"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 5"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 5"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 6"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 6"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 6"), 4},
  {PLUGIN::PANEL::LFO, 6},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 1"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 2"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 3"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 4"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 5"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Operator 6"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Pitch Envelope"), 9},
  {PLUGIN::PANEL::VOICING, 3}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::OPERATOR
