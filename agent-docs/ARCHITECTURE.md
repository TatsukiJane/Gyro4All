# Architecture and key rules

Moved out of AGENTS.md. Read before touching `src/core/` or an engine module.

```
DualSense --HID--> SDL3 (inside gyrolib.dll)
          --> GyroLib: calibration, gravity fusion, gyro space, smoothing, curves, activation,
                       views (contexts), flick stick, settings panel
          --> gl_update(now, host_state, view) -> out.yaw_degrees / out.pitch_degrees
          --> Gyro4All (winmm.dll proxy), on the game thread once per frame (end of the message pump, or the engine's own hook):
              core (src/core/): GyroLib, gate (focus, pause, cursor, view), XInput / native pad, status
              engine module (src/engines/<engine>/, through Engine): the rest; for Unreal (unrealEngine/):
                engine  <- GUObjectArray / FNamePool found by shape, reflection layout detected at runtime
                scene   <- GEngine -> GameViewport -> World -> OwningGameInstance -> LocalPlayers[0]
                           -> PlayerController, Pawn, PlayerCameraManager (view target, POV)
                host    <- focus, WorldSettings pauser, bShowMouseCursor, no gameplay view (DefaultPawn)
                view    <- the profile view whose ViewTargetClass matches the view target, else the default
                apply   -> view rotation += delta, written in memory (default: PlayerController.ControlRotation;
                           profiles: another reflected rotator, raw offsets, or WorldRotation=1)
```

Key rules:
- All GyroLib calls on **one owner thread**, the game thread: the one that pumps window messages (`PeekMessageW` and
  `PeekMessageA` hooks, `dllmain.cpp`), or the one an engine module runs the frame on (`Engine::frame_source`).
  The `gl_context` is created lazily on the first frame (`core/host.cpp`, `start_gyro`), never in `DllMain`;
  `DllMain` only registers hooks and reads (or creates) `Gyro4All.ini` and the profile. Exception: the DX12
  panel's render calls run on Gyro4All's own render worker thread (`overlay.cpp`), because UE moves
  `Present` between threads.
- GyroLib output is already integrated degrees: don't multiply by dt.
- Rotations are written straight into memory as degrees: float rotators in UE4, double in UE5 (the
  property's element size says which). Not through `AddYawInput`/`AddPitchInput`: UE4 multiplies them by
  `InputYawScale` (2.5; pitch -2.5) and UE5 deprecated those scales.
- Every engine memory access is guarded (`core/mem.hpp`, used by `ue.cpp`): a bad pointer returns "not
  found" instead of crashing the game.
- `src/core/` never includes anything from `src/engines/` (its CMake target has no include path there).
  Engine-specific knowledge (class names, window classes, module naming, profile view sections, probes)
  goes through `Engine` or stays in the engine module.
- One Gyro4All per install folder (session mutex): other exes in that folder that load the proxy stay plain
  system-DLL proxies.
- Steam Input may hide the physical pad or add its own gyro-to-mouse: test with it off and on, and watch
  for doubled motion.

