# Creature Combat Sandbox

[![Combat rules](https://github.com/TheRevda/creature-combat-sandbox/actions/workflows/rules.yml/badge.svg)](https://github.com/TheRevda/creature-combat-sandbox/actions/workflows/rules.yml)

A small Unreal Engine 5.7 C++ experiment: a creature faces one opponent in an enclosed arena, then reaches an extraction beacon. The aim is to practice readable attack warnings, stamina decisions, and a complete encounter loop before adding more content.

![Actual packaged gameplay: opponent approach, attack warning, bite and pulse](docs/images/gameplay.gif)

Low-frame-rate capture from the packaged Windows game. The GIF preserves capture timing; it does not represent the game's rendering frame rate.

**[Download the Windows preview](https://github.com/TheRevda/creature-combat-sandbox/releases/tag/v0.1.0)** · [Development breakdown](docs/development.md) · [Validation record](docs/playtest-checklist.md)

This is an independent learning project. It uses engine primitive meshes and original code, with no Alderon assets or SDK dependencies. It is not a Path of Titans mod. Development is AI-assisted; this repository records the actual implementation and validation rather than claiming professional or historical experience.

## Current status

The Windows Development game and editor targets build against Unreal Engine 5.7.4, content generation succeeds, and a Windows preview package is available. It has been launched and visually checked locally. An opt-in check inside the packaged game passes 15 assertions covering abilities, protection, enemy defeat, extraction and player defeat. Portable rules also pass on Windows and Linux in CI. This is an early prototype with primitive art and known combat limits, not a finished game.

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

Use `-EngineRoot` if Unreal is installed elsewhere. The content step creates the arena map and two simple materials through Unreal's Python editor plugin. Run it before opening the arena or packaging. Generated content uses engine primitives; no downloaded art packs are needed. Packaging writes to the ignored `Releases` directory.

The resource math can be tested without Unreal:

```powershell
cmake -S . -B build-tests
cmake --build build-tests --config Release
ctest --test-dir build-tests -C Release --output-on-failure
```

Those tests check stamina spending, regeneration limits, invalid inputs, and inclusive telegraph boundaries. They do not verify engine integration, movement, rendering, or whether the encounter feels good.

After packaging, run `./Scripts/smoke_test.ps1` for the opt-in engine integration check. It launches the packaged executable without rendering, calls the gameplay actions, checks 15 state assertions, and exits. It does not simulate keyboard input or assess visuals. The check is excluded from Shipping builds. GitHub Actions runs the portable rules only; Unreal packaging and integration validation were run locally.

To prepare a release, commit the source and run `python Scripts/package_release.py`. It bundles the completed `Saved/StagedBuilds/Windows` output, omits debug symbols and runtime Saved files, records the source commit, checks ZIP integrity, and writes a SHA-256 checksum. Optional `Scripts/encode_preview.py` uses Pillow to encode existing captured PNGs; Pillow is not needed to build or play the game.

## Code map

- `SandboxFighter`: movement, abilities, damage, and the opponent's chase/windup/recovery behavior.
- `SandboxGameMode`: arena geometry and encounter progression.
- `SandboxHUD`: resource bars, cooldowns, instructions, and outcome overlays.
- `CombatRules.h`: engine-independent resource and distance rules.
- `Scripts/create_content.py`: reproducible map and material setup.

## Next checks

Continue manual playtesting, especially mouse-camera comfort, extraction on a full playthrough, and behavior around pillars. The opponent moves directly toward the player, so obstacles can block it. Bite and lunge currently check distance/facing without a wall trace, and lunge damage is evaluated before its movement. Navigation, authored animation, audio, and multiplayer are outside this first version.
