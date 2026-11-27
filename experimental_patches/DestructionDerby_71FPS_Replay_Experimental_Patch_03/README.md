# Destruction Derby S3D — Test 03: high-FPS replays

Companion to Test 02 (71.43 FPS target, approximately 60 FPS observed in races).
M2.53 bridge is unchanged. This archive contains patch code only, no game executable or assets.

## Apply

Use Python 3: `python patch.py DD-NODIAMONDCARD.EXE` against the exact original unpatched revision, not the 47 or 71 FPS executable. SHA-256 is validated by race_patch.py. The new file is DD-71FPS-REPLAY-TEST.EXE. Existing output is never overwritten. Select the new executable in DxWnd, using the existing working settings (L8 cache, F9 FPS display). Revert by selecting the known-good Test 02 executable. Keep the patched executable private; distribute scripts/source only.

## Changes

- Retain the Test 02 race patch byte-for-byte.
- Redirect replay render call at VA 00421220 to the new trampoline at VA 00467A00. The replay update routine 00420DC0 and its call at 0042120A remain unchanged, as do the 14 ms multimedia timer and 42 ms simulation scheduler.
- Always perform the original replay renderer (00420EBA) with its original camera-mode argument. Attempt extra renders at 14 and 28 ms after its start, subject to the same phase/slot rules as Test 02, and abort when a real update is pending, playback ends, exit input is pending, or the message pump requests exit. Offline mode only.
- Extra renders temporarily supply phase 2 or 3 to the original fixed-point linear position extrapolation, then restore the original phase. They do not consume additional recorded update records. In camera mode 1, the renderer adds a phase-scaled offset to the camera coordinates in place. Save the original pre-render camera coordinates, restore them before each extra render, and restore the original post-render coordinates afterward, avoiding repeated accumulation of those offsets. Other render-time state changes may still occur; camera transforms and behavior require testing.
- Test 03 extends the existing BEGTEXT code section by one 512-byte file-aligned block, within its existing virtual address gap. This avoids overwriting an ambiguous zero-filled region elsewhere. All original section virtual addresses, imports, relocations and data remain unchanged; subsequent raw file offsets are adjusted. No added imports. Static validation confirms only the replay call's displacement differs in the existing code relative to Test 02, and the data sections are byte-identical. This PE layout change has not been tested under Windows/DxWnd.

## Test

1. Start a normal race, check that Test 02 behavior is unchanged.
2. Check automatic replay and a saved replay if available. Compare FPS, playback duration, camera changes, fast-forward/exit, car motion and collision visuals with Test 02. If some replay variants stay at 24 FPS, the conservative eligibility guards may be responsible, or the variant may use another path.
3. If startup fails, playback jumps or diverges, revert to Test 02. Do not treat this experimental build as fully validated.

## Rebuild (optional)

```sh
as --32 replay.S -o replay.o
ld -m elf_i386 -Ttext 0x467a00 --oformat binary -e replay_shim replay.o -o replay.bin
```

The payload is embedded in patch.py. Test 02's source is included as fps71.S and race_patch.py. Reassemble it at 0x4678c4 as in Test 02. Update embedded bytes if rebuilding with changes.
