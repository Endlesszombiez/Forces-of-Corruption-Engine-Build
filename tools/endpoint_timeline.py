"""Export a CPU timeline for a checked fresh endpoint in a private stock run."""
import argparse
import re

from analyze_frame_overlap import accepted, analyze
from analyze_scene_reuse import fields
from endpoint_assets import coverage
from test_combat import asset_coverage, verify_dxvk_replay
from test_rebuild_checkpoint import BUILD, retained
from test_vulkan import require
from tick_assets import coverage as verify_paid, gameplay_assets


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('profile')
    parser.add_argument('build')
    scenario = parser.add_mutually_exclusive_group()
    scenario.add_argument('--restored-from', metavar='WRITER',
                          help='Cross-check a tactical reload against this private native save writer')
    scenario.add_argument('--campaign', action='store_true',
                        help='Validate a stock withdrawal and show a display that admitted the next tick')
    parser.add_argument('--require-compiler', action='store_true',
                        help='Require a compiled pose return during the next tick on a verified display')
    parser.add_argument('--require-objects', action='store_true',
                        help='Require verified object channels in a closed pass and a return inside N+1')
    args = parser.parse_args()
    require(re.fullmatch('[a-z0-9_]{8}', args.profile), 'Invalid profile')
    if args.restored_from is not None:
        require(re.fullmatch('[a-z0-9_]{8}', args.restored_from), 'Invalid tactical writer')
    campaign = args.campaign or args.restored_from is not None
    prefix = ('check-campaign-read-' if args.restored_from else
              'check-campaign-write-' if args.campaign else 'check-base-space-')
    root = BUILD / (prefix + args.profile)
    exe, sha = retained(args.build)
    require(root.resolve() == root and (root / 'package.txt').read_text().splitlines()[0] == sha,
            'Unexpected battle profile')
    location = 'Geonosis'
    if args.restored_from:
        import scout_generations as scout
        import scout_tactical
        from test_tactical_slot import signature
        writer = BUILD / ('check-campaign-write-' + args.restored_from)
        digest = signature(writer)[-1]
        require(signature(root)[-1] == digest, 'Different native save')
        scout_tactical.verify(writer, root)
        scout_tactical.verify_spatial(root)
        location = 'Restored tactical battle'
        log = game = (root / 'campaign.log').read_text(errors='replace')
        queue = verify_dxvk_replay(log, (root / 'EngineFork/FoC/StarWarsG_vulkan.log').read_text(errors='replace'),
                                   tactical_slot=True)
        restore = scout.tactical_restore(log)
        require(queue['queued'] == restore['presented'], 'Incomplete restored presentation')
        proof = dict(restore['snapshots'], admissions=restore['admissions'])
    elif args.campaign:
        import scout_generations as scout
        location = 'Equal Footing campaign'
        log = (root / 'campaign.log').read_text(errors='replace')
        queue = verify_dxvk_replay(log, (root / 'EngineFork/FoC/StarWarsG_vulkan.log').read_text(errors='replace'),
                                   campaign_cycle=True)
        require(queue['queued'] == scout.cycle(log)['presented'], 'Incomplete campaign presentation')
        proof = scout.tactical_snapshots(log, require_admission=True)
        game = log.partition('Fork generation reason=battle_load phase=after')[2].partition(
            'Fork generation reason=mode_pop phase=after')[0]
    else:
        log = (root / 'fight.log').read_text(errors='replace')
        verify_dxvk_replay(log, (root / 'EngineFork/FoC/StarWarsG_vulkan.log').read_text(errors='replace'))
        game = log.partition('Skirmish battle ready:')[2]
        stats = analyze(game, 'worker')
        require(accepted(stats) and stats['exact_matches'] == stats['presented'], 'Incomplete replay')
        paid = gameplay_assets(log)
        verify_paid(paid)
        asset_coverage(paid)
        proof = coverage(paid)
    print(proof)
    if args.require_objects:
        objects = proof.get('objects', {})
        require(objects.get('either_inside') and objects.get('phase') and objects.get('lights'),
                'Missing verified object channels, lighting, closed phase or overlap')
    if args.require_compiler:
        require(proof.get('compiler', {}).get('either_inside'), 'No checked compiled draw during N+1')
    draw = proof['admissions']['example'] if campaign else proof['example']
    phase = proof['phase_example']
    if phase and (not campaign or phase['serial'] == draw['serial']):
        draw = phase
    detail = ''
    if draw is phase:
        detail = (f"<p>The marked return came from a closed opaque pass. The display drew {draw['meshes']} "
                  f"meshes in closed passes and applied {draw['groups']} effect orders from worker {draw['worker']}. "
                  "The order count covers all groups on the display.</p>")
        if draw['rebound']:
            detail += ("<p>After particle removal, the owner verified both visibility trees against live traversal "
                       "and rechecked geometry and material inputs before drawing.</p>")
    serial, pid = draw['serial'], draw['present_id']

    def receipt(prefix, key='serial', value=serial):
        rows = [fields(m[0]) for m in re.finditer(r'^Fork ' + prefix + r' .*?\b' + key + '='
                                                  + str(value) + r'\b.*$', game, re.M)]
        require(len(rows) == 1, 'Missing or duplicate ' + prefix)
        return rows[0]

    if args.restored_from:
        detail += (f"<p>The native save and restored spatial tree matched the private writer. "
                   f"Graphics retired {restore['presented']} displays in the restored generation. "
                   f"The first display established the restored state and is excluded from overlap evidence. "
                   f"Save SHA-256 {digest}.</p>")
    if campaign:
        tick = draw['sync'] + 1
        admission = receipt('display admission', 'sync', tick)
        step = receipt('fixed step', 'sync', tick)
        require(step['credit'] == admission['credit'] and step['mode'] == 2 and
                proof['admissions']['example']['serial'] == serial, 'Missing matched campaign admission')
        detail += (f"<p>After publishing this display, the owner admitted tick {tick} through the "
                   f"ordinary {step['hz']} Hz scheduler. The input pump had already run.</p>")
    frame = receipt('replay')
    present = receipt('present', 'id', pid)
    queue = receipt('vk enqueue', 'id', pid)
    require(not queue['status'] and log.splitlines().count(
        f"Fork vk result presenter={queue['presenter']} frame={queue['frame']} status=0") == 1,
        'Missing Vulkan result')
    bindings = receipt('tick bindings')
    material = receipt('endpoint material')
    origin = frame['queued']
    first, last = frame['first_draw'], frame['last_draw']
    start, end = draw['start'], draw['end']
    overlap = min(last, end) - max(first, start)
    require(overlap > 0 and origin <= start < draw['at'] < end, 'Missing tick overlap')

    def us(ns):
        return (ns - origin) / 1000

    def x(ns):
        return 222 + 770 * us(ns) / us(max(last, end))

    bars = []
    for y, label, begin, finish, color in (
            (52, f"Graphics {frame['consumer']}", first, last, '#126365'),
            (126, f"Simulation {frame['producer']}", start, end, '#324c88')):
        bars.append(f'<text x="14" y="{y+21}">{label}</text>'
                    f'<rect x="{x(begin)}" y="{y}" width="{x(finish)-x(begin)}" height="30" fill="{color}"/>'
                    f'<text x="14" y="{y+44}">{us(begin):.1f} to {us(finish):.1f} μs</text>')
    if 'compiler' in proof:
        compiler = receipt('endpoint compiler')
        if compiler['planned']:
            left, right = compiler['begin'], compiler['end']
            bars.append(f'<rect x="{x(left)}" y="38" width="{max(1, x(right)-x(left))}" '
                        'height="10" fill="#8539a0"/>')
            detail += (f"<p>The purple strip marks graphics compiling {compiler['planned']} pose uploads "
                       f"from +{us(left):.1f} to +{us(right):.1f} \u03bcs. "
                       f"{compiler['layout']} used the original register layout and "
                       f"{compiler['identity']} lacked a valid sealed batch. "
                       f"Allocation failures totaled {compiler['capacity']}.</p>")
        if compiler['submitted']:
            left, right = compiler['first'], compiler['last']
            bars.append(f'<path d="M{x(left)},80 V90 M{x(right)},80 V90" stroke="#8539a0" stroke-width="3"/>')
            inside = sum(start < at < end for at in {left, right})
            detail += (f"<p>The purple ticks mark the first and last of {compiler['submitted']} successful "
                       f"compiled draws at +{us(left):.1f} and +{us(right):.1f} \u03bcs. "
                       f"{inside} distinct timestamps fell within the next simulation tick. "
                       "The orange marker is selected independently.</p>")
    if 'objects' in proof:
        obj = receipt('endpoint objects')
        detail += (f"<p>Graphics rebuilt all observed object channels for {obj['complete']} draws, "
                   f"including {obj['phase']} in closed passes. These draws used {obj['matrices']} matrices, "
                   f"{obj['eyes']} eye positions and {obj['lights']} light directions. "
                   f"The upload combined {obj['dynamic']} computed and {obj['retained']} original float lanes. "
                   f"{obj['unsupported']} draws were ineligible and {obj['unresolved']} had no exact layout.</p>")
        if obj['complete']:
            left, right = obj['first'], obj['last']
            bars.append(f'<path d="M{x(left)},53 V63 M{x(right)},53 V63" stroke="#a6f6d6" stroke-width="4"/>')
            detail += (f"<p>Green marks show the first and last complete object returns "
                       f"at +{us(left):.1f} and +{us(right):.1f} microseconds.</p>")
    if 'Fork overlay serial=' in game:
        from overlay_frames import check_display
        hud = receipt('overlay')
        check_display(hud, frame)
        if hud['rendered']:
            t = hud['last']
            bars.append(f'<circle cx="{x(t)}" cy="67" r="5" fill="#fff" stroke="#172944" stroke-width="2"/>')
            when = "during" if start < t < end else "outside"
            detail += (f"<p>The white dot marks the last packed HUD draw at +{us(t):.1f} μs, "
                       f"{when} the next tick. Graphics expanded {hud['quads']} quads across "
                       f"{hud['submitted']} upload batches and submitted {hud['rendered']} HUD draws. "
                       f"Native batches on this display totaled {hud['cold'] + hud['capacity'] + hud['unsafe']}.</p>")
    if 'Fork sky geometry sync=' in game:
        from sky_frames import check_geometry, check_program, validate as check_sky
        if args.restored_from:
            print('Sky coverage including bootstrap', restore['sky'])
        elif not args.campaign:
            print('Sky coverage', check_sky(log))
        if re.search(r'^Fork sky geometry sync=\d+ serial=' + str(serial) + r' ', game, re.M):
            sky = receipt('sky geometry')
            tasks = receipt('sky inputs')
            check_geometry(frame, tasks, sky)
            if re.search(r'^Fork sky program sync=\d+ serial=' + str(serial) + r' ', game, re.M):
                program = receipt('sky program')
                status = check_program(frame, sky, program)
                if status == 'ready':
                    a, b = program['begin'], program['finish']
                    during = max(0, min(b, end) - max(a, start))
                    bars.append(f'<path d="M{x(a)},48 H{x(b)}" stroke="#813fc0" stroke-width="5"/>')
                    detail += (f"<p>The purple line marks graphics preparing {program['compiled']} sky transforms "
                               f"from +{us(a):.1f} to +{us(b):.1f} μs. That work overlapped the next simulation "
                               f"tick by {during/1000:.1f} μs. Material callbacks still ran on the owner.</p>")
                    if program.get('streams'):
                        stream = receipt('sky sorted')
                        if program['streams'] == 3:
                            packet = receipt('sky packet')
                            detail += (f"<p>One graphics dispatch executed {packet['executed']} sky commands, "
                                       f"including {packet['transforms']} dedicated world transforms.</p>")
                        if program['streams'] >= 2:
                            fetch = receipt('sky fetch')
                            detail += (f"<p>Graphics completed {fetch['completed']} ordered uploads. "
                                       f"{fetch['dynamic']} draws used checked dynamic vertex ranges, "
                                       f"including {fetch['quads']} with fixed quad indices and "
                                       f"{fetch['indexed']} with uploaded indices. "
                                       f"{fetch['screen']} used the static screen strip.</p>")
                        if stream['submitted']:
                            left, right = stream['first'], stream['last']
                            hits = sum(start < at < end for at in {left, right})
                            bars.append(f'<path d="M{x(left)},78 V87 M{x(right)},78 V87" '
                                        'stroke="#a43175" stroke-width="3"/>')
                            detail += (f"<p>The pink marks show the first and last returns from "
                                       f"{stream['submitted']} sky primitive draws at +{us(left):.1f} and "
                                       f"+{us(right):.1f} μs. {hits} of these timestamps fell inside the next tick. "
                                       f"Graphics prepared {stream['ops']} operations in {stream['runs']} runs. "
                                       "The original callbacks still determined the order.</p>")
                else:
                    detail += (f"<p>The sky used the original shader uploads for this display. "
                               f"The recorded fallback reason was {status}.</p>")
            left, right = sky['first'], sky['last']
            bars.append(f'<path d="M{x(left)},58 V76 M{x(right)},58 V76" stroke="#ffd781" stroke-width="3"/>')
            inside = sum(start < at < end for at in {left, right})
            detail += (f"<p>The gold marks show the first and last of {sky['submitted']} draws using sky geometry "
                       f"published by simulation. They returned at +{us(left):.1f} and +{us(right):.1f} μs. "
                       f"Of those timestamps, {inside} fell inside the next tick. "
                       f"Another {tasks['pinned']} sky tasks used private geometry. "
                       "Pose and lighting coverage differ.</p>")
            if re.search(r'^Fork sky fixed sync=\d+ serial=' + str(serial) + r' ', game, re.M):
                fixed = receipt('sky fixed')
                direct = receipt('sky draws')
                require(fixed['sync'] == direct['sync'] == frame['sync']
                        and fixed['generation'] == direct['generation'] == frame['generation']
                        and 0 < fixed['count'] <= direct['count'] <= min(sky['submitted'], frame['tick_worlds']),
                        'Invalid fixed-function sky receipt')
                detail += (f"<p>Of {direct['count']} direct sky draws, {fixed['count']} used a world "
                           "transform rebuilt on the graphics thread for the fixed-function pipeline.</p>")
            if re.search(r'^Fork sky facing sync=\d+ serial=' + str(serial) + r' ', game, re.M):
                facing = receipt('sky facing')
                oriented = facing['projected'] + facing['relative']
                require(facing['generation'] == frame['generation'] and facing['sync'] == frame['sync']
                        and oriented <= min(frame['derived_worlds'], sky['submitted']), 'Invalid facing receipt')
                detail += (f"<p>Graphics rebuilt {oriented} camera-facing sky submissions from numeric inputs. "
                           f"{facing['projected']} used the projected light and {facing['relative']} used "
                           f"the camera position. {facing['fallback']} proposed submissions fell back. "
                           "These counts exclude direct simulation poses. The gold marks cover the layer.</p>")
        else:
            detail += "<p>No shared sky draw was verified on this display.</p>"
    marker = x(draw['at'])
    html = f"""<!DOCTYPE html><html lang="en"><meta charset="utf-8">
<title>{location} | Simulation and graphics</title>
<style>body{{font:17px/1.5 Segoe UI,sans-serif;color:#152e44;max-width:1020px;margin:4% auto;padding:0 3%}}
header,footer{{font-size:15px;color:#456079}}svg{{width:100%;font-size:16px;fill:#173144;background:#f5f8fd}}
p{{overflow-wrap:anywhere}}footer{{border-top:1px solid #c2d4df;padding-top:12px;overflow-wrap:anywhere}}</style>
<header>STOCK SPACE BATTLE &nbsp; / &nbsp; {location.upper()} &nbsp; / &nbsp; CPU TIMELINE</header>
<h1>Snapshot {serial} overlapped tick {draw['sync'] + 1} by {overlap/1000:.1f} μs</h1>
<p>Simulation published assets for tick {draw['sync']} in sequence {draw['sequence']}.
The graphics worker submitted {frame['draws']} draws. Of these, {frame['inside']} returned during the next tick.</p>
<svg viewBox="0 0 1020 206" role="img" aria-label="Draw returns overlaid with the following simulation tick">
<text x="14" y="25">Microseconds since submission</text>
<rect x="{x(max(first, start))}" y="34" width="{x(min(last, end))-x(max(first, start))}" height="150" fill="#d1e5f4"/>
{''.join(bars)}<path d="M{marker} 42V176" stroke="#d76316" stroke-width="3"/>
<circle cx="{marker}" cy="67" r="6" fill="#ffb466"/></svg>
<p>The orange marker at <b>+{us(draw['at']):.1f} μs</b> identifies a successful draw using pose {draw['id']}
and geometry from the simulation. This display submitted {bindings['submitted']} such geometry bindings
and applied {material['applied']} matched material lists. The material count covers the display as a whole.</p>
{detail}\n<p>Queue delay was {us(frame['start']):.1f} μs. The producer waited {frame['wait']/1000:.1f} μs.
Present {pid} succeeded at +{us(present['at']):.1f} μs. Vulkan reported success for frame {queue['frame']}.</p>
<p>These intervals measure CPU work. They include intervening state calls and do not measure GPU completion,
scanout or individual pixel visibility. Scene callbacks, HUD layout and presentation still run on the owner.</p>
<footer>{args.build} · {root.name} · {origin} ns · device generation {frame['generation']}
<br>StarWarsG.exe SHA-256 {sha}</footer></html>
"""
    name = 'restored' if args.restored_from else 'campaign' if args.campaign else 'endpoint'
    target = exe.parent / f'{name}-{args.profile}.html'
    require(target.resolve() == target, 'Unexpected output destination')
    target.write_text(html, encoding='utf-8', newline='\r\n')
    print(target, 'overlap ns', overlap)


if __name__ == '__main__':
    main()
