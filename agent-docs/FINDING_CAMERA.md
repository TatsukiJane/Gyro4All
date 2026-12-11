# Finding the camera of a new game

Moved out of AGENTS.md. Read when a game's camera isn't found by the engine's own route.

Start with the engine's own route (reflection, the engine module's probe, `tools/<engine>/`). **As soon as that doesn't
find the camera** (no reflection, no known global, value searches that only turn up copies the game rewrites), switch to
`tools/camtrace/` before spending more time on whole-memory searches. First its sound-guided search (`guided.py`: about a
minute of cued moves, read-only, nothing saved to disk, no debugger) lists the view's copies and any stored angle,
direction or quaternion; write-test those. Only if every candidate is a copy the game rewrites, follow the writes back
with one-hit hardware breakpoints until a write sticks and the view follows (steps in its README). It found Metro Exodus's view in three breakpoints after hours of value searches had failed. Ask
the user before attaching the debugger and have them save first; never on games with anti-debugging (Themida, Denuvo):
there, use Gyro4All's own write watcher (`WriteWatch` in `Gyro4All.ini`, no debugger; camtrace README), which can also
follow the game's mouse or pad input forward (`r:ri+24`, `r:xi+c`) when the copies lead nowhere.
Order of the tools (camtrace README, "Which tool when"): static triage of the exe first (protection, imports, RTTI,
community tables; game closed), then `guided.py`, then read the code around a static address with `refs` and a
disassembler, and only then breakpoints, for what reading can't settle (virtual calls, heap objects, several
writers). The debugger can't search: it needs an address from `guided.py`. A write test is always the proof.
After finding the camera, remember to search for FOV data for zoom compensation feature.

