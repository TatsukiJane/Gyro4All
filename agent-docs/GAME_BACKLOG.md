# Game backlog

Games installed on the maintainer's PC that `docs/GAMES.md` doesn't list yet. When asked "what games can we add?",
answer from this file. Before starting one for upstream: check the upstream repo's open issues, open an issue for the
game, `@` the owner (see the contribution process in the maintainer's memory). Update this file and `docs/GAMES.md`
when a game moves to supported. Last checked: 2026-12-24.

## Order

1. **High On Life**, Steam. Unreal Engine 4, first-person shooter. Branch `high-on-life`: works with no
   profile, tested with a synthetic pad only (MODLOG 2026-12-24); waiting for a test with a real controller.
2. **Far Cry Primal**, Steam, x64. Dunia 2, first-person (bow, spear, club). Not in the Dunia module, which knows Far Cry
   3, 4 and 5; an unknown Dunia game (New Dawn, upstream issue 170) falls back to gyro as right stick. The exe looks
   packed (Denuvo-like sections: `.arch`, `.srdata` with entropy 7.9), so no debugger: `WriteWatch` only. No upstream issue.
3. **Batman: Arkham Asylum GOTY**, x86. Unreal Engine 3, third-person, the gyro helps with the batarang and gadgets only. Try
   the UE3 module out of the box first. The copy has no `ShippingPC-BmGame.exe` (only `.exe.old`): check
   that it starts at all. No upstream issue.
4. **Split Fiction**, x64, Unreal Engine 5, no anti-cheat files found. Co-op, mostly third-person with little aiming:
   check first that the gyro does anything useful.

## Low value

- The Dark Pictures: The Devil in Me (UE4): walking camera, no shooting; just test it out of the box.
- Yakuza Kiwami 2 (Dragon Engine): little aiming.
- Detroit: Become Human (Quantic Dream): near-fixed camera, no aiming.

## Installed and already supported

Nothing to add, only to install: BioShock Remastered (Steam calls it "BioShock: Legacy Edition"), Cyberpunk 2077, Days
Gone, GTA IV: The Complete Edition (as an `.asi`: `dinput8.dll` there is already the ASI loader's name). With Gyro4All
installed: Mafia II: Definitive Edition, Metal Gear Solid 4, Onimusha: Way of the Sword, Resident Evil 5, Tainted Grail.

## Not suitable

- No aiming: God Hand Rearmed, Overcooked! 2, Untitled Goose Game.
- God of War III (`gow3-windows`, a PC port of the PS4 version): fixed camera.
- Genre: EA SPORTS FC 26, the UFC ports.
- Multiplayer, anti-cheat: Dota 2, Counter-Strike 2, Roblox.
- Emulated (Cemu: Breath of the Wild): the emulator has its own motion input.
