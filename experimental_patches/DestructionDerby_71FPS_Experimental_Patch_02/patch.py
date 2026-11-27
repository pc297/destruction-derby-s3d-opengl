#!/usr/bin/env python3
"""Experimental 71.43 FPS patch for the exact DD-NODIAMONDCARD.EXE revision.
No external modules. Original file is never overwritten.
"""
import argparse
import hashlib
from pathlib import Path
import struct

SOURCE_SHA256 = "52095c5eb09fdef8d104f8826944e9af3e24ebbcadfcd38dec799ce49a10cc49"
CALL_VA = 0x41A5DF
CAVE_VA = 0x4678C4
TEXT_VA = 0x410000
TEXT_OFFSET = 0x400
ORIGINAL_CALL = bytes.fromhex("e8c2fbffff")
PAYLOAD = bytes.fromhex("9c60e8000000005b81ebcb784600e8a300000089c7e87affffff89c6e8c128fbff85ff0f848a000000bf0e000000e88300000085c0747c668b8351c14700663b834fc14700756ce848ffffff29f083f822736039f8730ee81838fbff6a01e801ffffffebc98d4f0639c8733b83bb5f9f4700017532668b8351c14700663b834fc14700752effb3639f4700b80200000083ff0e7401408983639f4700e8810000008f83639f470083c70e83ff2a0f827bffffff619dc331c083bb679f47000075606683bb4c9f4700ff75566683bb5ca1470001754c83bb6b9f470000754383bb739f470000753a83bb519f47000075316683bb7e1f5300007f276683bb761f530000751d6683bb781f530000751383bb481f530000740a83bb639f470001750140c35589e553565783ec04e9e327fbff")

def patch(data):
    if hashlib.sha256(data).hexdigest() != SOURCE_SHA256:
        raise ValueError("Unsupported executable revision: SHA-256 mismatch; no output written.")
    data = bytearray(data)
    call_off = TEXT_OFFSET + CALL_VA - TEXT_VA
    cave_off = TEXT_OFFSET + CAVE_VA - TEXT_VA
    if data[call_off:call_off+5] != ORIGINAL_CALL:
        raise ValueError("Original call not found.")
    if len(PAYLOAD) > 0x467A00-CAVE_VA or any(data[cave_off:cave_off+len(PAYLOAD)]):
        raise ValueError("Code cave is not empty or payload exceeds bounds.")
    data[call_off:call_off+5] = b"\xe8" + struct.pack("<i", CAVE_VA - (CALL_VA+5))
    data[cave_off:cave_off+len(PAYLOAD)] = PAYLOAD
    return bytes(data)

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("source", nargs="?", type=Path, default=Path("DD-NODIAMONDCARD.EXE"))
    ap.add_argument("--output", type=Path, default=Path("DD-71FPS-TEST.EXE"))
    args = ap.parse_args()
    try:
        result = patch(args.source.read_bytes())
        if args.source.resolve() == args.output.resolve():
            raise ValueError("Output must differ from the original.")
        with args.output.open("xb") as f:
            f.write(result)
    except (OSError, ValueError) as e:
        ap.exit(1, f"Error: {e}\n")
    print(f"Created {args.output} (original preserved). SHA-256: {hashlib.sha256(result).hexdigest()}")

if __name__ == "__main__":
    main()
