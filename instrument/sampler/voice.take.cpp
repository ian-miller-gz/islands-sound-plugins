// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "voice.internal.hpp"

namespace {
using namespace SOUND;

auto standing(const Stock &stock) -> Flag {
  return !stock.take.lanes.empty() && !stock.take.lanes[0].empty();
}

auto found(const PLUGINS::SAMPLER::Clip &clip) -> const Stock * {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  if (clip.stock < stocks.size() && stocks[clip.stock].name == clip.name)
    return &stocks[clip.stock];
  const auto at = std::ranges::find(stocks, clip.name, &Stock::name);
  return at == stocks.end() ? nullptr : &*at;
}

void laid(PLUGINS::SAMPLER::Clip &clip, const Stock &stock) {
  if (stock.kind != KIND::AUDIO || !::standing(stock)) return;
  clip.lanes = stock.take.lanes;
  clip.stands.store(true);
}

}  // namespace

void SOUND::PLUGINS::SAMPLER::take(Synth &synth) {
  const Vector<Stock> &stocks = INVENTORY::held().stocks;
  for (Whole at = 0; at < stocks.size(); ++at) {
    const Stock &stock = stocks[at];
    if (stock.kind != KIND::AUDIO) continue;
    if (stock.take.path.empty() && !::standing(stock)) continue;
    Clip &clip = synth.clips.emplace_back();
    clip.name = stock.name;
    clip.stock = at;
    clip.ratio = Float(RATE) / Float(synth.rate);
    ::laid(clip, stock);
  }
}

void SOUND::PLUGINS::SAMPLER::supply(void *instance) {
  for (Clip &clip : static_cast<Synth *>(instance)->clips) {
    if (clip.stands.load()) continue;
    if (const Stock *stock = ::found(clip); stock != nullptr)
      ::laid(clip, *stock);
  }
}

auto SOUND::PLUGINS::SAMPLER::sounded(const Clip &clip)
  -> const Vector<Vector<Float>> & {
  static const Vector<Vector<Float>> none;
  return clip.stands.load() ? static_cast<const Samples::Held &>(clip.lanes)
                            : none;
}

auto SOUND::PLUGINS::SAMPLER::frames(const Clip &clip) -> Whole {
  const Vector<Vector<Float>> &lanes = sounded(clip);
  return lanes.empty() ? 0 : lanes[0].size();
}
