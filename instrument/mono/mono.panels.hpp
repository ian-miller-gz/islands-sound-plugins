// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "mono.hpp"

namespace SOUND::PLUGINS::MONO {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 4},      {PLUGIN::PANEL::LFO, 3},
  {PLUGIN::PANEL::OSCILLATOR, 8}, {PLUGIN::PANEL::FILTER, 5},
  {PLUGIN::PANEL::ENVELOPE, 4},   {PLUGIN::PANEL::VOICING, 2},
  {PLUGIN::PANEL::OUTPUT, 1},     {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::VOICING, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::MONO
