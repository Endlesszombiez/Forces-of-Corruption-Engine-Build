"""Offline coverage and symbolization tests for analyze_behavior_costs."""
from contextlib import redirect_stdout
import hashlib
import io
import json
from pathlib import Path
import struct
import unittest
from unittest.mock import patch

import analyze_behavior_costs as costs


OWNER = 'Fork depth owner sync=0 draw=1 rva=10ab calls=3 ns=6000000\n'
SUMMARY = 'Fork depth owners sync=0 draw=1 calls=3 missed=0\n'
WORK = 'Fork draw work sync=0 hierarchy=2 projected=0 depth_draw=7000000 depth_draw_calls=2\n'
DRAW = OWNER + SUMMARY + WORK
EMPTY = 'Fork depth owners sync=0 draw=2 calls=0 missed=0\n' + WORK
BEHAVIOR = 'Fork behavior sync=0 rva=10ab calls=1 ns=1000000\n'


class DepthOwnerTests(unittest.TestCase):
    def test_repeats_empty_draw_skipped_sync_and_unrelated_lines(self):
        last = ('Fork depth owner sync=4 draw=3 rva=1020 calls=1 ns=1000000\n'
                'Fork depth owner sync=4 draw=3 rva=10ab calls=2 ns=0\n'
                'Fork depth owners sync=4 draw=3 calls=3 missed=0\n'
                'Fork draw work sync=4 hierarchy=1 projected=0\n')
        log = OWNER + BEHAVIOR + SUMMARY + 'Fork replay sync=0 present_id=100\n' + WORK + EMPTY + last
        self.assertEqual(costs.summarize_depth_owners(log, 0, 5),
                         ([(0x10ab, [5, 6000000]), (0x1020, [1, 1000000])], 3, 0, 4))
        self.assertEqual(costs.summarize_depth_owners(log.replace('missed=0', 'missed=1', 1), 4, 5),
                         ([(0x1020, [1, 1000000]), (0x10ab, [2, 0])], 1, 4, 4))

    def test_reject_incomplete_or_inconsistent_groups(self):
        for log in ('', BEHAVIOR, EMPTY, WORK, OWNER, OWNER + SUMMARY,
                    SUMMARY + WORK, OWNER + WORK, DRAW + WORK, DRAW + DRAW,
                    OWNER + SUMMARY + SUMMARY + WORK, OWNER + SUMMARY + OWNER + WORK,
                    OWNER + OWNER + SUMMARY.replace('calls=3', 'calls=6') + WORK,
                    OWNER + SUMMARY.replace('calls=3', 'calls=2') + WORK,
                    OWNER + SUMMARY.replace('draw=1', 'draw=2') + WORK,
                    OWNER + SUMMARY + WORK.replace('sync=0', 'sync=1'),
                    DRAW + EMPTY.replace('draw=2', 'draw=3'),
                    DRAW.replace('draw=1', 'draw=0'), DRAW.replace('missed=0', 'missed=1'),
                    DRAW.replace('missed=0', ''), DRAW.replace('rva=10ab', 'rva=xyz'),
                    DRAW.replace('ns=6000000', 'ns=-1'), DRAW.replace('calls=3', 'calls=0')):
            with self.subTest(log=log), self.assertRaises(ValueError):
                costs.summarize_depth_owners(log, 0, 4)

    def test_both_modes_verify_package_and_share_symbolizer(self):
        # Synthetic PE section at RVA 0x1000, with a near jump from 0x10ab to 0x10c0.
        image = bytearray(1024)
        struct.pack_into('<I', image, 60, 64)
        struct.pack_into('<4s2xH', image, 64, b'PE\0\0', 1)
        struct.pack_into('<III12xI', image, 64+24+12, 0x1000, 512, 512, 0x20000000)
        struct.pack_into('<Bi', image, 512+0xab, 0xe9, 0x10)
        digest = hashlib.sha256(image).hexdigest()
        artifacts = {'starwars_engine.exe': digest, 'starwars_engine.pdb': hashlib.sha256(b'pdb').hexdigest()}
        files = {'result.json': json.dumps({'artifacts': artifacts}).encode(),
                 'case.json': json.dumps({'exe': digest}).encode(),
                 'StarWarsG.exe': image, 'starwars_engine.pdb': b'pdb'}
        argv = ['analyze_behavior_costs.py', 'fixture', 'record', '--start', '0', '--stop', '0']
        with (patch.object(Path, 'read_bytes', lambda path: files[path.name]),
              patch.object(Path, 'read_text', return_value=DRAW + BEHAVIOR + EMPTY),
              patch.object(costs.subprocess, 'check_output', return_value='Symbol\nfile:99\n') as run,
              patch('sys.argv', argv)):
            with redirect_stdout(io.StringIO()) as out:
                costs.main()
            self.assertIn('per tick across 1 ticks', out.getvalue())
            self.assertIn('1.0000 ms     1.00 calls 0x10ab Symbol', out.getvalue())
            argv.append('--depth-owners')
            with redirect_stdout(io.StringIO()) as out:
                costs.main()
            self.assertIn('per draw across 2 draws (sync 0..0)', out.getvalue())
            self.assertIn('3.0000 ms     1.50 calls 0x10ab Symbol', out.getvalue())
            self.assertEqual(run.call_args_list[0], run.call_args_list[1])
            self.assertEqual(run.call_args.args[0][-1], '0x10c0')
            for key, bad in (('StarWarsG.exe', b'other'), ('starwars_engine.pdb', b'other'),
                             ('case.json', b'{"exe":"other"}')):
                with patch.dict(files, {key: bad}), self.assertRaisesRegex(ValueError, 'Mismatched package'):
                    costs.main()
            self.assertEqual(run.call_count, 2)


if __name__ == '__main__':
    unittest.main()
