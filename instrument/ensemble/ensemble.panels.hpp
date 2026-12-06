// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "ensemble.hpp"

namespace SOUND::PLUGINS::ENSEMBLE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::MIXER, 4},    {PLUGIN::PANEL::ENVELOPE, 2},
  {PLUGIN::PANEL::EFFECT, 3},   {PLUGIN::PANEL::LFO, 1},
  {PLUGIN::PANEL::PITCH, 2},    {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::ENVELOPE, 1}, {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::EFFECT, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::ENSEMBLE
