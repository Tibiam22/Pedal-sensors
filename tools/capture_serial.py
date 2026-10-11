"""Capture bounded Feather serial evidence with reset control lines inactive."""
import argparse
import time
from pathlib import Path

import serial

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--port', default='COM3')
parser.add_argument('--seconds', type=float, default=15)
parser.add_argument('--output', type=Path, required=True)
parser.add_argument('--set-utc', action='store_true', help='Set RTC from host Unix UTC at a second boundary after startup')
parser.add_argument('--query-time', action='store_true')
parser.add_argument('--quiet', action='store_true', help='Save all evidence without echoing serial traffic to the terminal')
args = parser.parse_args()
if not 0 < args.seconds <= 300:
    parser.error('--seconds must be between 0 and 300')
args.output.parent.mkdir(parents=True, exist_ok=True)
# Configure both reset-related lines before opening. The native ESP32-S3
# USB Serial/JTAG controller responds to DTR/RTS; pySerial defaults both active.
# A driver may still glitch the lines, so verify uptime across captures rather
# than claiming that opening a serial port can never reset the board.
connection = serial.Serial(port=None, baudrate=115200, timeout=0.25)
connection.dtr = False
connection.rts = False
connection.port = args.port
with connection:
    with args.output.open('w', encoding='utf-8') as evidence:
        started = time.monotonic()
        evidence.write('[HOST] Serial capture: DTR=inactive RTS=inactive; no reset command sent\n')
        evidence.flush()
        deadline = started + args.seconds
        sent = False
        while time.monotonic() < deadline:
            if not sent and time.monotonic() - started >= 10:
                if args.set_utc:
                    target = int(time.time()) + 1
                    while time.time() < target:
                        time.sleep(0.002)
                    connection.write(f'UTC {target}\n'.encode('ascii'))
                    evidence.write(f'[HOST] UTC command epoch_s={target} send_lateness_ms={(time.time()-target)*1000:.3f}\n')
                if args.query_time:
                    connection.write(b'TIME?\n')
                sent = True
            data = connection.read(connection.in_waiting or 1)
            if data:
                message = data.decode('utf-8', errors='replace').replace('\r', '')
                evidence.write(message)
                evidence.flush()
                if not args.quiet:
                    print(message, end='', flush=True)
