// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "subtractive.hpp"

namespace SOUND::PLUGINS::SUBTRACTIVE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::OSCILLATOR, 2},
  {PLUGIN::PANEL::FILTER, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 2},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::FILTER, 2},
  {PLUGIN::PANEL::VOICING, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::SUBTRACTIVE
