"""Regression checks for legacy recordings and UTC continuity validation."""
import contextlib
import csv
import io
import tempfile
import unittest
from pathlib import Path

from inspect_recording import inspect


class RecordingValidation(unittest.TestCase):
    def check_recording(self, utc=True, bad_offset=False, bad_status=False):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'S000001.CSV'
            rows = []
            for i in range(3):
                row = dict(timestamp_us=1000000 + i * 20000, device_id='GAS_1',
                           session_id='S000001', calibration_status='VALID',
                           pedal_position_estimate='')
                for field in ('accel_x', 'accel_y', 'accel_z', 'gyro_x', 'gyro_y',
                              'gyro_z', 'quat_w', 'quat_x', 'quat_y', 'quat_z', 'foot_angle'):
                    row[field] = 1 if field == 'quat_w' else 0
                if utc:
                    row['utc_timestamp_us'] = 1791441651000000 + i * 20000 + (1000 if bad_offset and i == 2 else 0)
                    row['utc_status'] = 'INVALID' if bad_status and i == 2 else 'VALID'
                rows.append(row)
            with path.open('w', newline='') as stream:
                writer = csv.DictWriter(stream, fieldnames=list(rows[0]))
                writer.writeheader()
                writer.writerows(rows)
            with contextlib.redirect_stdout(io.StringIO()):
                return inspect(path)

    def test_legacy(self):
        self.assertTrue(self.check_recording(utc=False))

    def test_valid_utc(self):
        self.assertTrue(self.check_recording())

    def test_utc_clock_jump_rejected(self):
        self.assertFalse(self.check_recording(bad_offset=True))

    def test_invalid_utc_rejected(self):
        self.assertFalse(self.check_recording(bad_status=True))


if __name__ == '__main__':
    unittest.main()
