# Destruction Derby S3D — experimental 71.43 FPS patch (test 02)

Independent follow-up to the successful 47.62 FPS test 01. Use the same M2.53 S3D OpenGL bridge (L8 cache mode recommended), unchanged. This archive contains only original patch code and a standalone patch script, not the game executable or assets.

## Apply

Run `python patch.py DD-NODIAMONDCARD.EXE` with Python 3 and the exact original revision. The script checks the original SHA-256, original call bytes, and available zero-filled code padding, and writes `DD-71FPS-TEST.EXE`. It refuses to overwrite an existing file. Do NOT apply this to the 47 FPS patched executable. Alternatively use the separately supplied executable for private testing. Select the new executable in DxWnd, retaining the existing working settings. Revert by selecting the original or the successful 47 FPS test executable. Do not distribute the patched game executable.

## Implementation

- Original 14 ms timer, three-tick queue scheduler, and simulation call at VA `0041A5DA` are unchanged.
- Redirect the original render call at `0041A5DF` to a 304-byte trampoline at `004678C4` in the unused executable-section tail. No new imports or relocation changes.
- Call the original renderer unconditionally. When the same eligibility guards as test 01 permit, attempt extra renders at 14 and 28 ms after the original render starts. Skip a slot if its 6 ms start window has expired. Stop extra rendering if a real simulation record is pending or the normal race eligibility checks fail. Never perform catch-up rendering outside the slot windows.
- The extra renders bypass the original one-shot input handling and temporarily use extrapolation phases 2 and 3, restoring the original phase after each. Phase 3 is experimental (beyond the normal timer-derived phase of 1 or 2); watch for judder, overshoot, and camera discontinuities.
- The target is 3 renders per 42 ms simulation interval, or 71.43 FPS. The wall-clock slot timing is relative to the original render start, not directly synchronized to the multimedia timer. This is not a guarantee of evenly spaced motion samples or sustained 71 FPS. An extra render can overrun a simulation deadline, and other render-time state changes may occur.
- Same eligibility guards as test 01 exclude non-normal-race states; no additional simulation/input queue consumption. No changes to the game timer or physics code. Runtime preservation of all game behavior remains to be verified.

## Testing

Start a normal offline race, L8 cache mode, F9 FPS display. Compare with test 01 and unmodified executable. Keep the existing working DxWnd settings and resolution for a controlled comparison. Check motion, camera, collisions, HUD, race clock versus stopwatch, opponent behavior, sounds and race finish. If there is judder or any gameplay regression, revert to test 01. If 71 FPS is not sustained, also compare native 512x384 to determine whether there is remaining rendering overhead. Replays are not yet validated.

## Rebuild payload (optional)

```sh
as --32 fps71.S -o fps71.o
ld -m elf_i386 -Ttext 0x4678c4 --oformat binary -e shim fps71.o -o fps71.bin
```

The assembled payload is embedded in patch.py. If changing assembly, update the embedded hex and validate cave size and call target again. Static validation performed on the exact uploaded PE32 file; Windows runtime behavior has not been tested for this version.
