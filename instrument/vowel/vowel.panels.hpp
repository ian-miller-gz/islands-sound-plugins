// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "vowel.hpp"

namespace SOUND::PLUGINS::VOWEL {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 5},
  {PLUGIN::PANEL::LFO, 3},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 4},
  {PLUGIN::PANEL::VOICING, 4},
  {PLUGIN::PANEL::OUTPUT, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::VOWEL
