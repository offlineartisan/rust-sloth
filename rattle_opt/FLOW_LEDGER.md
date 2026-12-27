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
