# 0.2.68 — Texture acquisition performance

![Destruction Derby running with 0.2.68](https://github.com/pc297/destruction-derby-s3d-opengl/blob/a51ae911938d0e5ba54619c0b713288cafb50078/github_screenshot.png)

Successfully tested for texture recovery on Windows 11 / Vega 8. This build retains the surface recovery, GPU terrain with software validation/fallback, extended LOD and MSAA unchanged.

## Install and play

Replace only s3dtkw.dll. Keep the existing working DxWnd profile. Remove the optional s3d_trace.txt and s3d_capture.txt files and disable DxWnd trace/debug logging for normal play. F12 remains off by default. No diagnostic files are required. F9 optionally displays FPS.

## Changes

* F11 guarded padded bulk reads enabled by default. Read the bounded span of a locked texture once, then repack visible rows with the reported pitch; fall back to the original row reads if the span is not eligible or the read fails. No change to texel interpretation.
* F5 Smart cache default: after three unchanged comparisons, reuse tracked textures up to 256x256 for 32–63 frames (staggered by original surface address). All eight original AYAPI Lock sites plus five verified Blt destination sites are monitored; any successful game-side Lock is treated as a possible write. Binding changes and mapping evictions also invalidate the cached variants. Wrapper-owned texture reads do not invalidate the cache. Larger textures keep the original policy, and untracked textures or unverified hooks use the L8 interval. A periodic read is still necessary because not every possible write is observable. F5 cycles Smart -> Strict -> C4 -> C8 -> L4 -> L8 -> Smart. Strict is the immediate fallback if stale pixels are noticed.
* Surface allocation recovery unchanged from M2.67. Both ground paths remain active; this build addresses texture acquisition first, not the software terrain rasterizer.

Compiled with the same Win32 x86 toolchain; runtime performance and image correctness still need Windows testing. Restore the M2.67 DLL to revert.

---


# Destruction Derby S3D → OpenGL 0.2.66

Optional high-FPS race and replay patch sources: [experimental_patches](experimental_patches/). No original or modified game executable is supplied.

Based on 0.2.53, with a toggleable padded texture bulk-read path (F11, initially off). FPS overlay and bulk vertex path unchanged. The default filter remains linear edge. Windowed, borderless and experimental exclusive paths are unchanged. Borderless is the recommended fullscreen mode. This build retains 0.2.35 pitch correction, type 08 RGB and unlit off alpha defaults. The original DirectDraw/S3D coordinate system remains 512×384.

## Test

Back up the working DLL. Replace only s3dtkw.dll. Keep the existing DxWnd profile and s3d_resolution.txt. For fullscreen, the file contains `fullscreen` and DxWnd Main W/H match the desktop (e.g. 1680×1050); for windowed mode, DxWnd W/H are 512×384 and the file contains a numeric requested width (e.g. `1024`). The existing `exclusive` option is retained experimentally; it has no demonstrated advantage and may make a temporary Windows display-mode request. Prefer borderless.

F8 cycles nearest-neighbour (original baseline), bilinear with legacy GL_CLAMP, and bilinear with GL_CLAMP_TO_EDGE (linear edge, default). The edge-clamped mode eliminates the reported vertical seams in 0.2.45 testing; POT padding, UVs, texture decoding and geometry remain unchanged. GL_CLAMP_TO_EDGE requires OpenGL 1.2 or an equivalent extension. If the driver rejects this mode, switch back to nearest. It changes cached texture sampling lazily on use, without reuploading textures solely to change filtering. The separate SYSTEM blit texture remains nearest. F6 and F7 retain their alpha and RGB diagnostic functions. Linear filtering may show seams/bleeding at atlas edges or soften text and transparent sprites; cycle F8 back to nearest to restore the baseline. No MSAA or intentional changes to geometry or game timing in this build.

## New 0.2.47 controls and A/B test

F9 toggles an FPS overlay inside the top-right of the game viewport (off initially). It counts successful SwapBuffers calls per elapsed second, rounded to the nearest integer, not simulation ticks or compositor scanouts. It uses the existing 512x384 projection and restores GL current/enable attributes. The first reading appears after approximately one second. The overlay needs OpenGL 1.1 glPushAttrib/glPopAttrib; if unavailable it is not drawn.

F10 toggles experimental bulk vertex reads (off initially). A green B appears next to the FPS counter when enabled; the window title and trace also record the mode. Up to 32 vertices: read the pointer list with one guarded call; if all addresses follow the exact 20-byte lit or 32-byte textured stride, read their contents with one more guarded call. For noncontiguous vertices use the captured pointer list and individual guarded payload reads. Failed batch reads fall back to the existing guarded path; larger lists use the original path. No unguarded vertex dereferences, texture cache policy changes or GL batching. Because this snapshots vertex data earlier in the draw callback, runtime verification is necessary. Turn F10 off if any rendering regression occurs.

Compare the same saved replay at 512x384 and 1280x960, with F9 on, F10 off, linear edge, and the same DxWnd logging settings. Numeric configuration is the WIDTH: `512` for native resolution, `1280` for high resolution. DxWnd Main W/H remain 512x384 in both windowed tests. Then replay at 1280x960 with F10 on for a clean comparison. Do not mix modes within a 128-frame sample if possible. Separately test disabling only DxWnd verbose tracing. No capture marker during performance tests.

## Performance diagnostics

Raw texture and draw-state captures are disabled by default; create an empty `s3d_capture.txt` in the game working directory before starting to enable `s3d_textures43.bin` and `s3d_drawstates43.bin`. Remove that marker before benchmarks. The normal bridge trace remains enabled. Do not publish raw game texture captures.

Every 128 presented frames, `s3d_glide_trace.log` records PERF43 lines containing hexadecimal unsigned counters: frames/elapsed_ms/swap_ms, guarded_reads/bytes/triangles, same_frame_hits/unchanged_checks/uploads, and bulk_locks/row_locks/filter (0 nearest, 1 linear, 2 linear edge). PERF47 additionally reports per-interval bulk pointer arrays, vertices read in contiguous batches, and failed bulk-read fallbacks, followed by the bulk mode, FPS-overlay flag and frame index. Read counts are attempted guarded reads and bytes are requested, including vertices and textures. Bulk/row counts describe mapping copy paths, not all DirectDraw locks. Uploads count cache new entries and updates. Timings use GetTickCount (coarse resolution, aggregate estimates); swap time measures CPU time spent inside SwapBuffers, not GPU execution. The sample is useful for comparisons of the same replay at different resolutions; no GPU timing or claim of measured speedup. Avoid toggling filtering mid-sample for clean comparison. DxWnd verbose tracing can independently cause overhead; disable log output for a separate performance comparison, retaining all compatibility flags.

## Build

`sh build-linux.sh` requires LLVM clang, lld-link and Python 3. 0.2.47 DLL compiled as x86 PE32, nine S3D exports verified. Standalone configurator from 0.2.42 is unchanged. Windows runtime testing still required. No measured speedup yet; the optional bulk path and overlay require Windows runtime tests. No original game executables or assets included.

## 0.2.48 experiment

F11 toggles a guarded single-span read of a locked padded texture, followed by local row repacking. This preserves the exact visible row bytes and pitch correction. Reads are bounded to 1 MiB and checked for address overflow, and unsuccessful or oversized span reads use the original per-row reads. No changes to the texture hash or update policy. Window title shows the mode. PERF48 logs batches/saved_reads/failures per 128 frames, then pitch_mode/frame. A failed speculative batch adds one read before falling back. Start with F10 off, F9 on, linear edge, and toggle F11 once during a repeatable replay. Keep the same DxWnd flags; separately test with DxWnd logging off. 0.2.48 is compiled but not Windows-runtime tested.

## 0.2.49 — trace overhead experiment

F12 toggles the wrapper's text trace on/off in real time (on initially). Off bypasses trace3 formatting, trace file writes and OutputDebugStringA calls from trace(); it does not disable internal counters or the F9 FPS display. The existing trace file remains open, with no text writes while quiet. Re-enable F12 to resume output; the first timing interval after resuming may include both modes. Raw captures are separate: remove s3d_capture.txt before the test. No renderer, filtering, texture cache, startup or timing policy changes relative to 0.2.48. Keep DxWnd logging disabled and compare the same replay with F12 on and off, holding F6–F11 constant. The title indicates trace state in windowed mode. Windows runtime testing required.

## 0.2.50: CPU-side profiling (diagnostic)

Based on 0.2.49. F6–F12 and all defaults are unchanged. Keep DxWnd logging off, F12 S3 tracing on, and F9 FPS display on. Capture a representative race with F10/F11 off initially, then compare separately if desired. The S3 trace now prints GL_VENDOR, GL_RENDERER and GL_VERSION after context creation. Optional QueryPerformanceCounter timings are resolved only after a successful context is current. Profiling pauses and resets with F12; no glFinish or forced GPU synchronization is introduced. Every 128 presented frame boundaries, PROF50 reports elapsed wall ticks and cumulative ticks/call counts for SetState, TriangleSet (inclusive of texture update), texture update (inclusive of map and hash), map acquisition, hash, SYSTEM capture, SYSTEM draw, SwapBuffers and clear. The first interval starts after the first presentation, and an F12 toggle discards the partial interval. Values are hexadecimal DWORDs, low word then high word, and the third field is the call count (or frame count for wall time). Divide the combined unsigned 64-bit ticks by the frequency logged at startup to obtain seconds. Nested timings must not be added together. These are elapsed CPU-side call durations, not GPU execution timings. Time outside the measured callbacks includes game logic, DxWnd and other uninstrumented work; timing itself introduces some overhead. No texture, geometry or windowing algorithm has been changed. Runtime testing on Windows is still required.

## 0.2.51: texture-update subprofile

Identical rendering and controls to 0.2.50. PROF51 retains all nine original timers and adds texture disable, GPU lookup, texture selection (including its nested bind timer), direct read, nonzero scan, RGBA decode, upload (including GL error check), and raw capture. All report elapsed ticks and call counts every 128 frames. Do not double-count nested timers. Keep F12 on, F9 on, F10/F11 off, DxWnd logging off, and s3d_capture.txt absent. No rendering algorithm changes. Additional timers add some measurement overhead.


## 0.2.52: F5 bounded cache revalidation (experimental)

Strict checking is the default. F5 cycles strict → C4 (revalidate after four frames) → C8 (after eight frames) → strict. The FPS overlay shows C4 or C8; the window title shows the mode. Reuse applies only to cached textures no larger than 128x128 whose hash was unchanged in at least three full checks since the last upload. A skipped read does not advance the last validation timestamp. Failed acquisition resets the stability streak. Larger textures, SYSTEM blits and active raw captures are not throttled. Texture changes or address reuse can be detected late (up to 3 or 7 presented frames); this is a performance experiment, not a fully validated correctness-preserving optimisation. F5 returns to strict checking for textures not already validated this frame. No changes to guarded reads, decoding, pitch, GL filtering or presentation. PROF52 retains PROF51 timings and adds mode, unique texture/frame checks skipped, cross-frame reuses, direct read success/failure counts and requested bytes. Changing mode resets timing accumulators; disregard the first partial frame. Keep DxWnd logging off, F12 on, F9 on, F10/F11 off. Compare the same replay and inspect damage, tyre marks, shadows, sprites and menus. If stale textures appear, use strict mode. Compiled; runtime testing required.

## 0.2.53 — extended bounded texture cache experiment

F5 now cycles strict → C4 → C8 → L4 → L8 → strict. C4/C8 retain the 0.2.52 128x128 limit; L4/L8 extend it to textures with both dimensions <=256. All reuse still requires three unchanged full checks, and skipped reads never extend the validation deadline. Larger textures (including 512x384), separate live SYSTEM surfaces and active raw captures are not throttled. Potential stale content remains an experimental tradeoff: changes may be detected up to 3 or 7 frames late. L8 is the startup default and is the recommended mode for this release. Press F5 to cycle through strict → C4 → C8 → L4 → L8 → strict. The FPS overlay shows C4/C8/L4/L8. F6–F12 and the remaining renderer are unchanged. PROF53 additionally separates direct read time and counts into three size buckets (both dimensions <=128, <=256 excluding the first bucket, and all others). Compare the same replay at the same resolution, F9 on, F12 on, DxWnd logging off, F10/F11 unchanged (off initially). Compiled; runtime testing required.

## 0.2.58 — Cross-hardware compatibility update

This release addresses texture corruption experienced on certain graphics cards and system configurations.

New deterministic texture mapping mechanism, replacing unreliable heuristic surface matching for improved cross-hardware compatibility.
Automatic tracking of DirectDraw texture surfaces, independent of graphics driver memory allocation behaviour.
L8 texture caching enabled by default for improved performance.
All existing F5–F12 runtime controls retained.

_Compatibility_

Successfully tested on NVIDIA GeForce GTX 750 and AMD Radeon RX 580.
A slight performance penalty may be observed on previously working configurations. Further performance optimisations are planned.

_Installation_

Replace the existing s3dtkw.dll with the updated library. Existing DxWnd configurations can be retained.
Please report any remaining graphical or performance issues, including your GPU model and relevant logs.
Thanks to everyone who tested the previous release and provided feedback!

## 0.2.58 — Cross-hardware compatibility update

Major graphic enhancements, i.e. OpenGL rendering of the ground textures, increased barrier LOD to match the PS1 version, and 4x MSAA

## Final release note

This package is the recommended debug/public release based on 0.2.58. Texture cache starts in **L8** mode by default. All hotkeys remain available:

- **F5**: texture-cache modes (strict / C4 / C8 / L4 / L8)
- **F6**: alpha mode
- **F7**: RGB mode
- **F8**: texture filtering (linear edge recommended)
- **F9**: FPS overlay
- **F10**: bulk vertex reads
- **F11**: padded-texture bulk reads
- **F12**: wrapper trace on/off

Recommended setup:

- DxWnd borderless fullscreen or windowed profile as already documented
- `s3d_resolution.txt`: `fullscreen` for borderless/fullscreen, or a numeric width for windowed mode
- Filtering: **linear edge**
- Cache mode: **L8**

This archive contains only the wrapper, source and setup utility. The optional high-FPS game-engine experiments remain separate.

**Acknowledgements**

**Leikareipa** — for the pioneering S3d2SW software wrapper and earlier work on S3D compatibility.

**gho and the DxWnd contributors** — for their extensive Windows compatibility work.

**vetz** — for the original Diamond hardware-check removal patch.

**The Vogons and DxWnd communities** — for preserving and documenting early hardware-accelerated PC games.

**Reflections Interactive, Psygnosis and S3 Graphics** — for the original game and graphics technology.

This project builds upon earlier community research, introducing an OpenGL rendering backend, high-resolution rendering, texture caching and optional high-frame-rate engine patches
