#!/bin/sh
set -eu
# Requires LLVM clang + lld-link + Python 3. Produces an x86 Windows DLL.
lld-link /lib /machine:x86 /def:kernel32_import.def /out:kernel32.lib
clang -target i686-pc-windows-msvc -O1 -ffreestanding -fno-builtin -fno-stack-protector -c s3dtkw_bridge.c -o s3dtkw_bridge.obj
lld-link /dll /machine:x86 /entry:DllMain@12 /nodefaultlib /def:s3dtkw.def /out:s3dtkw.dll s3dtkw_bridge.obj kernel32.lib
python3 fix_imports.py s3dtkw.dll
