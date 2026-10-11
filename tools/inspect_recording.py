"""Inspect a stopped Checkpoint 7 CSV: py tools/inspect_recording.py FILE.CSV."""
import argparse
import csv
import math
import statistics
from datetime import datetime, timezone
from pathlib import Path


def inspect(path):
    errors = []
    times = []
    angles = []
    ids = set()
    utc_times = []
    utc_offset = None
    numeric = ('accel_x', 'accel_y', 'accel_z', 'gyro_x', 'gyro_y', 'gyro_z',
               'quat_w', 'quat_x', 'quat_y', 'quat_z', 'foot_angle')
    required = {'timestamp_us', 'device_id', 'session_id',
                'calibration_status', 'pedal_position_estimate', *numeric}
    with path.open(newline='', encoding='utf-8') as stream:
        reader = csv.DictReader(stream)
        columns = set(reader.fieldnames or [])
        has_utc = columns == required | {'utc_timestamp_us', 'utc_status'}
        if columns != required and not has_utc:
            raise ValueError('Unexpected CSV header; use the documented Checkpoint 7 schema')
        for number, row in enumerate(reader, 2):
            try:
                if None in row or any(v is None for v in row.values()):
                    raise ValueError('wrong column count / partial row')
                timestamp = int(row['timestamp_us'])
                values = {key: float(row[key]) for key in numeric}
                if timestamp < 0 or not all(math.isfinite(v) for v in values.values()):
                    raise ValueError('invalid time or non-finite value')
                if times and timestamp <= times[-1]:
                    raise ValueError('timestamp not strictly increasing')
                if row['session_id'] != path.stem:
                    raise ValueError('session ID differs from original filename')
                if not row['device_id'] or row['calibration_status'] != 'VALID':
                    raise ValueError('missing device ID or invalid calibration')
                if has_utc:
                    utc = int(row['utc_timestamp_us'])
                    if row['utc_status'] != 'VALID' or not 1704067200000000 <= utc < 4102444800000000:
                        raise ValueError('UTC invalid or outside supported calendar range')
                    if utc_times and utc <= utc_times[-1]:
                        raise ValueError('UTC not strictly increasing')
                    offset = utc - timestamp
                    if utc_offset is not None and offset != utc_offset:
                        raise ValueError('UTC/boot clock offset changed within recording')
                    utc_offset = offset
                    utc_times.append(utc)
                ids.add(row['device_id'])
                times.append(timestamp)
                angles.append(values['foot_angle'])
            except (ValueError, TypeError) as exc:
                errors.append(f'line {number}: {exc}')
    if len(ids) != 1:
        errors.append('expected exactly one device ID')
    if len(times) < 2:
        errors.append('fewer than two valid rows')
    print(f'{path}: rows={len(times)} device_ids={sorted(ids)}')
    if len(times) >= 2:
        gaps = [b-a for a, b in zip(times, times[1:])]
        duration = (times[-1]-times[0])/1e6
        print(f'duration={duration:.3f}s mean_rate={(len(times)-1)/duration:.2f}Hz '
              f'median_gap={statistics.median(gaps)/1000:.3f}ms max_gap={max(gaps)/1000:.3f}ms')
        print(f'angle_range={min(angles):.2f}..{max(angles):.2f} degrees')
        largest = sorted(enumerate(gaps, 2), key=lambda item: item[1], reverse=True)[:5]
        print('largest gaps (data row, ms):', [(n, round(g/1000, 3)) for n, g in largest])
    for error in errors[:20]:
        print('FAIL:', error)
    if len(errors) > 20:
        print(f'... {len(errors)-20} further errors')
    print('STRUCTURE FAIL' if errors else 'STRUCTURE PASS; compare rate/gaps and duration with physical test evidence')
    if utc_times:
        print('UTC span:', datetime.fromtimestamp(utc_times[0]/1e6, timezone.utc).isoformat(),
              '..', datetime.fromtimestamp(utc_times[-1]/1e6, timezone.utc).isoformat())
        print('UTC continuity checked; absolute accuracy and RaceBox alignment require separate evidence.')
    else:
        print('UTC unavailable; physical movement, battery runtime and RaceBox alignment require separate evidence.')
    return not errors


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('csv', type=Path)
    args = parser.parse_args()
    try:
        passed = inspect(args.csv)
    except (OSError, ValueError) as exc:
        parser.exit(1, f'FAIL: {exc}\n')
    raise SystemExit(0 if passed else 1)
