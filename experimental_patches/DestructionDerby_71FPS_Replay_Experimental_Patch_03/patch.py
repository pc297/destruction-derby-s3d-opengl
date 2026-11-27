#!/usr/bin/env python3
"""Test 03: add high-FPS replay rendering to the unchanged Test 02 race patch."""
import argparse
import hashlib
import struct
from pathlib import Path
import race_patch

REPLAY_CALL = 0x421220
REPLAY_CODE = 0x467A00
REPLAY_PAYLOAD = bytes.fromhex("9c6083ec1c8b6c2444e8000000005b81eb0e7a46008b830e9e53008904248b83129e5300894424048b83169e530089442408e821feffff89c655e87b94fbff83c4048b830e9e53008944240c8b83129e5300894424108b83169e530089442414e8e600000085c00f84d8000000bf0e000000e8d400000085c00f84c6000000e8d4fdffff29f083f8220f83b600000039f87316e8a036fbff85c00f85a50000006a01e881fdffffebc98d4f0639c80f838500000083bb5f9f470001757ce88900000085c0747f8b83639f470089442418b80200000083ff0e7401408983639f470083fd01751d8b042489830e9e53008b4424048983129e53008b4424088983169e530055e8b193fbff83c4048b4424188983639f470083fd01751e8b44240c89830e9e53008b4424108983129e53008b4424148983169e530083c70e83ff2a0f822dffffff83c41c619dc331c083fd03774a6683bb4c9f4700ff75406683bb5ca147000175366683bbf8a2470000752c83bb639f4700017523668b8b51c14700663b8b4fc147007513668b8b501f53006683f9ff7405f6c1c0750140c3")


def patch(original):
    # Exact original SHA-256 and race call/cave checks performed here.
    data = bytearray(race_patch.patch(original))
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    opt = pe + 24
    n = struct.unpack_from("<H", data, pe+6)[0]
    section_table = opt + struct.unpack_from("<H", data, pe+20)[0]
    assert n == 6 and data[section_table:section_table+8] == b"BEGTEXT\0"
    vs, rva, raw_size, raw_ptr = struct.unpack_from("<IIII", data, section_table+8)
    assert (vs,rva,raw_size,raw_ptr) == (0,0x10000,0x57a00,0x400)
    assert struct.unpack_from("<II",data,opt+32)==(0x10000,0x200)
    assert struct.unpack_from("<I",data,opt+60)[0] == 0x400
    # No new section, no changes to any original virtual addresses or imports.
    # Extend BEGTEXT by one file-aligned block in the existing virtual gap.
    extra = 0x200
    insertion = raw_ptr+raw_size
    assert len(REPLAY_PAYLOAD) <= extra
    assert REPLAY_CODE == 0x400000+rva+raw_size
    assert rva+raw_size+extra <= struct.unpack_from("<I",data,section_table+40+12)[0]
    call_off = raw_ptr+REPLAY_CALL-(0x400000+rva)
    assert data[call_off:call_off+5] == bytes.fromhex("e895fcffff")
    data[call_off:call_off+5] = b"\xe8"+struct.pack("<i",REPLAY_CODE-REPLAY_CALL-5)
    # No certificate/debug directory or COFF symbols in this exact revision.
    assert struct.unpack_from("<II",data,opt+96+4*8)==(0,0)
    assert struct.unpack_from("<II",data,opt+96+6*8)==(0,0)
    assert struct.unpack_from("<I",data,pe+12)[0]==0
    struct.pack_into("<I",data,section_table+16,raw_size+extra)
    struct.pack_into("<I",data,section_table+8,raw_size+extra)
    struct.pack_into("<I",data,opt+4,struct.unpack_from("<I",data,opt+4)[0]+extra)
    for i in range(1,n):
        sh=section_table+40*i
        ptr=struct.unpack_from("<I",data,sh+20)[0]
        if ptr:
            assert ptr >= insertion
            struct.pack_into("<I",data,sh+20,ptr+extra)
    struct.pack_into("<I",data,opt+64,0)  # clear optional PE checksum
    data[insertion:insertion] = REPLAY_PAYLOAD.ljust(extra,b"\0")
    return bytes(data)


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("source",nargs="?",type=Path,default=Path("DD-NODIAMONDCARD.EXE"))
    ap.add_argument("--output",type=Path,default=Path("DD-71FPS-REPLAY-TEST.EXE"))
    args=ap.parse_args()
    try:
        result=patch(args.source.read_bytes())
        if args.source.resolve()==args.output.resolve():
            raise ValueError("Output must differ from original.")
        with args.output.open("xb") as f:
            f.write(result)
    except (OSError,ValueError,AssertionError) as e:
        ap.exit(1,f"Patch refused: {e}\n")
    print(f"Created {args.output}. SHA-256: {hashlib.sha256(result).hexdigest()}")

if __name__=="__main__":
    main()
