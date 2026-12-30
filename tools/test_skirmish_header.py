"""Native local skirmish headers keep the seed separate from frame numbers."""
import struct
import unittest

from test_combat import skirmish_header


def recording(seed=1234, end=3755, count=2):
    def chunk(tag, data):
        return struct.pack('<II', tag, len(data)) + data

    def field(tag, data):
        return bytes((tag, len(data))) + data

    tags = (102, 103, 104, 105, 106, 107, 108, 109, 119, 110, 111, 112, 113, 114, 115)
    roster = b''.join(field(i, bytes([player])) for player in (0, 1) for i in tags)
    header = (field(100, b'.\\Data\\Art\\Maps\\_MP_SPACE_GEONOSIS.TED\0') +
              field(101, struct.pack('<I', end)) + field(116, b'\1') +
              field(117, struct.pack('<I', seed)) + field(118, bytes(36)) + roster)
    return chunk(0, chunk(50, header) + chunk(51, b'') + chunk(52, b'') +
                 chunk(53, struct.pack('<III', count, 101, 374)))


class LiveSkirmish(unittest.TestCase):
    def test_seed_is_independent_of_end_frame(self):
        old = skirmish_header(recording(0xffffffff))
        self.assertEqual(old, skirmish_header(recording(0xffffffff, 5010)))
        self.assertEqual((old[0], old[2]), (0xffffffff, [101, 374]))
        self.assertNotEqual(old[1], skirmish_header(recording(0))[1])

    def test_rejects_incomplete_or_different_recordings(self):
        data = recording()
        for invalid in (data[:-1], data + b'x', data.replace(b'GEONOSIS', b'ALDERAAN'),
                        recording(count=3), data.replace(b'\x75\x04', b'\x65\x04')):
            with self.assertRaises(RuntimeError):
                skirmish_header(invalid)
