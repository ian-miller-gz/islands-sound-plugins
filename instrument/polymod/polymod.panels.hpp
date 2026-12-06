// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "polymod.hpp"

namespace SOUND::PLUGINS::POLYMOD {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator A"), 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator B"), 8},
  {PLUGIN::PANEL::MIXER, 3},
  {PLUGIN::PANEL::FILTER, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 4},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::LFO, "Poly Mod"), 5},
  {PLUGIN::PANEL::LFO, 4},
  {PLUGIN::PANEL::VOICING, 4},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::VOICING, 2},
  {PLUGIN::PANEL::EFFECT, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::POLYMOD
