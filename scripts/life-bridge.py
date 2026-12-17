#!/usr/bin/env python3
"""Relay Life grids and playback commands from the 3DS to USB serial."""
import argparse
import socket
import struct
import sys
import time
import zlib

try:
    import serial
except ImportError:
    sys.exit("Install pyserial (Arch: python-pyserial).")


def read_exact(conn, size):
    data = bytearray()
    while len(data) < size:
        part = conn.recv(size - len(data))
        if not part:
            raise ValueError("incomplete request")
        data.extend(part)
    return bytes(data)


def await_line(device, expected, seconds):
    deadline = time.monotonic() + seconds
    while time.monotonic() < deadline:
        line = device.readline().strip()
        if line == expected:
            return
        if line.startswith(b"ERROR"):
            raise RuntimeError(line.decode("ascii", "replace"))
    raise RuntimeError("Arduino did not acknowledge; check its USB connection")


def relay(device, packet):
    device.reset_input_buffer()
    for offset in range(0, len(packet), 16):
        device.write(packet[offset:offset + 16])
        device.flush()
        time.sleep(0.03)
    await_line(device, b"OK", 3)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", help="Arduino USB port, e.g. /dev/ttyACM0")
    parser.add_argument("--host", default="10.93.173.1")
    parser.add_argument("--tcp-port", type=int, default=49530)
    args = parser.parse_args()
    with serial.Serial(args.port, 115200, timeout=0.2, write_timeout=3) as device:
        print("Waiting for Arduino...", flush=True)
        deadline = time.monotonic() + 20
        while True:
            device.write(b"PING")
            try:
                await_line(device, b"READY", 0.5)
                break
            except RuntimeError:
                if time.monotonic() >= deadline:
                    raise RuntimeError("Arduino did not become ready; check its sketch and port")
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server:
            server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            server.bind((args.host, args.tcp_port))
            server.listen(1)
            print(f"Ready on {args.host}:{args.tcp_port}. Ctrl+C to stop.", flush=True)
            while True:
                conn, address = server.accept()
                with conn:
                    conn.settimeout(5)
                    try:
                        command = read_exact(conn, 4)
                        if command in (b"LIFE", b"EDIT"):
                            body = read_exact(conn, 516)
                            if zlib.crc32(body[:512]) != struct.unpack("<I", body[512:])[0]:
                                raise ValueError("bad grid checksum")
                            packet = command + body
                        elif command == b"DIFF":
                            count = read_exact(conn, 1)
                            if not 1 <= count[0] <= 64:
                                raise ValueError("invalid cell count")
                            cells = read_exact(conn, count[0] * 3)
                            crc = read_exact(conn, 4)
                            if zlib.crc32(count + cells) != struct.unpack("<I", crc)[0]:
                                raise ValueError("bad cell checksum")
                            if any(cells[i] >= 64 or cells[i + 1] >= 64 or cells[i + 2] > 1 for i in range(0, len(cells), 3)):
                                raise ValueError("invalid cell")
                            packet = command + count + cells + crc
                        elif command in (b"PAUS", b"FAST", b"TOUC"):
                            packet = command
                        else:
                            raise ValueError("unknown command")
                        relay(device, packet)
                        conn.sendall(b"OK\n")
                        if command not in (b"DIFF", b"TOUC"):
                            print(f"{address[0]}: {command.decode()} accepted by Arduino", flush=True)
                    except (OSError, ValueError, RuntimeError, serial.SerialException) as exc:
                        print(f"{address[0]}: {exc}", flush=True)
                        try:
                            conn.sendall(b"NO\n")
                        except OSError:
                            pass


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nStopped.")
    except (OSError, RuntimeError, serial.SerialException) as exc:
        sys.exit(f"Bridge error: {exc}")
