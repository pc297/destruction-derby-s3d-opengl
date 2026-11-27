# Destruction Derby S3D — experimental 47.62 FPS patch (test 01)

This is an experimental, separate executable patch for the exact `DD-NODIAMONDCARD.EXE` revision identified by SHA-256 in `patch.py`. It does not contain the original game executable or assets. Use with the M2.53 S3D OpenGL bridge (L8 or C8 cache mode). No changes to the bridge are required. The patch can be removed simply by using the unmodified executable again.

## Apply

Place `patch.py` alongside the original executable and run `python patch.py DD-NODIAMONDCARD.EXE` (Python 3). The script creates `DD-47FPS-TEST.EXE`, refuses mismatched source revisions, and refuses to overwrite an existing output. Alternatively use the separately supplied patched executable for private testing. Set the DxWnd target path to the new EXE, retaining the existing working configuration. Do not distribute the patched game executable.

## What changed

- Replace the call at VA `0041A5DF` with a call to a 270-byte trampoline at VA `004678C4` in the unused tail of BEGTEXT. The code uses relative branches and a computed image-load delta; no new imports or relocation changes.
- The original simulation/queue-processing call at `0041A5DA` and the original 14 ms periodic timer and three-tick scheduling path remain byte-for-byte unchanged.
- The trampoline always calls the original render routine, then optionally runs a second scene render at least 21 ms after the first render starts, skipping the opportunity if the next real update is already pending or if the 30 ms deadline has passed.
- Only normal offline racing with the initial interpolation phase of 1 is eligible. Countdown, special race states, input-wait flags and end conditions fall back to original rendering.
- The additional render uses the original later interpolation phase (2), temporarily, and skips the one-shot input handling at the start of the renderer. It does not consume any queue records. Other render-time state changes may still occur; this is not yet a proven separation of simulation and rendering.
- The timer phase has only three original integer values, so this test does not guarantee evenly spaced motion samples. 47.62 FPS is a target, not a guaranteed sustained rate. If the extra render overruns the next tick, normal simulation may be delayed.

## Test

Use an offline race, preferably no replay initially. Enable F9 and select L8 with F5. Confirm the FPS after the countdown; compare 30–60 seconds of the on-screen race timer against a real stopwatch with the original and modified executables, and compare driving, collisions, camera, HUD, sound, finish and replay behavior. If anything is wrong, revert immediately. A perfectly doubled counter without extra visual motion does not count as success.

## Rebuild payload (optional)

```sh
as --32 fps47.S -o fps47.o
ld -m elf_i386 -Ttext 0x4678c4 --oformat binary -e shim fps47.o -o fps47.bin
```

The assembled payload is embedded in `patch.py`. If changing the assembly, update the embedded hex and validate cave size and call target again. The package includes source only and the standalone patch script. Static validation performed on the exact uploaded PE32 file; Windows runtime behavior has not been tested.
