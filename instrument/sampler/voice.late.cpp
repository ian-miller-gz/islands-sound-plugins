// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "voice.internal.hpp"

namespace {
constexpr Float FULL = 1;
constexpr Float RISING = 0.0025f;
}  // namespace

void SOUND::PLUGINS::SAMPLER::enter(const Synth &synth, Voice &voice) {
  const Clip &clip = synth.clips[voice.clip];
  const Flag waited = std::exchange(voice.waits, !clip.stands.load());
  voice.region = region(synth, clip, voice.held);
  if (!waited || voice.waits) return;
  voice.rise = 0;
  const Float start = Float(voice.region.start);
  const Float span = Float(voice.region.end) - start;
  if (voice.region.wraps && voice.along > start + span)
    voice.along = start + std::fmod(voice.along - start, span);
}

auto SOUND::PLUGINS::SAMPLER::risen(const Synth &synth, Voice &voice) -> Float {
  if (voice.waits || voice.rise >= ::FULL) return ::FULL;
  const Float step = ::FULL / (::RISING * Float(synth.rate));
  return std::exchange(voice.rise, voice.rise + step);
}
