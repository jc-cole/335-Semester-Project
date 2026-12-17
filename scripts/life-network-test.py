#!/usr/bin/env python3
"""Receive and validate a test Life grid from the 3DS over TCP."""
import argparse
import socket
import struct
import zlib


def glider():
    payload = bytearray(512)
    for x, y in ((11, 10), (12, 11), (10, 12), (11, 12), (12, 12)):
        payload[y * 8 + x // 8] |= 1 << (7 - x % 8)
    return payload


def read_exact(conn, length):
    result = bytearray()
    while len(result) < length:
        part = conn.recv(length - len(result))
        if not part:
            raise ValueError("connection closed before the complete grid arrived")
        result.extend(part)
    return bytes(result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--host", default="10.93.173.1", help="local address to listen on")
    parser.add_argument("--port", type=int, default=49530)
    args = parser.parse_args()
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server:
        server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        server.bind((args.host, args.port))
        server.listen(1)
        print(f"Listening on {args.host}:{args.port}; press A on the 3DS. Ctrl+C to stop.", flush=True)
        while True:
            conn, address = server.accept()
            with conn:
                conn.settimeout(5)
                try:
                    packet = read_exact(conn, 520)
                    payload = packet[4:516]
                    valid = (packet[:4] == b"LIFE" and
                             zlib.crc32(payload) == struct.unpack("<I", packet[516:])[0] and
                             payload == glider())
                    conn.sendall(b"OK\n" if valid else b"NO\n")
                    print(f"{address[0]}: " + ("valid 512-byte glider received" if valid else "invalid test grid"), flush=True)
                except (OSError, ValueError) as exc:
                    print(f"{address[0]}: transfer failed: {exc}", flush=True)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nStopped.")
