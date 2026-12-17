#!/usr/bin/env python3
"""Send a 64x64 glider to the matrix sketch over USB serial."""
import argparse
import struct
import sys
import time
import zlib

try:
    import serial
except ImportError:
    sys.exit("pyserial is required: install the python-pyserial package")


def glider():
    payload = bytearray(512)
    for x, y in ((1, 0), (2, 1), (0, 2), (1, 2), (2, 2)):
        x += 10
        y += 10
        payload[y * 8 + x // 8] |= 1 << (7 - x % 8)
    return bytes(payload)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", help="Arduino serial port, e.g. /dev/ttyACM0")
    args = parser.parse_args()
    try:
        with serial.Serial(args.port, 115200, timeout=0.2, write_timeout=3) as device:
            # Opening a serial port can reset a board; startup panel tests take 10 seconds.
            deadline = time.monotonic() + 20
            while time.monotonic() < deadline:
                device.write(b"PING")
                until = time.monotonic() + 0.5
                while time.monotonic() < until:
                    if device.readline().strip() == b"READY":
                        break
                else:
                    continue
                break
            else:
                raise RuntimeError("Arduino did not become ready; check the port and sketch")
            payload = glider()
            packet = b"LIFE" + payload + struct.pack("<I", zlib.crc32(payload))
            # The board's USB serial receive buffer is small; give its sketch
            # time to drain it between chunks, including during display updates.
            for offset in range(0, len(packet), 16):
                device.write(packet[offset:offset + 16])
                device.flush()
                time.sleep(0.03)
            deadline = time.monotonic() + 5
            while time.monotonic() < deadline:
                response = device.readline().strip()
                if response == b"OK":
                    print("Glider accepted and displayed by the Arduino.")
                    return
                if response.startswith(b"ERROR"):
                    raise RuntimeError(response.decode("ascii", errors="replace"))
            raise RuntimeError("No acknowledgement from Arduino")
    except (serial.SerialException, OSError, RuntimeError) as error:
        sys.exit(f"Transfer failed: {error}")


if __name__ == "__main__":
    main()
