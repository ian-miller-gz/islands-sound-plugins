"""The step clock with the host's tempo and with its own: rate 48000, four
steps a beat, its own tempo 90, the host at 120 and then at 60."""
import pytest

OWN = 24  # 90 beats a minute, four steps a beat, four seconds
SONG = 32  # the same at 120
SLOW = 16  # the same at 60


@pytest.fixture(scope='module')
def clock(harness):
  return harness('clock')


def test_with_no_host_the_own_tempo_stands_either_way(clock):
  assert clock['bare'] == [OWN]
  assert clock['barely'] == [OWN]


def test_following_steps_at_the_hosts_tempo_through_a_change_and_stops(clock):
  assert clock['following'] == [SONG, SLOW, SONG + SLOW, 0]


def test_apart_keeps_its_own_tempo_and_place_through_a_change_and_stops(clock):
  assert clock['apart'] == [OWN, OWN, OWN + OWN, 0]


def test_a_locate_lands_on_the_hosts_beat(clock):
  assert clock['locate'] == [16 * 4, 4 * 4]


def test_a_locate_apart_lands_where_its_own_tempo_would_have_reached(clock):
  assert clock['relocate'] == [16 * 4 * 90 / 120, 4 * 4 * 90 / 120]


def test_back_to_following_lands_on_the_hosts_beat(clock):
  assert clock['rejoined'][0] == SONG
  assert clock['rejoined'][1] == pytest.approx(8, abs=1e-3)
