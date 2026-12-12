# Game backlog

Games installed on the maintainer's PC that `docs/GAMES.md` doesn't list yet. When asked "what games can we add?",
answer from this file. Before starting one for upstream: check the upstream repo's open issues, open an issue for the
game, `@` the owner (see the contribution process in the maintainer's memory). Update this file and `docs/GAMES.md`
when a game moves to supported. Last checked: 2026-12-12.

## Order

1. **High On Life**, Steam. Unreal Engine 4, first-person shooter. In progress (branch `high-on-life`): static triage
   says the generic `ControlRotation` and FOV paths apply (MODLOG 2026-12-12); waiting for the in-game test.
2. **Far Cry Primal**, Steam. Dunia 2, first-person. `docs/GAMES.md` already lists Far Cry 3/4/5/6 (Dunia 2) as next.
3. **Grand Theft Auto IV: Complete Edition**, Steam. RAGE, third-person shooter; other RAGE-family games work, this
   version is untested.
4. **Split Fiction**, Unreal Engine 5. Co-op, mostly third-person with little aiming:
   check first that the gyro does anything useful.

## Low value or unclear

- Detroit: Become Human (Quantic Dream): near-fixed camera, no aiming.
- The Dark Pictures: The Devil in Me (UE4): walking camera, no shooting; just test it out of the box.
- Yakuza Kiwami 2 (Dragon Engine): little aiming.
- BioShock: Legacy Edition (Unreal 2.5): check whether the BioShock Remastered support covers it.
- God Hand Rearmed, Overcooked! 2, Untitled Goose Game: no aiming, not worth it.
- `gow3-windows`: unknown what it is; ask the maintainer.

## Not suitable

Guilty Gear Strive, Mortal Kombat 1, EA SPORTS FC 26 (genre); Dota 2, Counter-Strike 2 (multiplayer, anti-cheat).
