# AGENTS.md

Guidance for AI code agents. Short on purpose: read only the linked file you need.

Gyro4All (formerly GyroUE) is a gyro-aiming mod for PC games: a standalone system-DLL proxy (`winmm.dll` /
`version.dll`) that turns DualSense (and other SDL pad) motion into the in-game camera. Gyro math comes from GyroLib;
an engine-neutral core (`src/core/`) plus one module per engine (`src/engines/<engine>/`) do the rest.

## Where to look

| You need | Read |
|---|---|
| Running journal, findings, versions, dead ends (record every new finding here) | [MODLOG.md](MODLOG.md) |
| How it works, profile format, camera probe, log reference | [docs/ADVANCED.md](docs/ADVANCED.md) |
| Supported games and notes (shipped to users) | [docs/GAMES.md](docs/GAMES.md) |
| Which games to add next, and in what order | [agent-docs/GAME_BACKLOG.md](agent-docs/GAME_BACKLOG.md) |
| Architecture, threading and memory-safety rules | [agent-docs/ARCHITECTURE.md](agent-docs/ARCHITECTURE.md) |
| Where each source file lives | [agent-docs/LAYOUT.md](agent-docs/LAYOUT.md) |
| Finding the camera of a new game (tools, order, anti-debug rules) | [agent-docs/FINDING_CAMERA.md](agent-docs/FINDING_CAMERA.md) |
| Build, test, deploy, benchmark, CI, GyroLib update | [agent-docs/TOOLING.md](agent-docs/TOOLING.md) |
| Building and publishing a release | [agent-docs/RELEASES.md](agent-docs/RELEASES.md) |

When asked to add game support: open the backlog first, pick from it, then follow FINDING_CAMERA. After finding the
camera, also search for FOV data for zoom compensation.

## Ground rules

- Never commit or ship game files, extracted assets, decompiled output or GyroLib's build artifacts that
  we didn't build. A release ships only our own code (with MinHook linked in), GyroLib and their license
  notices (`Gyro4All\licenses\`).
- Ask before installing Gyro4All or any loader (e.g. UE4SS) into a game folder, editing game or registry
  settings, changing Steam Input settings, or deleting anything. Back up saves first with `um backup create`.
- Gyro4All is `GPL-3.0-or-later` with the additional permissions in `COPYING.md`. New source files start
  with the same three-line license header as the others. Only add third-party code whose license is compatible with
  GPLv3, with its notice in `docs/CREDITS.md`.
- Single-player / offline games without anti-cheat only (no EAC, BattlEye or kernel anti-cheat).
- Don't present untested behaviour as working. "Builds" is not "works in game"; verify in game and say
  which pad, connection (USB/BT) and Steam Input state it was tested with.
- Do not write local system paths, device hardware addresses, users or any sensitive information 
  into code comments nor *.md files
- Do not increase release version automatically. Ask for version to use if needed.

