# Source layout

Moved out of AGENTS.md. Where each file lives and what it does.

- `src/`: the mod, MSVC x64 and x86 (32-bit games), CMake. `CMakeLists.txt` (the version, the `winmm` DLL target),
  `engine_registry.cpp` (the list of engine modules linked in), `engine_registry_x86.cpp` (the x86 build's: only modules
  ported to 32-bit games, each layout from the pointer size, never x64 offsets; the rest get `engines/generic/`, the gyro
  as right-stick input). Unreal (UE4) and Unity are in it with their camera probes; keep their code building for both.
- `src/core/`: engine-neutral (CMake object library `gyro_core`).
  - `dllmain.cpp`: entry point, engine selection and the per-frame `PeekMessageW` and `PeekMessageA` hooks. `proxy.cpp`/`proxy.def`:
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
  - `overlay.cpp`: the hooks that draw the settings panel: GyroLib's own in DX12, `gyro4all.dll` (`src/panel/`) in the rest. `notify.cpp`: on-screen notices (GDI); their texts in the panel's
    languages are in `notice_text.hpp` (one row per notice, `notice::text<Id>(args)`), never a literal in `notify::show`. `deps.cpp`:
    Visual C++ runtime check before loading GyroLib. `log.cpp`, `perf.cpp`.
- `src/panel/`: `gyro4all.dll`, loaded by `winmm.dll` when the panel is on: GyroLib's panel in DX9, DX10, DX11, Vulkan and
  OpenGL games, and Gyro4All's own settings window (`settings_ui.cpp`, texts in `settings_text.hpp`) in those and DX12.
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
- `src/engines/godot/`: Godot 4.1+ (object library `gyro_godot`, x64 only), through the GDExtension interface found in the exe
  (`godot_api.cpp`). `godot_search.cpp`: finds by itself which node rotations or script variables turn the active `Camera3D`
  and tests them live; `godot_engine.cpp`: the camera, the view, the `[Godot]` profile sections; `godot_match.hpp`: no game
  access, unit-tested.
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
- `third_party/`: the GyroLib SDKs, MinHook, ImGui and Vulkan-Headers (git-ignored; versions in `tools/fetch-deps.sh` and
  `tools/gyrolib-sdk.sh`).
- `tools/`: build, package, deploy, benchmark and test tools (see Tooling). Engine-specific debug and camera-finding
  tools go in `tools/<engine>/` (same names as `src/engines/`), each with a `README.md` of step-by-step instructions:
  `tools/reEngine/` (`tdbdump.py`, `camera_finder.lua`), `tools/unrealEngine/` and `tools/unity/` (the built-in camera probes),
  `tools/unrealEngine3/` (`ue3tool.py`: UE3 reflection, scene, snapshot diff and camera write test on a running game),
  `tools/unrealEngine2/` (`ue2tool.py`: the same for 32-bit UE2 / UE2.5 games),
  `tools/naughtyDog/` (`ndscan.py`: a Naughty Dog exe's camera vtables, Prepare slot, CameraManager handle and camera list,
  from its RTTI and function-name strings, game closed).
  `tools/genome/` (`shapes.py`: the Genome module's code shapes checked against a game build; `pe.py`: exports, named
  disassembly, references, a dump of a running game; `heapstates.py`: cued state search in the camera admin and the
  player's property sets; `phases.py` with `test-switches.patch`: synthetic-input tests).
  Engine-neutral: `tools/camtrace/` (`guided.py`: sound-cued read-only search for the view's copies and sources, the
  first step; `camtrace.py`: copies of the view at fixed addresses, write tests, one-hit
  hardware write breakpoints through cdb, code references and signatures).
- `src/manager/`: `Gyro4AllManager.exe`, the installer window shipped as its own zip. C#, Avalonia on .NET 10, one self-contained
  x64 exe for Windows and Wine/Proton (no WinUI 3, WinRT or icon fonts: they don't work there; `Core/Wine.cs` holds the differences); not part of the CMake build or of `winmm.dll`, never loaded by a game. Its version is read from `src/CMakeLists.txt`.
  - `Core/`: no window, unit-tested (`tests/manager/`, xunit). `Stores.cs` (finds the games), `ExeFinder.cs` (which exe, so
    which folder), `Catalog.cs` (GAMES.md's table and `games.json`), `Installer.cs`, `Online.cs` (notices, self-update),
    `Report.cs`, `ManagerSettings.cs`, `Presets.cs` (named copies of a game's settings), `GameSettings.cs` (the Gyro4All.ini form's settings and the menu key),
    `OldRuntime.cs` (a game's old `msvcp140*.dll`: same rule as `src/core/deps.cpp`, change both).
  - **A setting added to the in-game window (`src/panel/settings_ui.cpp`) goes into `GameSettings.All` too**: a test compares
    the keys, limits and defaults.
  - `texts.json`: its texts in the in-game panel's languages, by the English text (`{0}` for each value). In the code a text
    is `Tr("English")`, or `TrF($"... {value}")`; the markup is written in English (`Core/Texts.cs`). **A new or changed text
    needs its row there**: a test fails on a missing, unused or incomplete one, and on a text the panel
    (`src/panel/settings_text.hpp`) translates differently. A language added to the panel goes into `Texts.Languages` too.
  - `games.json`: the games that need something else than `winmm.dll` next to their exe (`version.dll`, `gyro4all.asi`, another
    folder). **Add a game's rule there when its GAMES.md notes ask for one**: a test checks the two against each other.
  - It reads GAMES.md's table from its payload: keep its five columns, and name each game's exe (and folder) in backticks.
  - `notes.json`: GAMES.md's status and notes in the same languages, by English sentence, each name in backticks a value
    (`{0}`; `Catalog.Sentences` splits them). **A new or changed sentence there needs its row**: a test fails on a missing or
    incomplete one. A sentence without a row shows in English.
  - `src/manager/online-notices.json`: notices shown once at start, read from `main` on GitHub, so a push there publishes them to
    every user. A list of `{"id", "title", "text", "url", "date", "until", "min_version", "max_version", "translations"}`; only `id` (never
    reused) and `title` are required, dates are `YYYY-MM-DD`. `text` takes **bold**, *italic*, lists and line breaks (`\n` or
    `<br/>`), nothing else of markdown (`Markdown.cs`). `translations` is `{"ru": {"title", "text"}}` by language code;
    a missing one shows in English. Give passing notices an `until` so the list doesn't grow.
  - `GYRO4ALL_MANAGER_DATA=<folder>`: another data folder instead of `%LOCALAPPDATA%\Gyro4AllManager`, for testing.
- `src/manager/*.cpp`: our earlier C++ manager (`mine` only, x64 build). Still built and unit-tested, no longer packed: the zip holds the C# one above. Never loaded by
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
- In a game's `Binaries\Win64`: `winmm.dll` (or `version.dll`) and `Gyro4All\` with `gyrolib.dll`, `gyro4all.dll`,
  `profiles\`, `Gyro4All.ini` (mod settings) and `gyrolib.ini` (GyroLib settings), both created on first run,
  and the logs (`Gyro4All.log`, `Gyro4All-probe.log`).

