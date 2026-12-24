# Releases

Moved out of AGENTS.md. Read only when asked to build or publish a release.

Every time you build a new version of Gyro4All, also produce its release zip:

1. Bump the version in `project(Gyro4All VERSION x.y.z ...)` in `src/CMakeLists.txt`. That is the
   only place it lives: the DLL's log line (`Gyro4All x.y.z in ...`) and the zip name both come from it.
   Never hard-code the version anywhere else.
2. Run `bash tools/package-gyro4all.sh`. It builds, checks that `winmm.dll` carries that exact version,
   and writes `build/release/Gyro4All-v<version>.zip` and `build/release/SHA256SUMS.txt` (its SHA256). Extract the zip into a game's
   `<Project>\Binaries\Win64` folder: `winmm.dll` plus `Gyro4All\` (`gyrolib.dll`, `gyro4all.dll`, all `profiles/`,
   `licenses/`, and `readme/` with `README.md` and `docs/` (`TROUBLESHOOTING.md`, `ADVANCED.md`, `CREDITS.md`, `GAMES.md`), as in the repository). It ships no `gyrolib.ini` or `Gyro4All.ini` (both created on first run), so users keep
   their settings when they update.
3. Record the new version and what changed in `MODLOG.md`.

The zip and `SHA256SUMS.txt` are the assets of the GitHub release tagged `v<version>`. Published releases come from
GitHub Actions: push the bumped version, run Actions > Release (it refuses a version whose tag exists), then review the
draft's notes and publish it on GitHub (that creates the tag). Commit, push and publish only when the user asks. Never put game files, extracted
assets or `gyrolib.ini`/`Gyro4All.ini`/logs into it; if the script's file list shows anything else, fix the script.
