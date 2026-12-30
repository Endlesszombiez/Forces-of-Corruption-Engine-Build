"""Synthetic log and binary controls for the private Origin transit verifier."""
from pathlib import Path
import struct
import tempfile
import unittest

from campaign_transit import Transit


ROUTE = '5,1,1/8,3,3'
CONTROL = 'Fork post-load controls complete: options_roundtrip=1 planet_click=1 planet=9 update=30\n'
SAVE = 'origin-transit-probe-state.bin'
BASE = 'save-probe-state.bin'
OLD = 'ForkContinuation.PetroglyphFoC64Save'
NEW = 'ForkCampaignProbe.PetroglyphFoC64Save'


def snapshot(frame, planet):
    return (struct.pack('<IIfI', 0x46534e31, frame, 12000, 6) +
            b''.join(struct.pack('<IIIi', 40+i, 70+i, planet, 1) for i in range(6)))


def sample(phase, frame, x, y=-10, z=0):
    return (f'Fork Origin transit: phase={phase} fleet=67 type=4000000000 owner=1 home=5 target=8 '
            f'frame={frame} x={x:.6f} y={y:.6f} z={z:.6f} members=6\n')


def drag(origin, target):
    route = f'origin={origin} destination={target} '
    return (f'Fork fleet drag request: fleet=67 {route}update=30 application_active=0\n'
            'Fork fleet drag queued: events_added=3 update=35\n'
            f'Fork fleet drag departure verified: {route}update=35\n')


def restore(frame):
    return f'Fork load state restored: saved_frame={frame} restored_frame={frame+1} credits=12000.00 units=6\n'


def elapsed(frame):
    return f'Fork campaign loop: stage=UpdateReturned updates=600 mode_frame={frame}\n'


class TransitTest(unittest.TestCase):
    def setUp(self):
        build = Path(__file__).resolve().parents[1] / 'build'
        build.mkdir(exist_ok=True)
        temp = tempfile.TemporaryDirectory(dir=build)
        self.addCleanup(temp.cleanup)
        self.prior, self.writer, self.reader = [
            Path(temp.name) / name / 'EngineFork/FoC' for name in ('prior', 'writer', 'reader')]
        for root in (self.prior, self.writer, self.reader):
            directory = root / 'userdata/Save'
            directory.mkdir(parents=True)
            (directory / OLD).write_bytes(b'old')
            if root != self.prior:
                (directory / NEW).write_bytes(b'new')
        self.save = Transit(True, 5, 8)
        self.load = Transit(False, 5, 8)
        self.initial = snapshot(100, 5)
        self.flight = snapshot(150, 0x3fffff)
        (self.prior / self.save.snapshot).write_bytes(self.initial)
        (self.writer / BASE).write_bytes(self.initial)
        (self.writer / SAVE).write_bytes(self.flight)
        (self.reader / BASE).write_bytes(self.flight)
        (self.prior.parent.parent / 'campaign.log').write_text(f'Fork continuation planets: saved={ROUTE}\n')
        self.written = (
            'Fork load dialog opened: rows=1 row=0 title=ForkContinuation title_match=1 update=5\n'
            'Fork save load returned: result=1\n'
            f'Fork continuation planets: restored={ROUTE}\n' + restore(100) + CONTROL + drag(5, 8) +
            f'Fork transit control: phase=saved route={ROUTE}\n'
            'Fork save state snapshot: mode_frame=150 credits=12000.00 units=6\n' + sample('saved', 150, 100) +
            f'Fork save file verified: native_result=1 metadata_match=1 bytes=3 path={self.writer / "userdata/Save" / NEW}\n'
            'Fork save dialog complete: ui_open=1 populated_list=1 escape_close=1 resumed=1 update=70\n' +
            sample('moving', 160, 110) + sample('docked', 210, 180) + elapsed(401))
        (self.writer.parent.parent / 'campaign.log').write_text(self.written)
        self.loaded = (
            'Fork load dialog opened: rows=2 row=1 title=ForkCampaignProbe title_match=1 update=5\n'
            'Fork save load returned: result=1\n'
            f'Fork transit control: phase=restored route={ROUTE}\n' + sample('restored', 151, 100) +
            restore(150) + sample('moving', 153, 100, z=6) + sample('docked', 215, 183, -6) +
            CONTROL + drag(8, 5) +
            'Fork fleet drag arrival verified: origin=8 destination=5 units=6 queued_update=30 update=135\n'
            'Fork post-load fleet travel complete: origin=8 destination=5 units=6 update=135\n'
            'Fork load game complete: state_match=1 resumed=1 update=135\n' + elapsed(451))

    def test_configuration(self):
        self.assertEqual((self.save.snapshot, self.save.title), ('continuation-probe-state.bin', 'ForkContinuation'))
        self.assertEqual((self.load.snapshot, self.load.title), (SAVE, 'ForkCampaignProbe'))
        env = {}
        self.save.configure(env, self.prior.parent.parent)
        self.assertEqual(env, dict(EAW_FORK_CAMPAIGN_TRANSIT='save', EAW_FORK_CAMPAIGN_RETURN='8',
                                   EAW_FORK_CAMPAIGN_CONTINUATION='load', EAW_FORK_CAMPAIGN_CONTROL=ROUTE,
                                   EAW_FORK_SAVE_GAME='1', EAW_FORK_TRANSIT_DELAY='25'))
        self.load.configure(env, self.writer.parent.parent)
        self.assertEqual(env, dict(EAW_FORK_CAMPAIGN_TRANSIT='load', EAW_FORK_CAMPAIGN_RETURN='5'))
        for delay in (10, 95):
            Transit(True, 5, 8, delay).configure(env, self.prior.parent.parent)
            self.assertEqual(env['EAW_FORK_TRANSIT_DELAY'], str(delay))
        for args in ((5, 8, 9), (5, 8, 96), (0, 8), (5, 5), (5, 0x3fffff), (6, 8), (5, 9)):
            with self.assertRaises(RuntimeError):
                Transit(True, *args).configure({}, self.prior.parent.parent)

    def test_both_processes(self):
        self.save.verify(self.prior, self.writer, self.written)
        self.load.verify(self.writer, self.reader, self.loaded)
        for leg, text, frame in ((self.save, self.written, 401), (self.load, self.loaded, 451)):
            self.assertFalse(leg.finished(text.replace(elapsed(frame), elapsed(frame-1))))
            self.assertFalse(leg.finished(text.replace('phase=docked', 'phase=moving')))
            self.assertFalse(leg.finished(text.replace('dialog complete:', 'timeout:').replace('resumed=1', 'resumed=0')))

    def reject(self, writer, changes):
        leg, donor, root, report = ((self.save, self.prior, self.writer, self.written) if writer
                                    else (self.load, self.writer, self.reader, self.loaded))
        for original, changed in changes:
            with self.subTest(writer=writer, original=original, changed=changed):
                self.assertIn(original, report)
                with self.assertRaises(RuntimeError):
                    leg.verify(donor, root, report.replace(original, changed, 1))

    def test_invalid_orders(self):
        for write in (True, False):
            self.reject(write, [('title_match=1', 'title_match=0'), ('result=1', 'result=0'),
                                ('credits=12000.00', 'credits=2000.00'), ('members=6', 'members=5'),
                                ('fleet=67', 'fleet=66'), ('owner=1', 'owner=2'), ('type=4000000000', 'type=10'),
                                ('home=5', 'home=6'), ('target=8', 'target=7'), ('route=' + ROUTE, 'route=5,1,1/8,2,2'),
                                ('application_active=0', 'application_active=1'),
                                ('events_added=3', 'events_added=0'), ('queued: events_added=3 update=35', 'queued: events_added=3 update=29'),
                                (CONTROL, CONTROL + drag(5, 8)), (CONTROL, ''), ('planet_click=1', 'planet_click=0')])
        self.reject(True, [('restored_frame=101', 'restored_frame=106'), ('mode_frame=401', 'mode_frame=400'),
                           ('mode_frame=150 credits=12000.00', 'mode_frame=150 credits=10000.00'),
                           ('phase=saved', 'phase=restored'), ('frame=150 x=', 'frame=149 x='),
                           ('update=70', 'update=54'), ('bytes=3', 'bytes=2'), ('metadata_match=1', 'metadata_match=0'),
                           (NEW, OLD), (drag(5, 8), drag(8, 5)), (elapsed(401), 'Fork load game complete: state_match=1 resumed=1\n' + elapsed(401)),
                           (sample('moving', 160, 110), sample('moving', 160, 105))])
        self.reject(False, [('rows=2', 'rows=1'), ('ForkCampaignProbe', 'ForkContinuation'), ('state_match=1', 'state_match=0'),
                            ('queued_update=30', 'queued_update=35'), ('origin=8', 'origin=9'), ('resumed=1', 'resumed=0'),
                            (CONTROL, 'Fork save file verified: native_result=1\n' + CONTROL),
                            (sample('docked', 215, 183, -6) + CONTROL, CONTROL + sample('docked', 215, 183, -6)),
                            (sample('moving', 153, 100, z=6), sample('moving', 153, 100, z=5)),
                            ('frame=153', 'frame=151'), ('frame=215', 'frame=216'), ('x=183.', 'x=184.'),
                            ('x=100.', 'x=106.'), ('z=0.', 'z=nan'), ('frame=151 x=', 'frame=152 x=')])

    def test_identity_and_imports(self):
        for root, name, data in ((self.writer, BASE, snapshot(100, 8)), (self.writer, SAVE, snapshot(150, 8)),
                                 (self.writer, SAVE, self.flight.replace(struct.pack('<I', 40), struct.pack('<I', 50), 1)),
                                 (self.writer, SAVE, self.flight[:-16] + self.flight[16:32]),
                                 (self.reader, BASE, snapshot(150, 5)), (self.reader, BASE, self.flight[:-1]),
                                 (self.writer, 'userdata/Save/' + OLD, b'damaged'),
                                 (self.reader, 'userdata/Save/' + OLD, b'damaged'),
                                 (self.reader, 'userdata/Save/' + NEW, b'damaged')):
            with self.subTest(root=root, name=name):
                path = root / name
                original = path.read_bytes()
                path.write_bytes(data)
                try:
                    with self.assertRaises(RuntimeError):
                        if root == self.writer:
                            self.save.verify(self.prior, root, self.written)
                        else:
                            self.load.verify(self.writer, root, self.loaded)
                finally:
                    path.write_bytes(original)

    def test_fresh_process_requires_writer(self):
        for before, after in [('fleet=67', 'fleet=60'), ('type=4000000000', 'type=12'),
                              ('frame=210', 'frame=209'), ('x=100.', 'x=94.'), ('x=180.', 'x=177.'),
                              ('route=' + ROUTE, 'route=5,1,1/8,-1,3')]:
            with self.subTest(before=before):
                (self.writer.parent.parent / 'campaign.log').write_text(self.written.replace(before, after))
                with self.assertRaises(RuntimeError):
                    self.load.verify(self.writer, self.reader, self.loaded)


if __name__ == '__main__':
    unittest.main()
