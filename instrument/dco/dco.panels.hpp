// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "dco.hpp"

namespace SOUND::PLUGINS::DCO {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 3},      {PLUGIN::PANEL::LFO, 1},
  {PLUGIN::PANEL::OSCILLATOR, 6}, {PLUGIN::PANEL::FILTER, 7},
  {PLUGIN::PANEL::OUTPUT, 1},     {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::LFO, 2},        {PLUGIN::PANEL::EFFECT, 1},
  {PLUGIN::PANEL::OUTPUT, 1},     {PLUGIN::PANEL::VOICING, 2},
  {PLUGIN::PANEL::VELOCITY, 2},   {PLUGIN::PANEL::VOICING, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::DCO
