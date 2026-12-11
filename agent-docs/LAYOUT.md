# Source layout

Moved out of AGENTS.md. Where each file lives and what it does.

- `src/`: the mod, MSVC x64 and x86 (32-bit games), CMake. `CMakeLists.txt` (the version, the `winmm` DLL target),
  `engine_registry.cpp` (the list of engine modules linked in), `engine_registry_x86.cpp` (the x86 build's: only modules
  ported to 32-bit games, each layout from the pointer size, never x64 offsets; the rest get `engines/generic/`, the gyro
  as right-stick input). Unreal (UE4) and Unity are in it with their camera probes; keep their code building for both.
- `src/core/`: engine-neutral (CMake object library `gyro_core`).
  - `dllmain.cpp`: entry point, engine selection and the per-frame `PeekMessageW` hook. `proxy.cpp`/`proxy.def`:
    forwarding to the System32 DLL with the proxy's own name (`winmm.dll` or `version.dll`).
  - `engine.hpp`/`engine.cpp`: the `Engine` interface every engine module implements, and `select_engine`.
  - `host.cpp`: the per-frame logic: GyroLib, the gyro gate (focus, pause, cursor, view), XInput/native pad,
    zoom-compensation FOV reports, status line; calls the engine to read the scene and turn the view.
  - `fov.hpp`: the engine modules' shared vertical-FOV validation and horizontal-to-vertical conversion.
  - `settings.cpp`: `Gyro4All.ini` (created with the defaults) and the profile's `[Gyro4All]` overrides.
  - `hooks.cpp`: import-table hooks (regular and delay-load) on the game modules (exe plus the game's own
    DLLs of modular builds, prefix from the engine); inline MinHook hooks for protected exes.
  - `mem.cpp`: guarded memory reads/writes and the game modules' writable sections. `util.hpp`.
  - `pitch_stop.hpp`: learns where the game stops the view's pitch (UE2's and UE3's `limit_turn`); header-only.
  - `camera_match.hpp`: which of several rotations of one camera the gyro turns (Unreal's `Match=Camera` views);
    header-only, unit-tested.
  - `xinput.cpp`: the SDL controller shown to the game as XInput. `nativepad.cpp`: the game's own
    PlayStation pad access (Sony's pad library), for `XInput=2` and native flick stick.
  - `overlay.cpp`: GyroLib's DX12 settings panel. `notify.cpp`: on-screen notices (GDI); their texts in the panel's
    languages are in `notice_text.hpp` (one row per notice, `notice::text<Id>(args)`), never a literal in `notify::show`. `deps.cpp`:
    Visual C++ runtime check before loading GyroLib. `log.cpp`, `perf.cpp`.
- `src/engines/mgs4/`: Metal Gear Solid 4 (Master Collection), Konami's own engine (object library `gyro_mgs4`): three
  cameras' functions hooked through their RTTI vtables (`KSphericalCamera` slot 1, the free camera; `PL_PLG_CAM_TPS` slot
  11, L2 aim; `PL_SUBCAM_NORMAL` slot 4, first person), the gyro added to their angles; zoom from the camera manager's
  projection scale. SteamStub exe: hooked on the first gyro frame. Installed as `gyro4all.asi` (MGSPatriotFix's ASI loader).
- `src/engines/unrealEngine2/`: Unreal Engine 2 / 2.5, 32-bit (object library `gyro_unreal2`, x86 build only): BioShock
  Remastered. Reflection found at run time (`ue2tool.py`'s steps); the view is the controller's `Actor.Rotation`.
- `src/engines/unity/`: Unity Mono/IL2CPP through their exported runtime APIs (object library `gyro_unity`), resolved on
  the game thread, never in `DllMain`.
  - `unity_engine.cpp`: `UnityEngine`. The generic view is `Camera.main`'s world `Transform.rotation`; `[Unity]` profiles
    turn managed floats instead. Follow check, fixed-camera verdict, notices.
  - `unity_probe.cpp`: the camera probe (scan of the scripts' floats, correlation with the camera, live test, profile
    writing; F7 dump, `Probe=1`, `ProbeKey`, `AutoProbe`).
  - `unity_runtime.cpp`: the Mono and IL2CPP exports. `unity_path.cpp`: a profile's path to a value, type-checked.
  - `unity_profile.cpp`, `unity_aim.hpp`, `unity_candidates.hpp`, `unity_quat.hpp`: no game access, unit-tested.
- `src/engines/unrealEngine/`: the Unreal Engine module (object library `gyro_unreal`).
  - `ue_engine.cpp`: `UnrealEngine` (detection, scene, profile views, applying the turn, follow check).
  - `ue_probe.cpp`: the camera probe (automatic captures, F7/F8, probe key and AutoProbe during play, live test,
    profile writing and views learned during play).
  - `ue_profile.cpp`: the profile's views (read at start and on every file change) and the views the probe adds. No
    game memory access, unit-tested.
  - `ue.cpp`: Unreal memory layout and reflection, and the probe's snapshot/diff.
- Adding an engine: create `src/engines/<engine>/` with a class implementing `Engine` (`core/engine.hpp`) and an
  `Engine& <engine>::engine()` accessor, an object library in its `CMakeLists.txt`, then `add_subdirectory` and
  link it in `src/CMakeLists.txt` and add it to `src/engine_registry.cpp`.
- `profiles/`: per-game INI profiles, `<exe stem>.ini` (format in `docs/ADVANCED.md`, "Game profiles").
- `docs/`: user documentation, shipped in the release zip.
- `games/<Game>/`: per-game modding plan (look for MODDING_PLAN.md) notes and scripts (git-ignored).
- `third_party/`: the GyroLib SDK and MinHook (git-ignored; versions in MODLOG).
- `tools/`: build, package, deploy, benchmark and test tools (see Tooling). Engine-specific debug and camera-finding
  tools go in `tools/<engine>/` (same names as `src/engines/`), each with a `README.md` of step-by-step instructions:
  `tools/reEngine/` (`tdbdump.py`, `camera_finder.lua`), `tools/unrealEngine/` and `tools/unity/` (the built-in camera probes),
  `tools/unrealEngine3/` (`ue3tool.py`: UE3 reflection, scene, snapshot diff and camera write test on a running game),
  `tools/unrealEngine2/` (`ue2tool.py`: the same for 32-bit UE2 / UE2.5 games).
  `tools/genome/` (`shapes.py`: the Genome module's code shapes checked against a game build; `pe.py`: exports, named
  disassembly, references, a dump of a running game; `heapstates.py`: cued state search in the camera admin and the
  player's property sets; `phases.py` with `test-switches.patch`: synthetic-input tests).
  Engine-neutral: `tools/camtrace/` (`guided.py`: sound-cued read-only search for the view's copies and sources, the
  first step; `camtrace.py`: copies of the view at fixed addresses, write tests, one-hit
  hardware write breakpoints through cdb, code references and signatures).
- `src/manager/`: `Gyro4AllManager.exe` (x64 build only), the installer window shipped as its own zip. Never loaded by
  a game and no part of `winmm.dll`.
  - `manager_core.cpp`: no window, unit-tested (`tests/manager_tests.cpp`). Finds the games (Steam, Epic, GOG, exes the
    user added), picks each game's exe (shipped profile or `docs/GAMES.md` row, `*-Shipping.exe`, Unity player, named
    like the game, largest), refuses anti-cheat, installs / removes from its `payload\x64|x86` folder, base settings,
    the report zip and the prefilled issue URL.
  - `manager_main.cpp`: the window (our own build of the panel's ImGui tag on D3D11, the panel's font and style). No
    disabled controls: a click that can't do its job says what to do.
  - It reads `docs/GAMES.md`'s table from its payload (status and "What to know" per game, the exe named in backticks):
    keep that table's five columns, and name each game's exe in backticks in its notes.
- `tests/`: unit tests of the parts that need no game (`profile_tests.cpp`, target `gyro4all_tests`, never shipped).
- `bench/`: benchmark method and results.
- `build/release/`: installable release zips, `Gyro4All-v<version>.zip` (git-ignored, like all of `build/`).
- In a game's `Binaries\Win64`: `winmm.dll` (or `version.dll`) and `Gyro4All\` with `gyrolib.dll`,
  `profiles\`, `Gyro4All.ini` (mod settings) and `gyrolib.ini` (GyroLib settings), both created on first run,
  and the logs (`Gyro4All.log`, `Gyro4All-probe.log`).

