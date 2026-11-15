# First packaged playtest

Initial validation: December 11, 2026, Windows 11, Unreal 5.7.4 Development package. This record distinguishes visual observations from the 15 opt-in engine integration assertions. The first preview release tag identifies the source revision.

## Version 0.2.0 update

Both portable suites pass locally: resource/telegraph boundaries and obstacle routing. The packaged integration check now passes 24 assertions. Additional cases cover bite/pulse/lunge/enemy attacks blocked by a real arena wall, no instant distant lunge damage, a swept contact after movement, one hit per lunge, a pillar detour, and actual AI movement following that route for several world seconds.

A packaged combat playthrough was performed through the native game window: start, bite input, pulse, lunge input, opponent defeat and beacon unlock. The user then walked to the beacon with WASD and pressed F, confirming completion. The resulting **ENCOUNTER COMPLETE** overlay was also visually inspected and saved in [the victory capture](images/victory.png). This verifies the complete encounter loop jointly; it is not an automated input test. HUD text contrast was visually inspected in the updated build.

Remaining manual cases: moving across the telegraph boundary, sustained sprint exhaustion, many display sizes, cover at varying heights, and a clean-machine installation. The table below retains the original 0.1.0 observations as history; full extraction is now verified in 0.2.0.

## Version 0.1.0 record

| Check | Expected result | Result |
| --- | --- | --- |
| Fresh launch | Intro overlay; encounter waits for Enter | Observed in package |
| Movement and camera | WASD and mouse work; walls contain player | Pending |
| Bite | Damages a nearby opponent in front; respects cooldown | J input visibly damages opponent; damage/cooldown assertions pass |
| Lunge | Spends 25 stamina, moves forward, starts 4-second cooldown | Input/movement/cooldown observed; cost/damage assertions pass |
| Pulse | Spends 40; interrupts nearby windup and slows opponent | Input, effect and disruption observed; state assertions pass |
| Dodge | Spends 20; brief invulnerability; respects cooldown | Input/resource change observed; cost/protection assertions pass; cooldown boundary not manually checked |
| Exhaustion | Unaffordable ability does not activate; release sprint to regenerate | Unaffordable pulse assertion passes; sustained sprint input pending |
| Warning | Ground marker stays at locked position; damage matches circle | Marker and incoming label observed; moving across its boundary pending |
| Defeat | Life reaches zero; defeat overlay appears; R restarts | Zero life and defeat overlay observed; restart separately observed |
| Victory | Defeat opponent; approach beacon; F shows completion | Enemy defeat and beacon unlock observed; extraction assertion passes; full manual extraction pending |
| Pause | Escape freezes encounter; Escape resumes | Pause/resume overlays and frozen timer observed |
| Restart | R resets health, stamina, opponent and encounter state | Observed from paused encounter |
| Standalone package | Launches on Windows without the editor running | Passed locally; clean machine pending |

Known cases to inspect: opponent caught on pillars, attacks through walls, HUD overlap at smaller resolutions, and repeated ability presses during a pause or outcome overlay.
