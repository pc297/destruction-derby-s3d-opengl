#!/bin/sh
set -eu
lld-link /lib /machine:x86 /def:imports.def /out:kernel32.lib
clang -target i686-pc-windows-msvc -O1 -ffreestanding -fno-builtin -fno-stack-protector -c setup.c -o setup.obj
lld-link /machine:x86 /entry:entry /subsystem:windows /nodefaultlib /out:S3DSetup.exe setup.obj kernel32.lib
python3 - <<'PY'
from pathlib import Path
import re
p=Path('S3DSetup.exe'); b=p.read_bytes()
for name in (b'LoadLibraryA',b'GetProcAddress',b'GetModuleHandleA',b'ExitProcess'):
    m=re.search(name+rb'@[0-9]+\0',b)
    if not m: raise SystemExit('Missing decorated import: '+str(name))
    b=b[:m.start()]+name+b'\0'*(len(m.group())-len(name))+b[m.end():]
p.write_bytes(b)
PY
