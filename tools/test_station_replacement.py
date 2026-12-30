import unittest

from test_combat import station_evidence


class StationReplacement(unittest.TestCase):
    def test_actual_query_and_tick_progress(self):
        verbose = ('mode=space frame=3660 sync=3660\n'
                   'produced ES_LEVEL_TWO_STARBASE_UPGRADE at SKIRMISH_EMPIRE_STAR_BASE_1.\n'
                   'mode=space frame=3690 sync=3690\n')
        play = ('Fork space victory query sync=3672 kind=22 player=1 candidates=3 survivors=1 passed=0\n'
                + ''.join(f'Fork tick interval sync={t} start=1 end=2\n' for t in range(3672, 3763)))
        self.assertEqual(station_evidence(play, verbose)['through'], 3762)
        for bad in (play.replace('3676', '3677'), play.replace('kind=22', 'kind=15'),
                    play.replace('survivors=1', 'survivors=4')):
            self.assertIsNone(station_evidence(bad, verbose))
        for bad in (verbose.replace('produced', 'ordered'), verbose.replace('3660', '3680'),
                    verbose.replace('3690', '3665')):
            self.assertIsNone(station_evidence(play, bad))
