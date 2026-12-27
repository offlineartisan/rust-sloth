# Flow Ledger: `ecumene/rust-sloth`

## Unmodified Upstream Baseline
- Commit: `051c559` (`master`)
- Compiler: `rustc 1.101.0 (4fe83d837 2026-12-22)`, `cargo 1.101.0`
- CPU: AMD Ryzen 9 7900X3D 12-Core Processor (x86-64 Linux)
- `cargo test --release -j2`: 3 passed, 0 failed (`test_aabb`, `test_normal`, `test_transform`), finished in 0.00s.
- Pre-existing warnings: 8 (unused `tobj::LoadOptions` in `src/inputs.rs:7`, deprecated `std::f32::MAX`/`MIN` in `src/context.rs:44` and `src/geometry.rs:154-155`).

## Golden Oracles (captured under `~/scratch/rust-sloth-oracle/`)
- `Pikachu.obj` `400x200` `-b`: sha256 `65eea7db1ec7694f4418a28e3f43ac2f4f8b9737a71bb27c7d334f433ba6b927`
- `discobole.obj` `400x200` `-b`: sha256 `4b9dbb138c8f80c2194f4cf55a419e4bd9af4366f0a9aee5f8b1dd1520fe6b87`
- `skull.obj` `400x200` `-b`: sha256 `b4f3a9af11a62b07b5082d1654a26e339ee95cee520b01ed5088ed01543fe13d`
- `suzy.obj` `400x200` `-b`: sha256 `63395a8aa8ba8d7dfa2c2d21b61a6352275dae44c2f186a2fcfae62f9fae5c7c`
- `hand.obj` `400x200` `-b`: sha256 `6e83b90031e3f7c5308bf8b0c1f09050a27152b74dcee0cca8e3b56007d277f2`
- `Vaporeon.obj` `400x200` `-b`: sha256 `98457b9c8991dca7845ec065102f9026b54a3ef0d2d68c47d5f54bbbaab94f51`
- `cube.stl` `400x200` `-b`: sha256 `35dcedfa65b38f19c298fd4b69d72cff1395c5e7135274e46ea838de32f37b7a`
- `part.stl` `400x200` `-b`: sha256 `eaeefee8ae835783c17875ea4751a579f1b5410e9e27739961d21e26919b423c`
- `discobole.obj` `1000x500` `-b`: sha256 `f2a394320d0898f0966158b26ada35305d79c45098b1ebcc3fc3198faa99b226`
- `hand.obj` `1000x500` `-b`: sha256 `a40cc46672ffd4b246f7900a1254a96347125da7bae4f75365410d1e78659787`
- `Pikachu.obj` `1000x500` `-b`: sha256 `ced8e2066c7411f1b1fd1227bcea41679be2d90f102c501fcdff3512d0307ca4`

## Initial Unmodified Per-Frame Probe (`1000x500`, `taskset -c 0`)
- `Pikachu.obj` (1433 tris): j=1 28.04ms, j=11 233.70ms (~20.57ms/frame)
- `discobole.obj` (44998 tris): j=1 94.35ms, j=11 470.88ms (~37.65ms/frame)
- `skull.obj` (3012 tris): j=1 36.92ms, j=11 179.69ms (~14.28ms/frame)
- `hand.obj` (72958 tris): j=1 76.33ms, j=11 638.71ms (~56.24ms/frame)

## Rattle Proof & FFI Results (`rattle-opt`)
- `bazel test --disk_cache="$HOME/.cache/rattle-bazel-disk-cache" --jobs=2 //base/... //opt/... @rattle_dsp_proofs//dsp_core:dsp_core_test`:
  - `//base:rust_sloth_base_test`: PASSED (0.0s)
  - `//opt:rust_sloth_opt_test`: PASSED (0.0s)
  - `@rattle_dsp_proofs//dsp_core:dsp_core_test`: PASSED (0.0s)
- `bazel build --disk_cache="$HOME/.cache/rattle-bazel-disk-cache" --jobs=2 //:rust_sloth_bridge //:librust_sloth_rattle.so`: PASSED
- `dup_scan.py --min 2 --extra "$PWD/rattle_opt"`: 0 duplicates of `dsp_core`.
- Axioms / `proved = False` / `unproved`: 0. `unsafe` bodies: 0 (only `#[unsafe(no_mangle)]` FFI attributes in `src/lib.rt`).
- Codegen (`objdump -d bazel-bin/librust_sloth_rattle.so`): 616 `ymm`/`xmm` instructions, 2 `ud2` (only cold `_overflow` and `_panic` runtime stubs).
- Rattle planted-bug check: flipped `w_row + dx * dw_dx` to `w_row - dx * dw_dx` in `opt/src/lib.rt` -> `bazel test //opt:rust_sloth_opt_test` FAILED TO BUILD (caught by theorem checker); restored -> PASSED.
- Direct C FFI parity harness (`harness/ffi_parity.c` compiled with `cc -O3 -std=c11 -fno-fast-math -ffp-contract=off`):
  - `FFI parity PASS: 2145 elements across lengths 0..65 (edge_failures=0, z_failures=0, nsq=169)`

## Native Backport Verification (`perf/hoist-rasterizer-invariants`, commit `f44b333`)
- `cargo fmt --check`: PASSED (0 diffs).
- `cargo test --release -j2`: 7 passed, 0 failed (`test_aabb`, `test_normal`, `test_transform`, `test_draw_mesh_matches_draw_triangle_with_transform`, `test_draw_triangle_degenerate_zero_area`, `test_draw_triangle_matches_naive_reference`, `test_flat_front_facing_has_no_holes`).
- `cargo clippy --all-targets -j2`: 0 warnings in `src/rasterizer.rs` (22 pre-existing warnings in other files).
- Native planted-bug checks (`cargo test --release -j2`):
  - Inverted `dw0_dx` sign -> `test_draw_triangle_matches_naive_reference` FAILED
  - Flipped `dz21` sign -> `test_draw_triangle_matches_naive_reference` FAILED
  - Removed `'\n'` write -> `test_draw_triangle_degenerate_zero_area` FAILED
  - Removed zero-area guard -> passed (because `inf * 0.0 = NaN` and `NaN < f32::MAX` is false; guard prevents division-by-zero `inf`/`NaN`).
  - Restored clean code -> 7/7 passed.

## Byte-for-Byte Output Parity vs Unmodified Upstream (`051c559`)
- `400x200 -b`: `Pikachu.obj`, `discobole.obj`, `skull.obj`, `Vaporeon.obj`, `cube.stl`, `part.stl`: 0-byte diff.
  - `suzy.obj`: 26 bytes (13 doubled pixels) changed `' ' -> '@'` (upstream `1.0 * (1/area2) * (w0+w1+w2)` rounded above `1.0`, leaving holes in flat front-facing triangles).
  - `hand.obj`: 2 bytes (1 doubled pixel) changed `' ' -> '@'`.
- `1000x500 -b` single frame: `Pikachu.obj`, `discobole.obj`, `hand.obj`: 0-byte diff.
- `1000x500 -b` 10-frame webify (`-j 10`): `Pikachu.obj`, `discobole.obj`: 0-byte diff.
  - `skull.obj`: 2 bytes (1 doubled pixel out of 5M chars) changed `'=' -> '-'` (threshold `0.40`).
  - `hand.obj`: 6 bytes (3 doubled pixels out of 5M chars) changed `' ' -> '@'`.

## Pinned CPU-0 Interleaved Benchmark (20 rounds after warmup, `rustc 1.101.0`, `cargo build --release`, AMD Ryzen 9 7900X3D)
| Model | Resolution | Frames | Upstream median (ms) | Patched median (ms) | Speedup |
|---|---|---:|---:|---:|---:|
| `Pikachu.obj` | 1000x500 | 10 | 110.77 | 52.80 | 2.10x |
| `skull.obj` | 1000x500 | 10 | 155.82 | 75.65 | 2.06x |
| `suzy.obj` | 400x200 | 20 | 72.54 | 35.44 | 2.05x |
| `hand.obj` | 1000x500 | 10 | 524.84 | 264.12 | 1.99x |
| `discobole.obj` | 1000x500 | 10 | 386.91 | 208.26 | 1.86x |
