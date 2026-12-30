"""Negative controls for the private campaign continuation verifier."""
from pathlib import Path
import struct
import tempfile
import unittest

from campaign_continuation import Leg, control, journey, scout_survivor, state
from test_scout_roundtrip import native_restore, phase


class Continuation(unittest.TestCase):
    def test_native_reader_fixups(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / 'userdata/Save').mkdir(parents=True)
            (root / 'userdata/Save/ForkPostbattle.PetroglyphFoC64Save').write_bytes(b'save')
            (root / 'logs').mkdir()
            log = root / 'logs/verbose-0.log'
            sequence = ('[load] begin slot=2 dialog=1\n[load] snapshot validated bytes=4\n'
                        '[load] reference fixups begin\n[load] reference fixups complete\n[load] result=1\n')
            log.write_text(sequence)
            native_restore(root, 'ForkPostbattle')
            for bad in (sequence * 2, sequence.replace('bytes=4', 'bytes=3'), sequence.replace('result=1', 'result=0'),
                        sequence.replace('[load] reference fixups complete\n', ''), sequence.replace('dialog=1', 'dialog=0')):
                log.write_text(bad)
                with self.assertRaises(RuntimeError):
                    native_restore(root, 'ForkPostbattle')

    def test_route(self):
        trip = ('Fork fleet drag request: fleet=18 origin=9 destination=12 update=10\n'
                'Fork fleet drag queued: events_added=3 update=11\n'
                'Fork fleet drag departure verified: origin=9 destination=12 update=12\n'
                'Fork fleet drag arrival verified: origin=9 destination=12 units=6 queued_update=10 update=20\n')
        self.assertTrue(journey(trip, 9, 12))
        for bad in (trip + trip, trip.replace('units=6', 'units=5'), trip.replace('update=20', 'update=12'),
                    trip.replace('events_added=3', 'events_added=0'), trip.replace('origin=9', 'origin=1', 1)):
            with self.assertRaises(RuntimeError):
                journey(bad, 9, 12)

    def test_controls(self):
        for saving in (False, True):
            leg = Leg(saving, 9)
            env = {}
            if saving:
                leg.configure(env)
                self.assertIn('EAW_FORK_SAVE_GAME', env)
            self.assertNotIn('EAW_FORK_DRAG_FLEET', env)
            report = ('Fork load state restored: saved_frame=99 restored_frame=100\n'
                      'Fork load game complete: state_match=1 resumed=1 update=50\n')
            if saving:
                report += 'Fork save dialog complete:\nFork continuation save complete:\n'
            def frames(delta):
                return ''.join(f'stage=UpdateReturned updates={i} mode_frame={100+i}\n' for i in (0, delta))
            length = 20 if saving else 300
            self.assertFalse(leg.finished(report + frames(length-1)))
            self.assertTrue(leg.finished(report + frames(length)))
            self.assertFalse(leg.finished(report.replace('state_match=1', 'state_match=0') + frames(length)))

    def test_control(self):
        info = 'Fork continuation planets: saved=5,1,1/8,0,2\n'
        self.assertEqual(control(info, 'saved', 5, 8), '5,1,1/8,0,2')
        for bad in ('', info + info, info.replace('5,1', '4,1'), info.replace('saved', 'restored')):
            with self.assertRaises(RuntimeError):
                control(bad, 'saved', 5, 8)

    def test_campaign_fleet(self):
        from test_campaign_cohort import sample
        units = [(7, 13, 5, 1), (8, 14, 5, 1), (5, 15, 5, 1)]
        report = ('Fork campaign cohort: phase=resumed fleet=8 planet=5 owner=1 members=1\n'
                  'Fork postbattle queues: phase=resumed space=0 land=0 active=-1\n'
                  'Fork postbattle roster: phase=resumed id=7 alive=1 type=13 owner=1 planet=5 parent=8\n'
                  'Fork postbattle fleet: phase=resumed unit=7 fleet=8 owner=1 orbit=5 registered=1 linked=1\n'
                  'Fork postbattle roster: phase=resumed id=8 alive=1 type=14 owner=1 planet=5 parent=5\n'
                  'Fork postbattle roster: phase=resumed id=5 alive=1 type=15 owner=1 planet=5 parent=4194303\n')
        self.assertEqual(sample(report, 'resumed', units), ('8', '5', '1', '1'))
        for old, new in [('members=1', 'members=2'), ('planet=5', 'planet=7'), ('parent=5', 'parent=8'),
                         ('owner=1', 'owner=0'), ('linked=1', 'linked=0'), ('type=13', 'type=15'),
                         ('active=-1', 'active=0')]:
            with self.assertRaises(RuntimeError):
                sample(report.replace(old, new, 1), 'resumed', units)

    def test_merged_cohort(self):
        from test_campaign_cohort import merged
        units = [(7, 13, 5, 1), (9, 18, 5, 1), (8, 14, 5, 1), (5, 15, 5, 1)]
        report = ('Fork fleet merge start: planet=5 from=6 into=8\n'
                  'Fork pre-merge ship: id=9 fleet=6 planet=5 owner=1\n'
                  'Fork pre-merge ship: id=7 fleet=8 planet=5 owner=1\n'
                  'Fork fleet slot order: action=3 planet=5 fleet=8 unit=6 slot=0 update=99\n'
                  'Fork merged ship: id=7 fleet=8 planet=5 owner=1\n'
                  'Fork merged ship: id=9 fleet=8 planet=5 owner=1\n'
                  'Fork fleet merge complete: planet=5 from=6 into=8 members=2 update=105\n'
                  'Fork cohort merge settled: from=6 into=8 members=2 frame=103 retired=1\n')
        merged(report, units, 104)
        for old, new in [('from=6', 'from=5'), ('fleet=6', 'fleet=8'), ('action=3', 'action=1'),
                         ('update=105', 'update=98'), ('retired=1', 'retired=0'), ('id=9', 'id=7'),
                         ('frame=103', 'frame=105'), ('owner=1', 'owner=2'), ('members=2', 'members=1')]:
            with self.assertRaises(RuntimeError):
                merged(report.replace(old, new, 1), units, 104)
        for bad in (units[1:], [units[0], *units], units[::-1]):
            with self.assertRaises(RuntimeError):
                merged(report, bad, 104)

    def test_scout_arrival(self):
        units = [(7, 13, 5, 1), (3, 14, 3, 2), (5, 15, 5, 1)]
        report = ('Fork postbattle queues: phase=loaded space=0 land=0 active=-1\n'
                  'Fork scout destination: phase=loaded id=5 owner=1 controller=1 frame=500\n'
                  'Fork postbattle roster: phase=loaded id=7 alive=1 type=13 owner=1 planet=5 parent=8\n'
                  'Fork postbattle fleet: phase=loaded unit=7 fleet=8 owner=1 orbit=5 registered=1 linked=1\n'
                  'Fork postbattle roster: phase=loaded id=3 alive=1 type=14 owner=2 planet=3 parent=4194303\n'
                  'Fork postbattle roster: phase=loaded id=5 alive=1 type=15 owner=1 planet=5 parent=4194303\n')
        self.assertEqual(phase(report, 'loaded', units)[:2], (1, 500))
        for old, new in [('linked=1', 'linked=0'), ('registered=1', 'registered=0'), ('owner=2', 'owner=1'),
                         ('planet=5', 'planet=3'), ('parent=4194303', 'parent=8'), ('active=-1', 'active=0')]:
            with self.assertRaises(RuntimeError):
                phase(report.replace(old, new, 1), 'loaded', units)

    def test_private_scout_order(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1] / 'build') as tmp:
            root = Path(tmp)
            data = struct.pack('<IIfI', 0x46534E31, 500, 1000, 2)
            data += struct.pack('<IIIiIIIi', 7, 13, 5, 1, 3, 14, 3, 2)
            path = root / 'save-probe-state.bin'
            for bad in (data[:-1], data + b'!', data[:16] + data[16:32] * 2,
                        data[:16] + struct.pack('<IIIi', 7, 0, 0x3fffff, -1) + data[32:]):
                path.write_bytes(bad)
                with self.assertRaises(RuntimeError):
                    scout_survivor(root)
            path.write_bytes(data)
            self.assertEqual(scout_survivor(root), 7)
            slot = root / 'userdata/Save/ForkArrival.PetroglyphFoC64Save'
            slot.parent.mkdir(parents=True)
            slot.touch()
            with self.assertRaises(RuntimeError):
                scout_survivor(root)

    def test_independent_observations(self):
        build = Path(__file__).resolve().parents[1] / 'build'
        build.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=build) as tmp:
            root = Path(tmp)
            data = struct.pack('<IIfI', 0x46534E31, 980, 12345.5, 6)
            data += b''.join(struct.pack('<IIIi', i, i+7, 9, 1) for i in range(1, 7))
            (root / 'state').write_bytes(data)
            self.assertEqual(state(root, 'state')[:3], (980, 12345.5, 9))
            donor = root / 'profile'
            evidence = donor / 'EngineFork/FoC'
            evidence.mkdir(parents=True)
            (evidence / 'continuation-probe-state.bin').write_bytes(data)
            (donor / 'campaign.log').write_text('Fork continuation planets: saved=9,1,1/3,0,2\n')
            env = {}
            Leg(False, 3).configure(env, donor)
            self.assertEqual(env['EAW_FORK_CAMPAIGN_CONTROL'], '9,1,1/3,0,2')
            self.assertNotIn('EAW_FORK_SAVE_GAME', env)
            self.assertNotIn('EAW_FORK_DRAG_FLEET', env)
            for corrupt in (data[:-1], data + b'!', data[:-16] + data[16:32],
                            data[:-8] + struct.pack('<Ii', 10, 1), b'BAD!' + data[4:]):
                (root / 'state').write_bytes(corrupt)
                with self.assertRaises(RuntimeError):
                    state(root, 'state')


if __name__ == '__main__':
    unittest.main()
