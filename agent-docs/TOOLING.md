# Tooling and build

Moved out of AGENTS.md. Build, test, deploy, benchmark and CI commands.

- `um` (universal-modder CLI) is on PATH: `um scan "<game>"`, `um backup ...`, `um win ...` (launch,
  screenshot, drive the game), `um publish check`.
- Visual Studio 2026 Community (v18, MSVC 14.51, cl 19.51). VS's bundled `cmake` and `ninja` are on the
  user PATH (added 2026-10-08; needs an app/terminal restart to show up). `cl`/`link` are not, because
  they also need `INCLUDE`/`LIB`: run them through `tools\vsdev.cmd`, which loads `vcvars64.bat` and then
  runs its arguments, e.g. `cmd //c 'tools\vsdev.cmd cl /nologo /EHsc foo.cpp'` from Git Bash.
  CMake with the default Visual Studio generator finds MSVC by itself; `-G Ninja` needs `vsdev.cmd`.
- Python 3.13 and uv are available for helper scripts. git is available; gh is not.
- Build Gyro4All: `bash tools/build-gyro4all.sh`. Build + unit tests: `bash tools/test-gyro4all.sh`. Build + release zip: `bash tools/package-gyro4all.sh` (see
  "Releases" below). Install into any UE game:
  `bash tools/deploy-gyro4all.sh "<game>\<Project>\Binaries\Win64" [remove]` (installs `winmm.dll`; prefix
  `PROXY=version.dll` to install under that name when `winmm.dll` doesn't load or another mod owns it; Gears of War:
  E-Day needs `version.dll`).
  Sensor test tool: `tools/gyroprobe` (`gyroprobe.exe [seconds]`, `--settings`).
  RE Engine type database (TDB 69/70/71/81/82/83) from a game exe, offline: `python -I tools/reEngine/tdbdump.py "<game>\<exe>" --type
  app.PlayerCamera [--methods]`, `--find <regex>` (types), `--field <regex>` (fields), `--all <out.txt>`.
  A method's code in the running game (TDB 71+, read-only): `uv run --with numpy --with capstone python -I
  tools/reEngine/methoddump.py "<game>\<exe>" --type <class> [--method <name>]`.
- Performance: `bench/BENCHMARKS.md` (method, results, optimisation analysis); tools `tools/bench.sh`
  (modes vanilla / mod / mod-nopanel, PresentMon capture with Ctrl+Shift+F9 marks, report).
- `bash tools/fetch-deps.sh` fills the git-ignored `third_party/` (MinHook 1.3.4, ImGui 1.92.9b,
  Vulkan-Headers 1.4.309) and keeps what is already there. MinHook is only used for protected exes (inline hooks). It
  then builds both GyroLib SDKs from source at the commit pinned in `tools/gyrolib-sdk.sh` (our fork until GyroLib ships
  its SDL fix): `tools/build-gyrolib-x64.sh`, and `tools/build-gyrolib-x86.sh` with the same patched SDL
  (`tools/gyrolib-x86/*.patch`: our Win32 fixes; GyroLib has no x86 SDK).
- Manager: `bash tools/build-manager.sh` runs its unit tests and builds it (needs the .NET SDK 10 or later). Its zip:
  `bash tools/package-manager.sh` after `package-only-gyro4all.sh` (x64, and x86 when built): packs
  `Gyro4AllManager.exe` with the release zips' files as `payload/x64` and `payload/x86`, and their list `payload/files.txt` (checked at start), into
  `build/release/Gyro4All-v<version>-manager.zip`.
- x86 (32-bit games): `ARCH=x86` before `build-gyro4all.sh`, `test-gyro4all.sh` or `package-only-gyro4all.sh`
  (`build/Gyro4All-x86`, zip `Gyro4All-v<version>-x86.zip`); `deploy-gyro4all.sh` picks x86 or x64 from the exe.
- To update GyroLib: bump `GYROLIB_VERSION` and `GYROLIB_COMMIT` (and `GYROLIB_REPO` if it moves) in
  `tools/gyrolib-sdk.sh`, run `tools/fetch-deps.sh`, rebuild, and redeploy (users keep their `gyrolib.ini`).
- CI (`.github/workflows/`): `build.yml` (reusable: fetch-deps, build, unit tests, package on `windows-2025`),
  `release.yml` (manual) and `nightly.yml` (03:00 UTC, rolling `nightly` prerelease, skipped when the default branch
  hasn't changed). The runners build with their own Visual Studio, not the one on the dev PC.

