# First packaged playtest

Initial validation: December 11, 2026, Windows 11, Unreal 5.7.4 Development package. This record distinguishes visual observations from the 15 opt-in engine integration assertions. The first preview release tag identifies the source revision.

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
