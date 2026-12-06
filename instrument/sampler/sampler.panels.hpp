// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sampler.hpp"

namespace SOUND::PLUGINS::SAMPLER {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Sample"), 1},
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Playback"), 2},
  {PLUGIN::PANEL::ENVELOPE, 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Playback"), 5},
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::VOICING, 3},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::FILTER, 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 2},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::PITCH, 1},
  {PLUGIN::PANEL::LFO, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Playback"), 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::SAMPLER
