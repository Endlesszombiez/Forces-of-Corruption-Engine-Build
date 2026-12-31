"""Synthetic campaign transition traces. No game installation is required."""
import unittest

from scout_generations import cycle, dispatch, galactic, uploads, verify


def transition(reason, phase, generation, serial, submitted=0, busy=0, awaiting=0, attached=1):
    done = int(phase == 'after')
    return (f'Fork generation reason={reason} phase={phase} generation={generation} serial={serial} '
            f'thread=123 owner={123 if attached else 0} attached={attached} worker={attached} '
            f'submitted={submitted} reclaimed={submitted-busy} cancelled=0 outstanding={busy} busy={busy} '
            f'awaiting={awaiting} producing=0 capturing=0 uploads=0 failed=0 fault=0 exception=0 '
            f'drained={done} complete={done}\n')


def replay(serial, generation, inside=2):
    return (f'Fork present id={serial+10} sync=123 status=0 at={700+serial} draw=460 present=32 after=17 rgb=0\n'
            f'Fork replay sync=123 serial={serial} mode=worker draws=123 commands=456 bytes=12345 '
            f'queued=111 start=222 first_draw=333 last_draw=444 end=555 wait=123 status=0 errors=0 '
            f'producer=123 consumer=456 inside={inside} sample={380 if inside else 0} cpu=22242 '
            f'generation={generation} baseline=27 present_id={serial+10}\n')


def retirement(generation, total):
    return (f'Fork retirement generation={generation} submitted={total} reclaimed={total} '
            'cancelled=0 peak=1 unresolved=0 owner=123\n')


LOAD = transition('battle_load', 'before', 3, 0) + transition('battle_load', 'after', 4, 0)
TICK = 'Fork tick interval sync=124 start=360 end=600\n'
POP = transition('mode_pop', 'before', 4, 1, 1, 1)
RETURN = transition('mode_pop', 'after', 5, 1)
SHUTDOWN = 'Fork graphics shutdown: registered=0 device_refs=0\n'
TRACE = LOAD + replay(1, 4) + TICK + POP + retirement(4, 1) + RETURN + SHUTDOWN


def galaxy(serial, generation, submitted=1):
    return f'Fork galaxy id={serial+10} generation={generation} submitted={submitted}\n'


DIALOG = 'Fork load dialog opened: rows=3 row=1 title=ForkArrival title_match=1 update=1250\n'
CLEAR = transition('mode_clear', 'before', 3, 0) + transition('mode_clear', 'after', 4, 0)
RESTORE = 'Fork load state restored: saved_frame=674 restored_frame=675 credits=12000.00 units=3\n'
CLOSE = transition('mode_clear', 'before', 5, 2) + transition('mode_clear', 'after', 6, 2)
GALAXY = (DIALOG + CLEAR + 'Fork save load returned: result=1\n' + RESTORE + galaxy(2, 4)
          + replay(2, 4) + TICK + retirement(4, 1) + CLOSE + SHUTDOWN)


TACTICAL = 'Fork frame dispatch id=12 scheduled=1 requested=1 submitted=1 reason=scheduled\n'
SAMPLE = 'Fork resample sync=123 source=2 serial=3 present_id=13 worlds=0 quads=0 status=0 errors=0\n'
PRE = (galaxy(1, 3) + transition('battle_load', 'before', 3, 1, awaiting=1) + replay(1, 3, 0)
       + retirement(3, 1) + transition('battle_load', 'after', 4, 1))
BATTLE = (TACTICAL + replay(2, 4) + TICK + TACTICAL.replace('id=12', 'id=13')
          + transition('mode_pop', 'before', 4, 3, 1, 1, 1)
          + 'Fork frame storage serial=3 own=12345 pinned=12345\n'
          + replay(3, 4, 0).replace('Fork replay', SAMPLE + 'Fork replay')
          + retirement(4, 2) + transition('mode_pop', 'after', 5, 3))
POST = (galaxy(4, 5) + replay(4, 5, 0) + retirement(5, 1)
        + transition('mode_clear', 'before', 6, 4) + transition('mode_clear', 'after', 7, 4))
CYCLE = PRE + BATTLE + POST + SHUTDOWN


class ScoutGenerations(unittest.TestCase):
    def test_tactical_writer(self):
        from scout_generations import tactical_save
        from test_endpoint_assets import VALID, PAGE
        step = 'Fork fixed step sync=124 hz=30 credit=20 mode=2\n'
        paid = 'Fork display admission sync=124 sampled=199 credit=20\n'
        scene = VALID.replace(TICK, TACTICAL + step + TICK + paid)
        returned = 'Fork save file write returned: result=1\n'
        verify_file = 'Fork save file verified: native_result=1 metadata_match=1\n'
        markers = ('Fork scout save request: frame=761\nFork tactical snapshot: frame=761\n'
                   + returned + verify_file)
        resume = 'Fork tactical save complete: saved=761 resumed=791\nFork save dialog complete: resumed=1\n'
        post = TACTICAL.replace('id=12', 'id=13') + replay(3, 4, 0)
        close = CLOSE.replace('serial=2', 'serial=3')
        report = LOAD + returned + scene + markers + post + resume + retirement(4, 2) + close + SHUTDOWN
        result = tactical_save(report)
        self.assertEqual(result['retired'], {4: 2})
        self.assertEqual((result['before_save'], result['after_save']), (1, 1))
        self.assertEqual(result['admissions']['matched'], 1)
        with self.assertRaises(ValueError):
            verify(report)
        for old, new in ((verify_file, ''), (returned + verify_file, verify_file + returned),
                         (close, close.replace('mode_clear', 'mode_pop')), (resume, ''), (paid, ''),
                         (post + resume, resume + post), (post, post.replace('scheduled=1', 'scheduled=0')),
                         (PAGE, PAGE.replace('generation=4', 'generation=3')),
                         (post, post.replace('generation=4', 'generation=5')),
                         (retirement(4, 2), retirement(4, 3)), (post, galaxy(3, 4) + post)):
            with self.subTest(old=old), self.assertRaises((RuntimeError, ValueError)):
                tactical_save(report.replace(old, new, 1))

    def test_scout_resume(self):
        from unittest.mock import patch
        from scout_tactical import verify_resume

        def ping(frame):
            left = 630 - (frame - 761)
            return (f'Fork ping sample: frame={frame} station=9 tracked=1,2,3 present=0 '
                    f'clocks={left},{left},{left} totals=900,900,900 rate=30\n')

        report = (ping(761) + 'Fork scout save request: frame=761 team=8 source=5 left=630\n'
                  + 'Fork save file verified: native_result=1 metadata_match=1 bytes=1000\n')
        for frame in range(762, 792):
            report += (f'Fork fixed step sync={frame} hz=30 credit=0 mode=2\n'
                       f'Fork campaign loop: stage=UpdateReturned updates=1 sync_frame={frame} mode_frame={frame} '
                       'application_active=0\n' + ping(frame))
        report += 'Fork tactical save complete: saved=761 resumed=791 id=8\n'
        with patch('scout_tactical.report', return_value=report):
            verify_resume(None)
        for old, new in (('clocks=600', 'clocks=599'), ('sync_frame=777', 'sync_frame=778'),
                         ('sync=770', 'sync=769'), ('mode_frame=769', 'mode_frame=767'),
                         (ping(770), ''), (ping(763), ping(763).replace('1,2,3', '1,2,4')),
                         ('Fork save file', 'stage=UpdateReturned\nFork save file')):
            with self.subTest(old=old), self.assertRaises(RuntimeError), \
                    patch('scout_tactical.report', return_value=report.replace(old, new, 1)):
                verify_resume(None)

    def test_cold_tactical_reader(self):
        from scout_generations import tactical_restore
        from test_endpoint_assets import VALID, PAGE
        dialog = DIALOG.replace('ForkArrival', 'ForkTacticalProbe')
        loaded = 'Fork save load returned: result=1\n'
        restored = 'Fork tactical state restored: planet=40 frame=762 actor=82089 ships=2\n'
        step = 'Fork fixed step sync=124 hz=30 credit=20 mode=2\n'
        paid = 'Fork display admission sync=124 sampled=199 credit=20\n'
        done = 'Fork space tactical complete: planet=40 native_mode=SpaceMode\n'
        scene = VALID.replace(TICK, TACTICAL + step + TICK + paid)
        returned = 'Fork campaign loop: stage=RenderReturned updates=201 renders=11 sync_frame=123 mode_frame=762\n'
        first = TACTICAL.replace('id=12', 'id=11') + replay(1, 4, 0).replace('Fork replay', returned + restored + 'Fork replay')
        report = dialog + CLEAR + loaded + first + scene + done + retirement(4, 2) + CLOSE + SHUTDOWN
        result = tactical_restore(report)
        self.assertEqual(result['retired'], {4: 2})
        self.assertEqual(result['after_load'], 1)
        self.assertEqual(result['admissions']['matched'], 1)
        self.assertEqual(result['snapshots']['presented'], 1)
        for old, new in ((dialog, DIALOG), (restored, ''), (paid, ''), (TACTICAL, TACTICAL * 2),
                         (loaded + first, first + loaded), (CLEAR, ''), (CLOSE, ''), (returned, ''),
                         (first + scene, TACTICAL + first + scene.replace(TACTICAL, '')),
                         (PAGE, PAGE.replace('generation=4', 'generation=3')),
                         (TACTICAL, TACTICAL.replace('scheduled=1', 'scheduled=0')),
                         (retirement(4, 2), retirement(4, 3)), (done, done + scene),
                         (SHUTDOWN, 'Fork fallback sync=123 reason=arena\n' + SHUTDOWN)):
            with self.subTest(old=old), self.assertRaises((RuntimeError, ValueError)):
                tactical_restore(report.replace(old, new, 1))

    def test_tactical_snapshots(self):
        from scout_generations import tactical_snapshots
        from test_endpoint_assets import VALID, PAGE
        end = transition('mode_pop', 'after', 5, 2)
        report = LOAD + VALID + end
        self.assertEqual(tactical_snapshots(report)['presented'], 1)
        for bad in (PAGE + report, report + PAGE, report.replace('generation=4', 'generation=6', 1),
                    report.replace(PAGE, PAGE.replace('generation=4', 'generation=3')),
                    report.replace(PAGE, ''), report + end, VALID + end, LOAD + VALID):
            with self.assertRaises(RuntimeError):
                tactical_snapshots(bad)

    def test_sky_generation(self):
        from scout_generations import tactical_snapshots
        from test_endpoint_assets import VALID
        end = transition('mode_pop', 'after', 5, 2)
        report = LOAD + VALID + end
        pin = 'Fork sky materials serial=1 bound=1\n'
        for bad in [pin + report, report + pin, LOAD + pin + VALID + end,
                    LOAD + 'Fork sky program sync=123 serial=1 generation=3 planned=0\n' + VALID + end]:
            with self.assertRaises(RuntimeError):
                tactical_snapshots(bad)

    def test_display_admission(self):
        from scout_generations import tactical_snapshots
        from test_endpoint_assets import VALID, DRAW
        step = 'Fork fixed step sync=124 hz=30 credit=20 mode=2\n'
        paid = 'Fork display admission sync=124 sampled=199 credit=20\n'
        end = transition('mode_pop', 'after', 5, 2)
        report = LOAD + VALID.replace(TICK, TACTICAL + step + TICK + paid) + end
        proof = tactical_snapshots(report, require_admission=True)['admissions']
        self.assertEqual((proof['admitted'], proof['matched'], proof['example']['sync']), (1, 1, 123))
        for old, new in ((paid, ''), (step, ''), (paid, paid * 2), (TACTICAL, ''),
                         (paid, paid.replace('credit=20', 'credit=21')), (TACTICAL, TACTICAL.replace('12', '13')),
                         (step, step.replace('mode=2', 'mode=1')), (step, step.replace('hz=30', 'hz=0')),
                         (step, 'Fork mouse update returned: frame=123 application_active=0\n' + step),
                         (TICK + paid, paid + TICK), (DRAW, '')):
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                tactical_snapshots(report.replace(old, new, 1), require_admission=True)

    def test_movie_transitions(self):
        import re
        from scout_generations import tactical_snapshots
        from test_endpoint_assets import VALID, PAGE, LEASE
        from test_frame_overlap import replay as frame
        end = transition('mode_pop', 'after', 5, 2)
        first = frame(1, inside=0, sample=0).replace('at=701', 'at=105')
        for key, value in [('queued', 55), ('start', 65), ('first_draw', 75), ('last_draw', 85), ('end', 100)]:
            first = re.sub(rf'\b{key}=\d+', f'{key}={value}', first)
        upload = 'Fork movie upload serial=1 generation=4 width=10 height=10 bytes=400\n'
        receipt = 'Fork movie transition serial=2 sequence=7 prior=13 revision=14\n'
        veto = 'Fork scene miss sync=123 serial=1 reason=resource_write\n'
        prior = LEASE.replace('serial=2', 'serial=1')
        report = LOAD + VALID.replace(PAGE, PAGE + prior + upload + veto + first + receipt) + end
        self.assertEqual(tactical_snapshots(report)['movie_transitions'], dict(count=1, draws=1))
        for old, new in ((upload, ''), (veto, ''), (prior, ''), (receipt, receipt*2), ('prior=13', 'prior=12'),
                         (prior, prior.replace('sequence=7', 'sequence=6')), ('at=105', 'at=190'),
                         (first, first.replace('consumer=456', 'consumer=457')),
                         (first, 'Fork frame storage serial=1 own=10 pinned=10\n'+first)):
            with self.subTest(old=old), self.assertRaises((ValueError, RuntimeError)):
                tactical_snapshots(report.replace(old, new, 1))

    def test_cycle(self):
        # The last pre-battle frame and last tactical frame complete inside
        # their respective drains. Only the tactical frames prove overlap.
        stats = cycle(replay(0, 3).splitlines()[0] + '\n' + CYCLE)
        self.assertEqual((stats['before_battle'], stats['battle_presented'], stats['after_battle']), (1, 2, 1))
        self.assertEqual(stats['presented'], 4)
        self.assertEqual(stats['retired'], {3: 1, 4: 2, 5: 1})
        self.assertEqual((stats['overlapping_frames'], stats['inside_draws']), (1, 2))
        self.assertEqual(stats['example']['generation'], 4)
        only_galaxy = CYCLE.replace(replay(2, 4), replay(2, 4, 0)).replace(replay(4, 5, 0), replay(4, 5))
        with self.assertRaises(ValueError):
            cycle(only_galaxy)

    def test_cycle_fallback(self):
        fallback = 'Fork fallback sync=123 reason=QueryInterface\n'
        direct = fallback + galaxy(5, 5, 0) + replay(5, 5).splitlines()[0] + '\n'
        # A captured prefix consumes one query. The direct Present is not
        # another worker receipt, even when it shares the prior frame's sync.
        tail = POST.replace(retirement(5, 1), direct + retirement(5, 2)).replace('serial=4 thread', 'serial=5 thread')
        trace = CYCLE.replace(POST, tail)
        stats = cycle(trace)
        self.assertEqual(stats['fallbacks'], {'QueryInterface': 1})
        self.assertEqual(stats['presented'], 4)
        early = trace.replace('QueryInterface', 'gpu_backpressure')
        self.assertEqual(cycle(early.replace(retirement(5, 2), retirement(5, 1)))['presented'], 4)
        for bad in (early, trace.replace(retirement(5, 2), retirement(5, 1)),
                    trace.replace(fallback, ''), trace.replace(fallback, fallback * 2),
                    trace.replace('fallback sync=123', 'fallback sync=124'),
                    trace.replace('QueryInterface', 'gpu_fence_failed'), CYCLE + fallback,
                    fallback + trace.replace(fallback, '')):
            with self.assertRaises(ValueError):
                cycle(bad)

    def test_cycle_rejects_bad_evidence(self):
        for old, new in [
            (PRE, LOAD), (POST, ''), (TACTICAL, ''), (TACTICAL, galaxy(2, 4)),
            ('scheduled=1', 'scheduled=0'), (TACTICAL, galaxy(5, 4) + TACTICAL),
            (galaxy(1, 3), galaxy(1, 2)), (galaxy(1, 3), galaxy(1, 3) * 2),
            (galaxy(4, 5), galaxy(4, 6)), (galaxy(4, 5), galaxy(4, 4)),
            (galaxy(4, 5), galaxy(5, 5)), (galaxy(4, 5), galaxy(4, 5, 0)),
            (galaxy(4, 5), ''), (galaxy(4, 5), TACTICAL), (galaxy(4, 5), 'Fork galaxy invalid\n'),
            (replay(4, 5, 0), ''), ('present_id=14', 'present_id=13'),
            ('generation=5 baseline', 'generation=6 baseline'), ('present id=14', 'present id=12'),
            ('awaiting=1', 'awaiting=0'), (retirement(5, 1), retirement(5, 2)),
            (retirement(5, 1), ''), (retirement(3, 1), ''), ('generation=6 serial=4', 'generation=7 serial=4'),
            (SAMPLE, ''), ('frame storage serial=3', 'frame storage serial=2'),
            (SAMPLE, SAMPLE.replace('source=2', 'source=1')), (SAMPLE, SAMPLE.replace('serial=3', 'serial=4')),
            (SAMPLE, SAMPLE.replace('present_id=13', 'present_id=14')), (SAMPLE, SAMPLE * 2),
            (SHUTDOWN, galaxy(5, 7) + replay(5, 7, 0) + retirement(7, 1) + SHUTDOWN),
        ]:
            with self.subTest(old=old, new=new), self.assertRaises(ValueError):
                cycle(CYCLE.replace(old, new, 1))
        for record in ('resample', 'borrowed geometry', 'frame storage', 'view snapshot', 'mapped view'):
            with self.subTest(record=record), self.assertRaises(ValueError):
                cycle(CYCLE.replace(POST, f'Fork {record} serial=4 source=3\n' + POST))

    def test_restored_admission(self):
        step = 'Fork fixed step sync=124 hz=30 credit=20 mode=0\n'
        paid = 'Fork display admission sync=124 sampled=199 credit=20\n'
        pump = 'Fork mouse update returned: frame=123 application_active=0\n'
        tape = galaxy(2, 4)
        report = GALAXY.replace(TICK, '').replace(tape, pump + tape + step + TICK + paid)
        proof = galactic(report, require_admission=True)['admissions']
        self.assertEqual((proof['admitted'], proof['matched'], proof['example']['generation']), (1, 1, 4))
        self.assertEqual(proof['example']['at'], 380)
        for old, new in ((paid, ''), (paid, paid*2), (step, pump + step), (TICK, pump + TICK),
                         (step, step.replace('mode=0', 'mode=2')), (step, step.replace('hz=30', 'hz=0')),
                         (paid, paid.replace('credit=20', 'credit=30')), (step + TICK, TICK + step),
                         (TICK + paid, paid + TICK), (RESTORE + pump + tape, tape + RESTORE + pump),
                         (tape, tape.replace('generation=4', 'generation=3'))):
            with self.subTest(old=old, new=new), self.assertRaises((ValueError, RuntimeError)):
                galactic(report.replace(old, new, 1), require_admission=True)

    def test_galactic_cold_load(self):
        for name in ('ForkArrival', 'ForkPostbattle'):
            stats = galactic(GALAXY.replace('ForkArrival', name))
            self.assertEqual((stats['before_load'], stats['after_load'], stats['presented']), (0, 1, 1))
            self.assertEqual((stats['overlapping_frames'], stats['inside_draws']), (1, 2))
            self.assertEqual(stats['transitions'], {'mode_clear': 2})
            self.assertEqual(stats['retired'], {4: 1})
            self.assertEqual(stats['example']['generation'], 4)

        # The final old tape completes inside the load fence. A direct
        # startup present without a request is unrelated to this packet.
        before = transition('mode_clear', 'before', 3, 1, awaiting=1)
        drain = before + replay(1, 3) + retirement(3, 1) + transition('mode_clear', 'after', 4, 1)
        pre = replay(0, 3).splitlines()[0] + '\n' + galaxy(1, 3) + TICK
        trace = pre + GALAXY.replace(CLEAR, drain)
        stats = galactic(trace)
        self.assertEqual((stats['before_load'], stats['after_load'], stats['presented']), (1, 1, 2))
        self.assertEqual(stats['overlapping_frames'], 1)
        for bad in (trace.replace('awaiting=1', 'awaiting=0'), trace.replace(replay(2, 4), replay(2, 4, 0)),
                    trace.replace(drain, drain.replace(replay(1, 3), '') + replay(1, 3)),
                    trace.replace(galaxy(1, 3), galaxy(1, 4)), trace.replace(retirement(3, 1), '')):
            with self.assertRaises(ValueError):
                galactic(bad)

    def test_galactic_fallback(self):
        fallback = 'Fork fallback sync=123 reason=QueryInterface\n'
        direct = fallback + galaxy(1, 4, 0) + replay(1, 4).splitlines()[0] + '\n'
        trace = GALAXY.replace(galaxy(2, 4), direct + galaxy(2, 4)).replace(retirement(4, 1), retirement(4, 2))
        stats = galactic(trace)
        self.assertEqual(stats['fallbacks'], {'QueryInterface': 1})
        self.assertEqual(stats['presented'], 1)
        for bad in (trace.replace(fallback, ''), trace.replace(fallback, fallback * 2),
                    trace.replace('fallback sync=123', 'fallback sync=122'),
                    trace.replace('QueryInterface', 'gpu_fence_failed'),
                    fallback + trace.replace(fallback, ''), trace.replace(galaxy(1, 4, 0), galaxy(1, 4))):
            with self.assertRaises(ValueError):
                galactic(bad)

    def test_galactic_invalid_evidence(self):
        for old, new in [
            (CLEAR, ''), (CLOSE, ''), (DIALOG, ''), ('title_match=1', 'title_match=0'),
            ('result=1', 'result=0'), (RESTORE, ''), (RESTORE, RESTORE * 2),
            ('mode_clear', 'battle_load'), ('drained=1', 'drained=0'),
            ('phase=after generation=4', 'phase=after generation=5'),
            ('outstanding=0', 'outstanding=1'), ('thread=123', 'thread=456'),
            (galaxy(2, 4), ''), (galaxy(2, 4), galaxy(2, 4) * 2),
            (galaxy(2, 4), galaxy(2, 3)), (galaxy(2, 4), galaxy(2, 4, 0)),
            (galaxy(2, 4), galaxy(3, 4)), (galaxy(2, 4), galaxy(2, 4).rstrip() + ' extra=1\n'),
            ('present_id=12', 'present_id=11'), ('generation=4 baseline', 'generation=3 baseline'),
            ('status=0', 'status=141953144'), ('errors=0', 'errors=1'),
            ('consumer=456', 'consumer=123'), (TICK, ''), ('sample=380', 'sample=360'),
            (retirement(4, 1), ''), (retirement(4, 1), retirement(4, 2)),
            (retirement(4, 1), retirement(4, 1).replace('owner=123', 'owner=99')),
            ('reclaimed=1', 'reclaimed=0'), ('peak=1', 'peak=4'), ('registered=0', 'registered=1'),
            (SHUTDOWN, ''), (SHUTDOWN, SHUTDOWN * 2),
        ]:
            with self.subTest(old=old, new=new), self.assertRaises(ValueError):
                galactic(GALAXY.replace(old, new, 1))
        for record in ('resample', 'borrowed geometry', 'frame storage', 'view snapshot', 'mapped view'):
            with self.subTest(record=record), self.assertRaises(ValueError):
                galactic(f'Fork {record} serial=2 source=1\n' + GALAXY)

    def test_cycle_only_on_stock_withdrawal_writer(self):
        from test_rebuild_checkpoint import campaign
        for args in (dict(scout='idle'), dict(saved='existing'), dict(mod='rr'), dict(merge=True),
                     dict(leg='travel'), dict(cohort='other'), dict(fixed_step=False),
                     dict(dxvk_replay=True), dict(galactic_replay=True)):
            with self.subTest(args=args), self.assertRaisesRegex(RuntimeError, 'stock withdrawal cycle'):
                campaign(None, None, campaign_cycle=True, **(dict(scout='withdraw', fixed_step=True) | args))

    def test_vulkan_only_on_stock_withdrawal_writer(self):
        from test_rebuild_checkpoint import campaign
        for args in (dict(scout='idle'), dict(saved='existing'), dict(mod='rr'), dict(merge=True),
                     dict(leg='travel'), dict(cohort='other'), dict(fixed_step=False)):
            with self.subTest(args=args), self.assertRaisesRegex(RuntimeError, 'stock withdrawal writer'):
                campaign(None, None, dxvk_replay=True, **(dict(scout='withdraw', fixed_step=True) | args))

    def test_dispatch(self):
        row = 'Fork frame dispatch id=11 scheduled=1 requested=1 submitted=1 reason=modal\n'
        proof = LOAD + row + replay(1, 4) + POP + RETURN
        self.assertEqual(dispatch(proof), {('modal', True): 1})
        direct = proof.replace('submitted=1 reason', 'submitted=0 reason').replace(
            replay(1, 4), 'Fork fallback sync=123 reason=QueryInterface\n' + replay(1, 4).splitlines()[0] + '\n')
        self.assertEqual(dispatch(direct), {('modal', False): 1})
        for bad in (proof + proof, proof.replace(row, ''), proof.replace('scheduled=1', 'scheduled=0'),
                    proof.replace('reason=modal', 'reason=movie'), proof.replace('present_id=11', 'present_id=13'),
                    proof.replace('requested=1', 'requested=0'), proof.replace('sync=123', 'sync=122', 1),
                    direct.replace('fallback sync=123', 'fallback sync=122'), direct.replace('submitted=0 reason', 'submitted=1 reason')):
            with self.assertRaises(ValueError):
                dispatch(bad)

    def test_uploads(self):
        command = 'Fork movie upload serial=1 generation=4 width=48 height=64 bytes=12288\n'
        frame = replay(1, 4)
        self.assertEqual(uploads(command + frame), dict(count=1, bytes=12288))
        for bad in (frame, command, command + command + frame, frame + command,
                    command + replay(1, 5), command + replay(2, 4),
                    command.replace('48', '49') + frame, command.replace('12288', '20000') + frame,
                    command + frame.replace('errors=0', 'errors=1')):
            with self.assertRaises(ValueError):
                uploads(bad)

    def test_roundtrip(self):
        startup = transition('mode_clear', 'before', 0, 0, attached=0)
        startup += transition('mode_clear', 'after', 0, 0, attached=0)
        extra = replay(2, 5, 0) + retirement(5, 1)
        stats = verify(startup + TRACE.replace(SHUTDOWN, extra + SHUTDOWN))
        self.assertEqual(stats['transitions'], dict(mode_clear=1, battle_load=1, mode_pop=1))
        self.assertEqual(stats['retired'], {4: 1, 5: 1})
        self.assertEqual((stats['owner'], stats['presented'], stats['battle_presented']), (123, 2, 1))
        self.assertEqual((stats['overlapping_frames'], stats['inside_draws']), (1, 2))
        self.assertEqual(stats['example']['generation'], 4)

    def test_complete_during_pop(self):
        for submitted in (0, 1):
            # A previous owner barrier may have issued the GPU query already.
            pop = transition('mode_pop', 'before', 4, 1, submitted, submitted, 1)
            log = LOAD + TICK + pop + replay(1, 4) + retirement(4, 1) + RETURN + SHUTDOWN
            self.assertEqual(verify(log)['overlapping_frames'], 1)
            with self.assertRaises(ValueError):
                verify(log.replace('awaiting=1', 'awaiting=0'))

    def test_transition_failures(self):
        for old, new in [
            (LOAD, ''), (POP, ''), (RETURN, ''), (POP, POP * 2),
            ('reason=mode_pop phase=after', 'reason=mode_clear phase=after'),
            ('phase=after generation=5', 'phase=after generation=6'),
            ('generation=5 serial=1', 'generation=5 serial=2'),
            ('thread=123', 'thread=321'), ('attached=1', 'attached=0'), ('worker=1', 'worker=0'),
            ('drained=1', 'drained=0'), ('complete=1', 'complete=0'),
            ('exception=0', 'exception=1'), ('fault=0', 'fault=-2'), ('failed=0', 'failed=1'),
            ('producing=0', 'producing=1'), ('capturing=0', 'capturing=1'), ('uploads=0', 'uploads=1'),
            ('busy=1', 'busy=0'), ('outstanding=1', 'outstanding=0'),
            (SHUTDOWN, ''), ('registered=0', 'registered=1'), ('device_refs=0', 'device_refs=3'),
        ]:
            with self.subTest(old=old), self.assertRaises(ValueError):
                verify(TRACE.replace(old, new))

    def test_retirement_failures(self):
        done = retirement(4, 1)
        for replacement in ('', done * 2, retirement(5, 1), retirement(4, 2),
                            done.replace('peak=1', 'peak=4'), done.replace('reclaimed=1', 'reclaimed=0'),
                            done.replace('owner=123', 'owner=321'), done.replace('cancelled=0', 'cancelled=1'),
                            done.replace('unresolved=0', 'unresolved=1')):
            with self.subTest(replacement=replacement), self.assertRaises(ValueError):
                verify(TRACE.replace(done, replacement))
        for extra in (replay(2, 4), replay(2, 5), replay(1, 5) + retirement(5, 1)):
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                verify(TRACE.replace(SHUTDOWN, extra + SHUTDOWN))
        with self.assertRaises(ValueError):
            verify(TRACE.replace(done + RETURN, RETURN + done))

    def test_overlap_must_be_in_battle(self):
        no_overlap = TRACE.replace(replay(1, 4), replay(1, 4, 0))
        extra = replay(2, 5) + TICK + retirement(5, 1)
        with self.assertRaises(ValueError):
            verify(no_overlap.replace(SHUTDOWN, extra + SHUTDOWN))

    def test_invalid_timeline(self):
        for old, new in [(TICK, ''), ('sync=124', 'sync=125'), ('sample=380', 'sample=360'),
                         ('present_id=11', 'present_id=12'), ('status=0', 'status=1'),
                         ('consumer=456', 'consumer=123'), ('mode=worker', 'mode=inline'),
                         ('errors=0', 'errors=1'), ('generation=4 baseline=27 present_id=11', ''),
                         (SHUTDOWN, 'Fork fallback sync=123 reason=gpu_drain_timeout\n' + SHUTDOWN)]:
            with self.subTest(old=old), self.assertRaises(ValueError):
                verify(TRACE.replace(old, new))


if __name__ == '__main__':
    unittest.main()
