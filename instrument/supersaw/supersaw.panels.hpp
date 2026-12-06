// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "supersaw.hpp"

namespace SOUND::PLUGINS::SUPERSAW {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::OSCILLATOR, 2},
  {PLUGIN::PANEL::FILTER, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 4},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::VOICING, 3},
  {PLUGIN::PANEL::PITCH, 1},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::LFO, 4},
  {PLUGIN::PANEL::VOICING, 1},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::EFFECT, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::SUPERSAW
