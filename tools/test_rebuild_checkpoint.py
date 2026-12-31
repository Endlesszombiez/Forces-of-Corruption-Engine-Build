"""Verify and retain one local build, then run isolated stock combat and campaign checks."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import time

from test_combat import dxvk_failed, verify_dxvk_replay
from test_combat import battle, index_coverage, starting_units, MODS, TRANSPARENT_MODES, threat_coverage
from contextlib import nullcontext
from test_hyper_jump import close_fixture
from test_vulkan import checked_package, require, stage_install


BUILD = Path(__file__).resolve().parents[1] / 'build'


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def idle():
    running = subprocess.check_output(['tasklist', '/FO', 'CSV', '/NH']).lower()
    for name in (b'starwarsg', b'swfoc', b'starwars_engine', b'ninja', b'cmake', b'msbuild', b'cl', b'link'):
        require(b'"' + name + b'.exe"' not in running, f'Busy: {name!r}')


def archive():
    package, sha = checked_package(BUILD)
    record = max((BUILD / 'records').glob('*/result.json'))
    data = json.loads(record.read_bytes())
    require(Path(data['source']) == BUILD.parent and Path(data['build']) == BUILD / 'native', record)
    before, after = [json.loads(record.with_name(f'inputs-{phase}.json').read_bytes())
                     for phase in ('before', 'after')]
    require(before == after and after, record)
    for key, value in after.items():
        require(digest(BUILD.parent / key) == value, key)
    for key, value in data['artifacts'].items():
        require(digest(BUILD / 'native' / key) == value, key)
    target = BUILD / 'milestones' / record.parent.name
    target.mkdir(parents=True, exist_ok=True)
    require(target.resolve() == target, 'Unexpected milestone destination')
    for source in (package, BUILD / 'native/starwars_engine.pdb', record, record.with_name('inputs-after.json')):
        retained = target / source.name
        if not retained.exists():
            with source.open('rb') as src, retained.open('xb') as dst:
                shutil.copyfileobj(src, dst)
        require(digest(retained) == digest(source), retained)
    print('Verified', target, len(after), 'inputs', sha, flush=True)
    return target / package.name, sha


def campaign(exe, sha, saved=None, *, fixed_step=False, type_index=None, threat_terms=None, bindings=False,
             projection=None, leg=None, scout=None, cohort=None, mod=None, merge=False, dxvk_replay=False,
             galactic_replay=False, campaign_cycle=False, snapshot_scene=False):
    tactical = scout == 'tactical'
    tactical_scene = tactical and snapshot_scene
    require(not snapshot_scene or campaign_cycle or tactical_scene, 'Expected a stock cycle or tactical slot')
    if tactical:
        import scout_tactical
        require(fixed_step and not any((leg, cohort, mod, merge, dxvk_replay, galactic_replay, campaign_cycle,
                                        type_index, threat_terms, bindings, projection)), 'Expected stock tactical slot')
    if campaign_cycle:
        require(scout == 'withdraw' and fixed_step and
                not any((saved, leg, cohort, mod, merge, dxvk_replay, galactic_replay)),
                'Expected a stock withdrawal cycle')
    if galactic_replay:
        require(saved and scout in ('travel', 'arrival') and fixed_step
                and not any((leg, cohort, mod, merge, dxvk_replay)), 'Expected a stock galactic reader')
    vulkan_worker = dxvk_replay or galactic_replay or campaign_cycle or tactical_scene
    if dxvk_replay:
        require(scout == 'withdraw' and fixed_step and not any((saved, leg, cohort, mod, merge)),
                'Vulkan campaign replay requires a stock withdrawal writer')
    if merge:
        require(cohort == 'SANDBOX_ORIGIN_EMPIRE' and not mod and not saved, 'Expected a stock Origin writer')
    if cohort or mod:
        require(cohort and re.fullmatch(r'[A-Z0-9_]+', cohort) and (mod is None or mod in MODS)
                and not scout and not leg and fixed_step and digest(exe) == sha, 'Invalid campaign cohort')
    if scout:
        legacy = (saved and scout in ('rollback', 'arrival') and not fixed_step
                  and sha == retained('20261229T142119Z')[1])
        onward = saved and scout in ('travel', 'arrival')
        require((legacy or ((onward or tactical or scout in ('idle', 'withdraw')) and fixed_step)) and not leg and digest(exe) == sha,
                'Invalid scout configuration')
    require(not leg or saved, 'A continuation requires a private writer')
    idle()
    role = 'read' if saved else 'write'
    profile = Path(tempfile.mkdtemp(dir=BUILD, prefix=f'check-campaign-{role}-'))
    root = profile / 'EngineFork/FoC'
    root.mkdir(parents=True)
    (profile / 'package.txt').write_text(sha + '\n')
    settings = 'Enabled=1\nVerboseLogging=1\n'
    driver_log = root / 'StarWarsG_vulkan.log'
    if vulkan_worker:
        settings += 'Vulkan=1\nExplicitMSAA=1\nSamples=0\n'
    (root / 'enhancements.ini').write_text(settings)
    if saved:
        from campaign_transit import Transit
        if tactical:
            expected = scout_tactical.observation(saved)
            (root / 'tactical-expected.bin').write_bytes(expected)
            folder = root / 'userdata/Save'
            folder.mkdir(parents=True)
            source = saved / 'EngineFork/FoC/userdata/Save/ForkTacticalProbe.PetroglyphFoC64Save'
            require(source.resolve() == source and saved.parent == BUILD and
                    saved.name.startswith('check-campaign-write-'), source)
            shutil.copyfile(source, folder / source.name)
        elif isinstance(leg, Transit) and leg.save:
            # The old profile contains both names. Import only the landed
            # slot so the outbound writer uses a genuinely empty new slot.
            folder = root / 'userdata/Save'
            folder.mkdir(parents=True)
            source = saved / 'EngineFork/FoC/userdata/Save/ForkContinuation.PetroglyphFoC64Save'
            require(source.resolve() == source and digest(exe) == sha and fixed_step, source)
            shutil.copyfile(source, folder / source.name)
        else:
            shutil.copytree(saved / 'EngineFork/FoC/userdata', root / 'userdata')
        snapshot = leg.snapshot if leg else 'save-probe-state.bin'
        if scout == 'arrival':
            snapshot = 'arrival-probe-state.bin'
        shutil.copyfile(saved / 'EngineFork/FoC' / snapshot, root / 'save-probe-state.bin')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('EAW_FORK_', 'EAW_DEV_', 'DXVK_'))}
    env.update(LOCALAPPDATA=str(profile), EAW_DEV_BACKGROUND='1', EAW_FORK_CAMPAIGN='SANDBOX_ORIGIN_EMPIRE',
               EAW_FORK_CLICK_PLANETS='1', EAW_FORK_STORY_UPDATES='1', EAW_FORK_CAMPAIGN_FRAMES='0',
               EAW_FORK_SELECT_PLANETS='1', EAW_FORK_MOUSE_INPUT='1', EAW_FORK_SAVE_DIALOG='1',
               EAW_FORK_LOAD_GAME='1')
    if vulkan_worker:
        env['EAW_FORK_DXVK_REPLAY'] = '1'
    if galactic_replay or campaign_cycle:
        env.update(EAW_FORK_GALACTIC_REPLAY='1', EAW_FORK_DRAW_CLOCK='1', EAW_FORK_DRAW_CARRY='1',
                   EAW_FORK_FRAME_REPLAY='worker', EAW_FORK_FRAME_METRICS='regions', EAW_FORK_WORKERS='4')
        env['EAW_FORK_DUE_STEP'] = '1'
    if projection:
        env['EAW_FORK_PROJECTION'] = projection
    if bindings:
        env['EAW_FORK_BINDINGS'] = bindings
    if threat_terms:
        env['EAW_FORK_THREAT_TERMS'] = threat_terms
    if type_index:
        env['EAW_FORK_TYPE_INDEX'] = type_index
    if fixed_step:
        env.update(EAW_FORK_FIXED_STEP='1', EAW_FORK_SCALE_TIMING='1')
    if saved:
        env.update(EAW_FORK_RESTORE_EXISTING='1')
        if leg:
            leg.configure(env, saved)
    else:
        env.update(EAW_FORK_DRAG_FLEET='1', EAW_FORK_SAVE_GAME='1')
    if cohort:
        env.pop('EAW_FORK_CLICK_PLANETS')
        env.pop('EAW_FORK_SELECT_PLANETS')
        env.pop('EAW_FORK_DRAG_FLEET', None)
        env.update(EAW_FORK_CAMPAIGN=cohort, EAW_FORK_POSTBATTLE_SAVE='1', EAW_FORK_CAMPAIGN_COHORT='1')
        if merge:
            env['EAW_FORK_COHORT_MERGE'] = '1'
    if scout:
        env.pop('EAW_FORK_CLICK_PLANETS')
        env.pop('EAW_FORK_DRAG_FLEET', None)
        env.update(EAW_FORK_CAMPAIGN='SANDBOX_EQUAL_FOOTING_EMPIRE', EAW_FORK_POSTBATTLE_SAVE='1',
                   EAW_FORK_SCOUT_ROUNDTRIP='1')
        if tactical:
            env.pop('EAW_FORK_POSTBATTLE_SAVE')
            env['EAW_FORK_SPACE_TACTICAL'] = '1'
            if saved:
                env.update(EAW_FORK_SCOUT_SLOT='load', EAW_FORK_TACTICAL_RESTORE='1')
            else:
                env.update(EAW_FORK_SCOUT_SLOT='save', EAW_FORK_TACTICAL_SAVE='1', EAW_FORK_MOVE_FLEET='1',
                           EAW_FORK_SCOUT_SURVEY='ping', EAW_FORK_SCOUT_ESCORT='1', EAW_FORK_SCOUT_RECAST='foc')
        elif scout == 'travel':
            from campaign_continuation import scout_survivor
            unit = scout_survivor(root)
            env.update(EAW_FORK_POSTBATTLE_TRAVEL='1', EAW_FORK_POSTBATTLE_TRANSPORT=str(unit),
                       EAW_FORK_SAVE_GAME='1', EAW_FORK_ARRIVAL_SAVE='1')
        elif scout == 'arrival':
            env['EAW_FORK_ARRIVAL_RESTORE'] = '1'
        elif not saved:
            if scout == 'withdraw':
                env['EAW_FORK_SCOUT_WITHDRAW'] = '1'
            env.update(EAW_FORK_SCOUT_SURVEY='tactical', EAW_FORK_MOVE_FLEET='1', EAW_FORK_SPACE_TACTICAL='1',
                       EAW_FORK_BATTLE_FINISH='1')
        if tactical_scene or (not tactical and not saved):
            env.update(EAW_FORK_DRAW_CLOCK='1', EAW_FORK_DRAW_CARRY='1', EAW_FORK_FRAME_REPLAY='worker',
                       EAW_FORK_FRAME_METRICS='regions', EAW_FORK_RIGID_FRAMES='1', EAW_FORK_WORKERS='4',
                       EAW_FORK_EFFECT_FRAMES='1', EAW_FORK_PARTICLE_STREAM='1', EAW_FORK_SCENE_REUSE='1',
                       EAW_FORK_POSE_BANK='packed', EAW_FORK_TICK_CULL='verify', EAW_FORK_MESH_LIFETIME='1',
                       EAW_FORK_TRANSPARENT_PASS='program')
            if tactical_scene and saved:
                env['EAW_FORK_VERIFY_ENDPOINTS'] = '1'
            if snapshot_scene:
                env.update(EAW_FORK_SHARE_ASSETS='1', EAW_FORK_TICK_ASSETS='1', EAW_FORK_DUE_STEP='1',
                           EAW_FORK_INDEPENDENT_REGISTERS='1', EAW_FORK_RIGID_RUNS='1',
                           EAW_FORK_SHADOW_FRAMES='verify')
    info = subprocess.STARTUPINFO()
    info.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    info.wShowWindow = subprocess.SW_HIDE
    log = profile / 'campaign.log'
    print(role, log, flush=True)
    command = [exe, 'WINDOWED', 'SCREENWIDTH=1280', 'SCREENHEIGHT=720', 'FPSCAP=60']
    if mod:
        command.append('STEAMMOD=' + MODS[mod])
    with log.open('wb') as out:
        proc = subprocess.Popen(command,
                                cwd=exe.parent, env=env, startupinfo=info, stdout=out, stderr=subprocess.STDOUT,
                                creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            until = time.monotonic() + (300 if mod or (scout == 'idle' and not saved) else 150)
            while proc.poll() is None and time.monotonic() < until:
                time.sleep(.25)
                report = log.read_text(errors='replace')
                if 'probe failed' in report or 'UNRESOLVED' in report:
                    break
                if vulkan_worker and dxvk_failed(report, driver_log):
                    break
                if tactical:
                    if 'Fork ping end:' in report:
                        break
                    if saved:
                        if 'Fork space tactical complete:' not in report.partition('Fork tactical state restored:')[2]:
                            continue
                    elif 'Fork save dialog complete:' not in report.partition('Fork tactical save complete:')[2]:
                        continue
                elif (cohort or scout) and saved:
                    if (scout == 'travel' and 'Fork save dialog complete:' not in report or
                            scout == 'arrival' and 'Fork arrival reload complete: fresh=1 ' not in report or
                            'Fork postbattle reload complete: fresh=1 ' not in report):
                        continue
                elif leg:
                    if not leg.finished(report):
                        continue
                elif saved:
                    tail = report.partition('Fork load state restored:')[2]
                    frames = re.findall(r'stage=UpdateReturned .*?mode_frame=(\d+)', tail)
                    if not frames or int(frames[-1]) < int(frames[0]) + 20:
                        continue
                elif 'Fork save dialog complete:' not in report:
                    continue
                break
            if proc.poll() is None:
                close_fixture(proc, log.read_text(errors='replace'))
            proc.wait(timeout=45)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
    report = log.read_text(errors='replace')
    verbose = next((root / 'logs').glob('verbose-*.log')).read_text(errors='replace')
    require(proc.returncode == 0 and 'Steam enabled=1' in report and 'phase=ShutdownReturned' in report
            and 'background=1' in report and 'UNRESOLVED' not in report and 'probe failed' not in report
            and '[exit] result=0 steam=1' in verbose and 'missing=0' in verbose
            and not any(s in verbose for s in ('[guard]', '[crash]', 'sync_error=1', '[lua error]')), log)
    if vulkan_worker:
        import scout_generations
        require(not dxvk_failed(report, driver_log), log)
        queue = verify_dxvk_replay(report, driver_log.read_text(errors='replace'),
                                   campaign=dxvk_replay, galactic=galactic_replay, campaign_cycle=campaign_cycle,
                                   tactical_slot=tactical_scene)
        if tactical_scene:
            print('Vulkan tactical presentations', queue, flush=True)
        elif campaign_cycle:
            generations = scout_generations.cycle(report)
            print('Campaign cycle', generations, flush=True)
            require(queue['queued'] == generations['presented'], 'Unmatched Vulkan campaign receipts')
        elif galactic_replay:
            generations = scout_generations.galactic(report, require_admission=True)
            print('Galactic generations', generations, flush=True)
            require(queue['queued'] == generations['presented'], 'Unmatched Vulkan galactic receipts')
        else:
            generations = scout_generations.verify(report)
            require(queue['queued'] == generations['battle_presented'], 'Unmatched Vulkan battle receipts')
        if not tactical_scene:
            print('Vulkan campaign presentations', queue, flush=True)
    if cohort:
        require(f'Fork campaign begin: name={cohort};' in report and 'Fork campaign initialized: players=' in report
                and 'Galactic_Spawn_Unit -- Create returned NULL' not in verbose
                and 'Steam Workshop query timed out' not in report, log)
        if mod:
            require(f'Fork campaign Workshop root: id={MODS[mod]}\n' in report, 'Workshop selection missing')
    if threat_terms and threat_terms != '1':
        threat_coverage(report.partition('Fork load state restored:')[2] if saved else report, threat_terms)
    if type_index:
        index_coverage(report.partition('Fork load state restored:')[2] if saved else report, type_index)
    if tactical:
        play = report.partition('Fork tactical state restored:')[2] if saved else report
        require(re.search(r'Fork fixed step sync=\d+ hz=30 credit=\d+ mode=2\b', play), log)
        if saved:
            scout_tactical.verify(saved, profile)
            if tactical_scene:
                scout_tactical.verify_spatial(profile)
                generations = scout_generations.tactical_restore(report)
                require(queue['queued'] == generations['presented'], 'Unmatched Vulkan tactical receipts')
                print('Restored tactical generations', generations, flush=True)
        else:
            require('Fork tactical save complete:' in report, f'No tactical checkpoint in {log}')
            scout_tactical.observation(profile)
            if tactical_scene:
                scout_tactical.verify_resume(profile)
                generations = scout_generations.tactical_save(report)
                require(queue['queued'] == generations['presented'], 'Unmatched Vulkan tactical writer receipts')
                print('Written tactical generations', generations, flush=True)
        return profile
    if fixed_step:
        play = report.partition('Fork load state restored:')[2] if saved else report
        require(re.search(r'Fork fixed step sync=\d+ hz=\d+ credit=\d+ mode=0\b', play),
                f'Galactic scheduler did not engage in {log}')
    if saved:
        match = re.search(r'Fork load state restored: saved_frame=(\d+) restored_frame=(\d+)', report)
        require(match and 0 <= int(match[2]) - int(match[1]) <= 5, log)
        frames = re.findall(r'stage=UpdateReturned .*?mode_frame=(\d+)', report[match.end():])
        require(frames and int(frames[-1]) >= int(match[2]) + 20, log)
        if cohort or scout:
            require('Fork postbattle reload complete: fresh=1 ' in report, log)
            if scout == 'travel':
                require('Fork save file verified: native_result=1 metadata_match=1' in report
                        and 'Fork save dialog complete:' in report, log)
            if scout == 'arrival':
                require('Fork arrival reload complete: fresh=1 ' in report, log)
        if leg:
            leg.verify(saved / 'EngineFork/FoC', root, report)
        print('PASS campaign reload', match[2], 'to', frames[-1], flush=True)
    else:
        require('Fork save file verified: native_result=1 metadata_match=1' in report and
                'Fork save dialog complete:' in report, log)
    return profile


def cross_load(game, previous, current, old_save, new_save):
    """Exercise both directions with copies of previously verified fixture saves."""
    for profile, writer, reader in ((old_save, previous, current), (new_save, current, previous)):
        idle()
        require(re.fullmatch(r'check-campaign-write-[\w-]+', profile), profile)
        saved = BUILD / profile
        require(saved.resolve() == saved, profile)
        require((saved / 'package.txt').read_text().strip() == writer[1], 'Incorrect writer')
        with tempfile.TemporaryDirectory(dir=BUILD, prefix='rollback-install-') as private:
            exe = stage_install(game, Path(private), *reader)
            print('Load', profile, 'with', reader[1], flush=True)
            campaign(exe, reader[1], saved)


def retained(build_id):
    require(re.fullmatch(r'\d{8}T\d{6}Z', build_id), build_id)
    folder = BUILD / 'milestones' / build_id
    record = json.loads((folder / 'result.json').read_bytes())
    require(folder.resolve() == folder and Path(record['source']) == BUILD.parent and
            record['steps'] == [dict(name=name, exit_code=0) for name in ('configure', 'compile')]
            and record['source_unchanged'], build_id)
    package = folder / 'StarWarsG.exe'
    sha = digest(package)
    require(sha == record['artifacts']['starwars_engine.exe'] and
            digest(folder / 'starwars_engine.pdb') == record['artifacts']['starwars_engine.pdb'], build_id)
    return package, sha


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('--fixed-step', action='store_true')
    parser.add_argument('--rigid-frames', action='store_true')
    parser.add_argument('--laser-frames', choices=('1', 'verify'))
    parser.add_argument('--follow-combat', action='store_true')
    parser.add_argument('--camera-frames', action='store_true')
    parser.add_argument('--verify-visibility', action='store_true',
                        help='Compare worker visibility to the native traversal in stock space combat')
    parser.add_argument('--shadow-frames', choices=('verify', 'worker'),
                        help='Predict translated shadow fitting and both shadow callback lists on a worker')
    parser.add_argument('--match-skirmish', metavar='SUFFIX',
                        help='Repeat the initial seed of a private stock Geonosis fixture, without replaying orders')
    parser.add_argument('--station-upgrade', action='store_true',
                        help='Require a real stock station upgrade, victory query and subsequent ticks')
    parser.add_argument('--wait-for-contact', action='store_true',
                        help='Require nearby object motion before releasing the combat camera')
    parser.add_argument('--release-camera', action='store_true',
                        help='Untether during combat and require visible mesh overlap in both views')
    parser.add_argument('--bindings', nargs='?', const='1', choices=('1', 'literal', 'verify', 'index', 'verify-index'))
    parser.add_argument('--effect-frames', action='store_true')
    parser.add_argument('--d3d9', action='store_true')
    parser.add_argument('--threat-terms', choices=('1', 'verify', 'reference', 'profile'))
    parser.add_argument('--type-index', choices=('verify', '1'))
    parser.add_argument('--draw-clock', action='store_true')
    parser.add_argument('--frame-replay', choices=('inline', 'worker'),
                        help='Check full-frame replay in normal-speed space combat')
    parser.add_argument('--dxvk-replay', action='store_true',
                        help='Use the bundled Vulkan backend for the stock worker replay check')
    parser.add_argument('--transparent-pass', choices=TRANSPARENT_MODES)
    parser.add_argument('--rigid-runs', action='store_true')
    parser.add_argument('--independent-registers', action='store_true')
    parser.add_argument('--body-frames', action='store_true',
                        help='Verify complete frame resampling and concurrent mesh motion in stock space combat')
    parser.add_argument('--share-assets', action='store_true')
    parser.add_argument('--tick-assets', action='store_true')
    parser.add_argument('--offscreen-views', action='store_true',
                        help='Check fresh translated views against fenced offscreen snapshots')
    parser.add_argument('--offscreen-worlds', action='store_true',
                        help='Exercise same-camera resampling after a signalled GPU event during occlusion')
    parser.add_argument('--scene-reuse', action='store_true',
                        help='Verify visible retiming of a reused stock space snapshot')
    parser.add_argument('--draw-carry', action='store_true')
    parser.add_argument('--catch-up', action='store_true')
    parser.add_argument('--authored-mips', choices=('1', 'verify'))
    parser.add_argument('--rays', choices=('packed', 'verify', 'grid', 'grid-verify'))
    parser.add_argument('--projection', choices=('packed', 'verify'))
    parser.add_argument('--pose-bank', choices=('packed', 'verify'))
    parser.add_argument('--aim', choices=('verify', 'arc', '0', '1'))
    parser.add_argument('--particle-stream', choices=('1', 'verify', 'reference', 'profile'))
    parser.add_argument('--skirmish', choices=('base', *MODS), default='base')
    parser.add_argument('--only', choices=('archive', 'space', 'campaign', 'land'))
    parser.add_argument('--cross-load', nargs=3, metavar=('PREVIOUS_BUILD', 'OLD_WRITER', 'NEW_WRITER'))
    parser.add_argument('--continue-campaign', action='store_true',
                        help='Return the saved fleet, save again and travel in a third process')
    args = parser.parse_args()
    if args.continue_campaign and (args.only != 'campaign' or args.cross_load or args.skirmish != 'base'):
        parser.error('--continue-campaign requires --only campaign on stock FoC')
    if args.body_frames and not (args.independent_registers and args.dxvk_replay and args.tick_assets):
        parser.error('--body-frames requires --independent-registers --dxvk-replay --tick-assets')
    if args.tick_assets and not args.share_assets:
        parser.error('--tick-assets requires --share-assets')
    if args.independent_registers and not (args.share_assets and args.rigid_runs):
        parser.error('--independent-registers requires --share-assets --rigid-runs')
    if args.share_assets and not (args.scene_reuse and args.release_camera and args.only == 'space'):
        parser.error('--share-assets requires --only space --scene-reuse --release-camera')
    if args.offscreen_views and not (args.offscreen_worlds and args.release_camera):
        parser.error('--offscreen-views requires --offscreen-worlds and --release-camera')
    if args.offscreen_worlds and not (args.rigid_runs and args.only == 'space' and args.verify_visibility):
        parser.error('--offscreen-worlds requires --only space --rigid-runs --verify-visibility')
    if args.rigid_runs and not (args.scene_reuse and args.rigid_frames):
        parser.error('--rigid-runs requires --scene-reuse and --rigid-frames')
    if args.transparent_pass and not args.scene_reuse:
        parser.error('--transparent-pass requires --scene-reuse')
    if args.verify_visibility and not args.scene_reuse:
        parser.error('--verify-visibility needs --scene-reuse')
    if args.shadow_frames and not (args.only == 'space' and args.independent_registers and args.verify_visibility
                                   and args.camera_frames and args.tick_assets):
        parser.error('--shadow-frames requires translated stock space with verified visibility, independent registers and tick assets')
    if args.match_skirmish is not None and not (args.only == 'space' and args.scene_reuse and args.follow_combat
                                                and re.fullmatch(r'[a-z0-9_]{8}', args.match_skirmish)):
        parser.error('--match-skirmish requires a stock space scene with camera follow and a private fixture suffix')
    if args.station_upgrade and not (args.only == 'space' and args.skirmish == 'base'
                                     and args.fixed_step and args.frame_replay == 'worker'):
        parser.error('--station-upgrade requires a stock space battle with the fixed worker clock')
    if args.wait_for_contact and not args.release_camera:
        parser.error('--wait-for-contact requires --release-camera')
    if args.release_camera and not (args.camera_frames and args.follow_combat and args.scene_reuse and args.rigid_frames):
        parser.error('--release-camera needs --camera-frames --follow-combat --scene-reuse --rigid-frames')
    if args.dxvk_replay and (args.d3d9 or args.only != 'space' or args.skirmish != 'base'
                             or args.frame_replay != 'worker' or not args.scene_reuse or not args.verify_visibility):
        parser.error('--dxvk-replay requires Vulkan, --only space, --frame-replay worker, --scene-reuse and --verify-visibility on stock')
    if args.frame_replay and not ((args.d3d9 or args.dxvk_replay) and args.fixed_step and args.draw_clock
                                  and args.only in (None, 'space') and not args.cross_load):
        parser.error('--frame-replay requires --d3d9 or --dxvk-replay, --fixed-step --draw-clock and a space battle')
    if args.scene_reuse and not (args.frame_replay == 'worker' and args.skirmish == 'base'):
        parser.error('--scene-reuse requires --frame-replay worker and the base skirmish')
    idle()
    package, sha = archive()
    if args.cross_load:
        build_id, old, new = args.cross_load
        cross_load(args.game, retained(build_id), (package, sha), old, new)
        return
    if args.only == 'archive':
        return
    with tempfile.TemporaryDirectory(dir=BUILD, prefix='rebuild-install-') as private:
        exe = stage_install(args.game, Path(private), package, sha)
        for kind in ('space', 'land'):
            if args.only in (None, kind):
                idle()
                troops = args.skirmish == 'rr' and kind == 'land'
                with (starting_units(exe, args.game) if troops else nullcontext()) as overlay:
                    battle(exe, BUILD, sha, args.skirmish, kind, vulkan=not args.d3d9, fixed_step=args.fixed_step,
                           rigid_frames=args.rigid_frames and kind == 'space', particle_stream=args.particle_stream,
                           aim=args.aim, type_index=args.type_index, threat_terms=args.threat_terms,
                           frame_replay=args.frame_replay if kind == 'space' else None, dxvk_replay=args.dxvk_replay,
                           scene_reuse=args.scene_reuse and kind == 'space',
                           rigid_runs=args.rigid_runs and kind == 'space', offscreen_worlds=args.offscreen_worlds,
                           offscreen_views=args.offscreen_views, share_assets=args.share_assets,
                           independent_registers=args.independent_registers, tick_assets=args.tick_assets,
                           transparent_pass=args.transparent_pass if kind == 'space' else None,
                           verify_visibility=args.verify_visibility and kind == 'space',
                           release_camera=args.release_camera and kind == 'space',
                           station_upgrade=args.station_upgrade, body_frames=args.body_frames,
                           match_skirmish=args.match_skirmish, shadow_frames=args.shadow_frames,
                           wait_for_contact=args.wait_for_contact and kind == 'space',
                           draw_carry=args.draw_carry and kind == 'space',
                           draw_clock=args.draw_clock and kind == 'space', catch_up=args.catch_up and kind == 'space',
                           pose_bank=args.pose_bank, authored_mips=args.authored_mips, rays=args.rays, projection=args.projection, bindings=args.bindings, camera_frames=args.camera_frames and kind == 'space',
                           follow_combat=args.follow_combat and kind == 'space',
                           laser_frames=args.laser_frames if kind == 'space' else None,
                           effect_frames=args.effect_frames and kind == 'space', overlay=overlay)
        if args.only in (None, 'campaign'):
            options = dict(projection=args.projection, bindings=args.bindings, fixed_step=args.fixed_step,
                           type_index=args.type_index, threat_terms=args.threat_terms)
            saved = campaign(exe, sha, **options)
            if args.continue_campaign:
                from campaign_continuation import outbound
                for leg in outbound(saved):
                    saved = campaign(exe, sha, saved, leg=leg, **options)
            else:
                campaign(exe, sha, saved, **options)


if __name__ == '__main__':
    main()
