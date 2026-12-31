"""Synthetic complete and mismatched single-use display receipts."""
import re
import unittest

from endpoint_assets import coverage, fixed_camera
from test_frame_overlap import replay, tick
from test_shader_channels import SAMPLE, STORAGE
from test_tick_assets import PAGE, PAID, evidence
from test_tick_shadow_orders import EYE, LEASE
from test_view_snapshot import RECORD


ENDPOINT = LEASE.replace('tick lease', 'endpoint assets')
MATERIAL = 'Fork endpoint material serial=2 applied=4\n'
POSE = ('Fork pose commands sync=123 serial=2 draws=4 endpoints=3 inside=2 sourced=1 '
        'id=9223372036854775809 at=388\n')
DRAW = 'Fork endpoint draw serial=2 id=9223372036854775809 at=388\n'
DISPLAY = (replay(2).rstrip() + ' quads=8 moved=0 meshes=6 other_meshes=0 adopted=0 billboards=2'
           ' worlds=4 rejected_worlds=0 tick_worlds=2 optional=0 derived_worlds=1\n')
COMPILER = ('Fork endpoint compiler serial=2 planned=3 compiled=2 submitted=2 layout=1 identity=0 capacity=1 '
            'begin=240 end=300 first=350 last=387\n')
OBJECTS = ('Fork endpoint objects serial=2 complete=2 phase=0 matrices=3 affine=1 eyes=1 lights=2 triples=1 '
           'dynamic=55 retained=9 unsupported=0 unresolved=1 first=350 last=387\n')
CHECKED = EYE.replace('endpoint=0', 'endpoint=1')
VALID = (PAID + PAGE + CHECKED + evidence(2).replace(LEASE, LEASE + ENDPOINT) + MATERIAL
         + tick() + DRAW + POSE + DISPLAY)


class EndpointAssets(unittest.TestCase):
    def reject(self, changes):
        for old, new in changes:
            with self.subTest(old=old, new=new):
                self.assertIn(old, VALID)
                with self.assertRaises(RuntimeError):
                    coverage(VALID.replace(old, new, 1))

    def test_direct_paid_return(self):
        proof = coverage(VALID)
        self.assertEqual(proof['example'], dict(serial=2, sequence=7, sync=123, present_id=12,
                                               id=2**63 + 1, at=388, start=360, end=600))
        self.assertEqual([proof[k] for k in ('leases', 'checked', 'exact', 'overlaps', 'presented',
                                             'submissions', 'applications')], [1, 1, 1, 1, 1, 4, 4])
        earlier = POSE.replace('sourced=1', 'sourced=2').replace('at=388', 'at=387').replace(
            '9223372036854775809', '4611686018427387906')
        self.assertEqual(coverage(VALID.replace(POSE, earlier)), proof)

    def test_missing_duplicate_and_malformed(self):
        for line in (PAGE, PAID, LEASE, ENDPOINT, CHECKED, MATERIAL, DRAW, POSE, tick(), DISPLAY):
            self.reject([(line, ''), (line, line * 2), (line, line.rstrip() + ' bad=2\n')])
        self.reject([(LEASE + ENDPOINT, ENDPOINT + LEASE), ('lease serial=2', 'lease serial=3'),
                     ('sequence=7', 'sequence=6'), ('generation=4', 'generation=5'),
                     ('endpoint assets serial=2', 'endpoint assets serial=3'),
                     ('endpoint draw serial=2', 'endpoint draw serial=1'),
                     ('endpoint material serial=2', 'endpoint material serial=3')])

    def test_unavailable_and_dependent(self):
        miss = 'Fork endpoint unavailable serial=3 reason=scene\n'
        self.assertEqual(coverage(VALID + miss + replay(3))['unavailable'], {'scene': 1})
        for extra in (miss, miss.replace('serial=3', 'serial=2'), RECORD, STORAGE,
                      SAMPLE.replace('source=3', 'source=2'), SAMPLE.replace('serial=4', 'serial=2'),
                      'Fork borrowed geometry serial=2 source=1 uploads=1 bytes=4 unique=4 quads=0\n',
                      'Fork visibility mismatch serial=2 tree=0\n'):
            with self.subTest(extra=extra), self.assertRaises(RuntimeError):
                coverage(VALID + extra)

    def test_geometry_material_and_visibility(self):
        self.reject([('applied=4', 'applied=0'), ('applied=4', 'applied=6'),
                     ('hits=3 values=10', 'hits=0 values=0'), ('hits=5', 'hits=0'),
                     ('submitted=4', 'submitted=3'), ('submitted=5', 'submitted=3'),
                     ('meshes=6 errors=0', 'meshes=6 errors=1'), ('checked=1', 'checked=0'),
                     ('endpoint=1', 'endpoint=0'), ('visible=1', 'visible=0'),
                     ('visible=1', 'visible=7'), ('source=0', 'source=1'),
                     ('worker=789', 'worker=123'), ('end=40', 'end=112')])

    def test_compiler_receipts(self):
        self.assertNotIn('compiler', coverage(VALID))
        proof = coverage(VALID + COMPILER)['compiler']
        self.assertEqual(proof, dict(planned=3, compiled=2, submitted=2, layout=1, identity=0, capacity=1,
                                     duration_ns=60, first_inside=0, last_inside=1, either_inside=1))
        # The separate returns need not match the endpoint marker at 388.
        both = COMPILER.replace('first=350', 'first=380')
        stats = coverage(VALID + both)['compiler']
        self.assertEqual([stats[k] for k in ('first_inside', 'last_inside', 'either_inside')], [1, 1, 1])
        edge = COMPILER.replace('last=387', 'last=360')
        self.assertEqual(coverage(VALID + edge)['compiler']['either_inside'], 0)
        one = COMPILER.replace('compiled=2 submitted=2 layout=1', 'compiled=1 submitted=1 layout=2')
        self.assertEqual(coverage(VALID + one.replace('first=350', 'first=387'))['compiler']['submitted'], 1)
        with self.assertRaises(RuntimeError):
            coverage(VALID + one)

    def test_compiler_no_submissions(self):
        empty = ('Fork endpoint compiler serial=2 planned=0 compiled=0 submitted=0 layout=0 identity=0 capacity=4 '
                 'begin=0 end=0 first=0 last=0\n')
        stats = coverage(VALID + empty)['compiler']
        self.assertEqual((stats['capacity'], stats['duration_ns'], stats['either_inside']), (4, 0, 0))
        for reason in ('identity', 'layout'):
            missed = (empty.replace('planned=0', 'planned=3').replace(reason + '=0', reason + '=3')
                      .replace('begin=0 end=0', 'begin=222 end=555'))
            self.assertEqual(coverage(VALID + missed)['compiler'][reason], 3)
        for bad in (empty.replace('begin=0', 'begin=222'), empty.replace('end=0', 'end=300'),
                    empty.replace('first=0 last=0', 'first=380 last=400')):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                coverage(VALID + bad)

    def test_invalid_compiler(self):
        for old, new in [('serial=2', 'serial=3'), ('planned=3', 'planned=4'), ('compiled=2', 'compiled=1'),
                         ('submitted=2', 'submitted=1'), ('layout=1 identity=0', 'layout=0 identity=1'),
                         ('begin=240', 'begin=221'), ('begin=240', 'begin=301'), ('end=300', 'end=351'),
                         ('begin=240 end=300', 'begin=0 end=0'), ('first=350', 'first=332'),
                         ('first=350', 'first=388'), ('last=387', 'last=445'), ('capacity=1', 'capacity=-1'),
                         ('planned=3 compiled=2 submitted=2 layout=1', 'planned=4 compiled=4 submitted=4 layout=0')]:
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                coverage(VALID + COMPILER.replace(old, new))
        for bad in (COMPILER + VALID, VALID + COMPILER * 2, VALID + COMPILER.rstrip() + ' extra=1'):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                coverage(bad)

    def test_compiler_requires_every_lease_even_without_overlap_marker(self):
        extra = (VALID.removeprefix(PAID + PAGE).replace(tick(), '').replace(DRAW, '')
                 .replace('serial=2', 'serial=3').replace('id=12 ', 'id=13 '))
        receipt = COMPILER.replace('serial=2', 'serial=3')
        log = VALID + COMPILER + extra + receipt
        proof = coverage(log)
        self.assertEqual((proof['leases'], proof['overlaps']), (2, 1))
        self.assertEqual((proof['compiler']['submitted'], proof['compiler']['duration_ns']), (4, 120))
        self.assertEqual(proof['compiler']['either_inside'], 1)  # No endpoint draw for the second display.
        for bad in (extra, extra.replace('pose commands sync=123', 'pose commands sync=122') + receipt,
                    extra.replace('shared=4 submitted=4', 'shared=1 submitted=1') + receipt,
                    extra.replace(POSE.replace('serial=2', 'serial=3'), '') + receipt):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                coverage(VALID + COMPILER + bad)

    def test_object_channels(self):
        log = VALID + COMPILER
        self.assertNotIn('objects', coverage(log))
        proof = coverage(log + OBJECTS)['objects']
        self.assertEqual(proof, dict(complete=2, phase=0, matrices=3, affine=1, eyes=1, lights=2, triples=1,
                                     dynamic=55, retained=9, unsupported=0, unresolved=1, either_inside=1))
        _, phase = self.immediate_order()
        self.assertEqual(coverage(log + phase + OBJECTS.replace('phase=0', 'phase=1'))['objects']['phase'], 1)
        # Only the partial reconstruction falls inside the next tick.
        one = ('Fork endpoint objects serial=2 complete=1 phase=0 matrices=1 affine=0 eyes=0 lights=0 triples=0 '
               'dynamic=16 retained=1004 unsupported=1 unresolved=1 first=350 last=350\n')
        proof = coverage(log + one)
        self.assertEqual((proof['compiler']['either_inside'], proof['objects']['either_inside']), (1, 0))
        with self.assertRaises(RuntimeError):
            coverage(log + one.replace('last=350', 'last=387'))

    def test_object_misses(self):
        empty = ('Fork endpoint objects serial=2 complete=0 phase=0 matrices=0 affine=0 eyes=0 lights=0 triples=0 '
                 'dynamic=0 retained=0 unsupported=1 unresolved=2 first=0 last=0\n')
        self.assertEqual(coverage(VALID + COMPILER + empty)['objects']['either_inside'], 0)
        rejected = ('Fork endpoint compiler serial=2 planned=3 compiled=0 submitted=0 layout=0 identity=3 capacity=1 '
                    'begin=240 end=300 first=0 last=0\n')
        self.assertEqual(coverage(VALID + rejected + empty.replace('unsupported=1 unresolved=2',
                                                                  'unsupported=0 unresolved=0'))['objects']['complete'], 0)
        with self.assertRaises(RuntimeError):
            coverage(VALID + rejected + empty)
        for key in ('matrices', 'eyes', 'lights', 'dynamic', 'retained', 'first', 'last'):
            with self.subTest(key=key), self.assertRaises(RuntimeError):
                coverage(VALID + COMPILER + empty.replace(key + '=0', key + '=1'))

    def test_invalid_object_channels(self):
        for old, new in [('serial=2', 'serial=3'), ('phase=0', 'phase=1'), ('unresolved=1', 'unresolved=0'),
                         ('unsupported=0', 'unsupported=1'), ('matrices=3', 'matrices=7'),
                         ('matrices=3', 'matrices=1'), ('affine=1', 'affine=3'), ('eyes=1', 'eyes=3'),
                         ('lights=2', 'lights=3'), ('triples=1', 'triples=3'), ('dynamic=55', 'dynamic=56'),
                         ('retained=9', 'retained=10'), ('retained=9', 'retained=1989'), ('first=350', 'first=349'), ('last=387', 'last=388'),
                         ('last=387', 'last=349')]:
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                coverage(VALID + COMPILER + OBJECTS.replace(old, new))
        for bad in (OBJECTS, COMPILER + OBJECTS * 2, COMPILER + OBJECTS.rstrip() + ' extra=1'):
            with self.subTest(bad=bad), self.assertRaises(RuntimeError):
                coverage(VALID + bad)

    def test_object_coverage_requires_all_compilers(self):
        log = VALID + COMPILER + OBJECTS
        extra = (log.removeprefix(PAID + PAGE).replace(tick(), '').replace(DRAW, '')
                 .replace('serial=2', 'serial=3').replace('id=12 ', 'id=13 '))
        proof = coverage(log + extra)['objects']
        self.assertEqual((proof['complete'], proof['dynamic'], proof['either_inside']), (4, 110, 1))
        with self.assertRaises(RuntimeError):
            coverage(VALID + COMPILER + extra)

    def test_retired_membership(self):
        previous = replay(1, inside=0, sample=0).replace('at=701', 'at=105')
        for key, value in [('queued', 55), ('start', 65), ('first_draw', 75), ('last_draw', 85), ('end', 100)]:
            previous = re.sub(rf'\b{key}=\d+', f'{key}={value}', previous)
        both = ''.join(f'Fork visibility rebound serial=2 tree={i} visible=1 revision=40\n'
                       + CHECKED.replace('tree=0', f'tree={i}') for i in (0, 1))
        proof = 'Fork endpoint rebound serial=2 prior=38 revision=40\n'
        log = ('Fork scene retired serial=1 groups=2\n' + previous +
               VALID.replace(CHECKED, both).replace(ENDPOINT, ENDPOINT + proof))
        self.assertEqual(coverage(log)['rebound_presented'], 1)
        for old, new in [(proof, ''), ('groups=2', 'groups=1'), ('prior=38', 'prior=40'),
                         ('revision=40', 'revision=41'), ('tree=1 visible=1', 'tree=1 visible=0'),
                         ('tree=1 entries=6', 'tree=0 entries=6'), ('end=100', 'end=112'),
                         ('at=105', 'at=115'), ('consumer=456', 'consumer=123'),
                         ('present_id=11', 'present_id=12'), ('last_draw=85', 'last_draw=110')]:
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                coverage(log.replace(old, new, 1))

    def test_pending_removal_without_skipping_callbacks(self):
        pending = 'Fork removal collection serial=2 sequence=7 pending=13\n'
        report = coverage(pending + VALID)
        self.assertEqual((report['pending'], report['pending_leases'], report['pending_presented']), (1, 1, 1))
        for before, after in [('pending=13', 'pending=0'), ('serial=2', 'serial=1'), ('sequence=7', 'sequence=6')]:
            with self.assertRaises(RuntimeError):
                coverage(pending.replace(before, after) + VALID)

    def immediate_order(self):
        groups = ('Fork opaque groups serial=2 thread=888 sealed=7 offered=2 attempts=2 accepted=1 groups=2 tasks=5 '
                  'sorted=0 busy=0 unsupported=1 late=1 invalid=0 changed=0 capacity=0 local=4 closed=4 '
                  'phase=0 skin=1 material=0 technique=0 registry=0\n')
        block = ('Fork phase blocks serial=2 compiled=1 capacity=0 submitted=1 sampled=0 meshes=0\n'
                 'Fork owned phase serial=2 offered=1 closed=1 partial=0 unknown=0 nested=0 expected=4 began=1 '
                 'ended=1 meshes=4 states=3 geometry=6 retained=6 resources=0 inherited=0 first_use=0 '
                 'conflicts=0 first=380 last=400 errors=0\n')
        extra = (groups + block + 'Fork endpoint order serial=2 groups=2\n'
                 + DRAW.replace('endpoint draw', 'endpoint phase'))
        return groups, extra

    def test_fixed_camera(self):
        from test_tick_shadow_orders import FIT, PAIR
        _, extra = self.immediate_order()
        pending = 'Fork removal collection serial=2 sequence=7 pending=13\n'
        log = pending + FIT + PAIR + VALID + extra
        proof = fixed_camera(log, 123, 124, verify=True)
        self.assertEqual(proof['pending_presented'], 1)
        self.assertEqual(proof['shadows']['pairs'], 1)
        with self.assertRaises(RuntimeError):
            fixed_camera(log, 123, 124, verify=True, require_prefix=True)
        prefix = 'Fork bounds prefix serial=2 remaining=3 exact=1\n'
        eye = CHECKED.replace('entries=6 visible=1', 'entries=48 visible=25')
        current = pending + VALID.replace(CHECKED, eye + prefix + FIT + PAIR) + extra
        proof = fixed_camera(current, 123, 124, verify=True, require_prefix=True)
        self.assertEqual(proof['shadows']['prefix_overlapping'], 1)
        for line in (pending, extra, FIT, PAIR, tick(), PAGE, PAID):
            with self.subTest(line=line), self.assertRaises(RuntimeError):
                fixed_camera(log.replace(line, ''), 123, 124, verify=True)
        for start, stop in ((122, 123), (124, 125), (123, 123)):
            with self.assertRaises(RuntimeError):
                fixed_camera(log, start, stop, verify=True)

    def test_immediate_order(self):
        groups, extra = self.immediate_order()
        self.assertEqual(coverage(VALID + extra)['phase_presented'], 1)
        for old, new in [('thread=888', 'thread=123'), ('sorted=0', 'sorted=1'), ('submitted=1', 'submitted=0'),
                         ('ended=1', 'ended=0'), ('groups=2', 'groups=1'), (groups, ''),
                         ('at=388', 'at=399'), ('first=380', 'first=390')]:
            with self.subTest(old=old), self.assertRaises(RuntimeError):
                coverage(VALID + extra.replace(old, new, 1))

    def test_return_and_presentation(self):
        self.reject([('sourced=1', 'sourced=0'), ('sourced=1', 'sourced=3'),
                     ('id=9223372036854775809', 'id=4611686018427387906'),
                     ('at=388', 'at=389'), ('start=360', 'start=388'), ('end=600', 'end=388'),
                     ('sync=124', 'sync=125'), ('first_draw=333', 'first_draw=389'),
                     ('present_id=12', 'present_id=11'), ('mode=worker', 'mode=inline'),
                     ('consumer=456', 'consumer=123'), ('at=702', 'at=554'),
                     (DISPLAY, DISPLAY.replace('status=0', 'status=141953144'))])
