#!/usr/bin/env python3
"""Un-decorate Win32 KERNEL32 import names in the linked PE (PE32 x86)."""
from pathlib import Path
import re, sys
p = Path(sys.argv[1] if len(sys.argv)>1 else 's3dtkw.dll')
data = p.read_bytes()
expected = ['LoadLibraryA', 'GetProcAddress', 'FreeLibrary', 'GetModuleHandleA', 'OutputDebugStringA', 'CreateFileA', 'WriteFile', 'CloseHandle', 'ReadProcessMemory']
for func in expected:
    patt = (func + '@').encode()
    m = re.search(re.escape(patt) + rb'([0-9]+)\0', data)
    if not m:
        raise SystemExit(f'Cannot find decorated import {func}')
    old = m.group(0)
    new = func.encode()+b'\0'+b'\0'*(len(old)-len(func)-1)
    data = data[:m.start()] + new + data[m.end():]
p.write_bytes(data)
print(f'Patched {len(expected)} KERNEL32 import names in {p}')
