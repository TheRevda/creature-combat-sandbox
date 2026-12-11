# Creature Combat Sandbox

[![Combat rules](https://github.com/TheRevda/creature-combat-sandbox/actions/workflows/rules.yml/badge.svg)](https://github.com/TheRevda/creature-combat-sandbox/actions/workflows/rules.yml)

A small Unreal Engine 5.7 C++ experiment: a creature faces one opponent in an enclosed arena, then reaches an extraction beacon. The aim is to practice readable attack warnings, stamina decisions, and a complete encounter loop before adding more content.

![Actual packaged gameplay: opponent approach, attack warning, bite and pulse](docs/images/gameplay.gif)

Low-frame-rate capture from the packaged Windows 0.2.0 game. The GIF preserves capture timing; it does not represent the game's rendering frame rate.

**[Download the Windows preview](https://github.com/TheRevda/creature-combat-sandbox/releases/tag/v0.2.0)** · [Development breakdown](docs/development.md) · [Validation record](docs/playtest-checklist.md) · [Roadmap](docs/roadmap.md)

This is an independent learning project. It uses engine primitive meshes and original code, with no Alderon assets or SDK dependencies. It is not a Path of Titans mod. Development is AI-assisted; this repository records the actual implementation and validation rather than claiming professional or historical experience.

## Current status

The Windows Development game and editor targets build against Unreal Engine 5.7.4, content generation succeeds, and a Windows preview package is available. An opt-in check inside the packaged game passes 24 assertions covering abilities, cover, lunge contact, encounter outcomes, and actual enemy route following. Portable resource and routing tests also run on Windows and Linux in CI. This is an early prototype with primitive art and documented limits.

Version 0.2.0 adds cover-aware attacks, contact-based lunges, obstacle routing, and clearer HUD panels. See the [release notes](docs/release-v0.2.0.md).

The complete encounter loop has been checked in the packaged game, with the user completing movement and F interaction at the beacon. [Victory screenshot](docs/images/victory.png).

## Try the Windows build

Download the release ZIP, extract the whole archive, and run `Windows/CreatureSandbox.exe`. Keep the accompanying Engine and CreatureSandbox folders together. Unreal Editor is not required to play. The build is Windows x64 / DirectX 11; it was checked on the development machine, not a clean Windows installation. Microsoft Visual C++ runtime prerequisites may be needed on another machine.

## Encounter

Read [the development breakdown](docs/development.md) for the attack-state design, a real compilation fix, and the limits of the current checks. The [packaged playtest checklist](docs/playtest-checklist.md) tracks the remaining acceptance checks.

- Move around the arena, manage stamina, and defeat the opposing creature.
- Its attack locks a position before landing. Move out of the warning circle, dodge, or interrupt it with a pulse.
- After defeating it, approach the green beacon and press F to finish.

| Input | Action |
| --- | --- |
| Enter | Start encounter |
| WASD / mouse | Move / look |
| Left mouse / J | Bite |
| Q | Lunge: 25 stamina, 4-second cooldown |
| E | Interrupting pulse: 40 stamina, 7-second cooldown |
| Space | Dodge: 20 stamina |
| Shift | Sprint |
| F | Use extraction beacon |
| Escape / R | Pause / restart |

## Build

Install Unreal Engine 5.7, a supported Visual Studio C++ toolchain, Windows SDK, and .NET Framework SDK. From PowerShell in this directory:

```powershell
./Scripts/build.ps1 -Task Editor
./Scripts/build.ps1 -Task Content
./Scripts/build.ps1 -Task Package
```

Use `-EngineRoot` if Unreal is installed elsewhere. The content step creates the arena map and two simple materials through Unreal's Python editor plugin. The generated assets are included; rerun the script to recreate missing assets. Generated content uses engine primitives; no downloaded art packs are needed. Packaging writes to the ignored `Releases/0.2.0` directory, or a supplied `-ArchiveDirectory`.

The resource math can be tested without Unreal:

```powershell
cmake -S . -B build-tests
cmake --build build-tests --config Release
ctest --test-dir build-tests -C Release --output-on-failure
```

Those tests check stamina spending, regeneration limits, invalid inputs, inclusive telegraph boundaries, obstacle detours, blocked diagonals, swept-edge rejection and unreachable paths. They do not verify engine integration, movement, rendering, or whether the encounter feels good.

After packaging, run `./Scripts/smoke_test.ps1` for the opt-in engine integration check. It launches the packaged executable without rendering, checks 24 assertions, and exits. Most checks call gameplay actions directly; the last check runs actual AI/character ticks around a pillar. It does not simulate keyboard input or assess visuals. The check is excluded from Shipping builds. GitHub Actions runs portable tests only; Unreal packaging and integration validation were run locally.

To prepare a release, commit the source and run `python Scripts/package_release.py`. It bundles the completed `Saved/StagedBuilds/Windows` output, omits debug symbols and runtime Saved files, records the source commit, checks ZIP integrity, and writes a SHA-256 checksum. Optional `Scripts/encode_preview.py` uses Pillow to encode existing captured PNGs; Pillow is not needed to build or play the game.

## Code map

- `SandboxFighter`: movement, abilities, damage, and the opponent's chase/windup/recovery behavior.
- `SandboxNavigation` / `ArenaPath.h`: cover traces, lunge contact sweeps, capsule-clear arena routing and portable A*.
- `SandboxGameMode`: arena geometry and encounter progression.
- `SandboxHUD`: resource bars, cooldowns, instructions, and outcome overlays.
- `CombatRules.h`: engine-independent resource and distance rules.
- `Scripts/create_content.py`: reproducible map and material setup.

## Next checks

Continue manual playtesting, especially mouse-camera comfort, telegraph-boundary movement and behavior around pillars. Routing is specific to the flat arena, and center-to-center attack traces may reject partly exposed targets. Authored animation, audio, multiplayer, and a clean-machine compatibility check remain unfinished.
