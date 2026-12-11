# Creature Combat Sandbox

A small Unreal Engine 5.7 C++ experiment: a creature faces one opponent in an enclosed arena, then reaches an extraction beacon. The aim is to practice readable attack warnings, stamina decisions, and a complete encounter loop before adding more content.

This is an independent learning project. It uses engine primitive meshes and original code, with no Alderon assets or SDK dependencies. It is not a Path of Titans mod. Development is AI-assisted; this repository records the actual implementation and validation rather than claiming professional or historical experience.

## Current status

The Windows Development game target compiles successfully against Unreal Engine 5.7.4. The standalone combat-rule tests also pass locally. The Unreal editor build and packaged game are still pending; a playable release is not available yet. The editor build currently requires the missing .NET Framework SDK on the development machine. Successful compilation does not establish that the encounter works in play.

## Encounter

- Move around the arena, manage stamina, and defeat the opposing creature.
- Its attack locks a position before landing. Move out of the warning circle, dodge, or interrupt it with a pulse.
- After defeating it, approach the green beacon and press F to finish.

| Input | Action |
| --- | --- |
| Enter | Start encounter |
| WASD / mouse | Move / look |
| Left mouse | Bite |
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

## Code map

- `SandboxFighter`: movement, abilities, damage, and the opponent's chase/windup/recovery behavior.
- `SandboxGameMode`: arena geometry and encounter progression.
- `SandboxHUD`: resource bars, cooldowns, instructions, and outcome overlays.
- `CombatRules.h`: engine-independent resource and distance rules.
- `Scripts/create_content.py`: reproducible map and material setup.

## Next checks

Compile the editor target, generate content, and test a full victory and defeat in a packaged Windows build. The opponent currently moves directly toward the player, so obstacles can block it; navigation, authored animation, audio, and multiplayer are outside this first version.
