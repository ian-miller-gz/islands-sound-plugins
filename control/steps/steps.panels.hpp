// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "steps.hpp"

namespace SOUND::PLUGINS::STEPS {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PLAIN, PITCH},
  {PLUGIN::PANEL::PITCH, LENGTH},
  {PLUGIN::PANEL::VELOCITY, LENGTH},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Gate"), LENGTH},
  {PLUGIN::PANEL::PLAIN, PARAMETERS - FOLLOW}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::STEPS
