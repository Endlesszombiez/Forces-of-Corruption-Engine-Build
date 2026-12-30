"""Negative controls for the private campaign continuation verifier."""
from pathlib import Path
import struct
import tempfile
import unittest

from campaign_continuation import Leg, control, journey, state


class Continuation(unittest.TestCase):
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
