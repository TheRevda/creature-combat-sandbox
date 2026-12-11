# Building a readable encounter

The first goal is a complete loop: enter an arena, understand an opponent's attack, win or lose, and restart. The scene uses primitive meshes so that missing art does not hide problems with timing and controls.

## One attack, three stages

The opponent chases until it is within 240 Unreal units, records the player's position, and warns for 0.9 seconds. It then checks a 190-unit circle around that recorded position before recovering for 1.3 seconds. Locking the position gives the player a chance to react. A warning that followed the player until impact would communicate a different rule.

```mermaid
stateDiagram-v2
    Chase --> Windup: player within 240 units
    Windup --> Recovery: 0.9 seconds / resolve locked circle
    Recovery --> Chase: 1.3 seconds
    Windup --> Disrupted: player pulse
    Chase --> Disrupted: player pulse
    Recovery --> Disrupted: player pulse
    Disrupted --> Chase: 1.2 seconds
```

The visible warning uses an engine cylinder with a 100-unit base diameter. Its XY scale is 3.8, matching the 380-unit damage diameter. An earlier source revision used 3.4; that mismatch was corrected during review. This checks the intended geometry, but the marker still needs to be inspected in the running game.

## Stamina makes abilities compete

Lunge costs 25, pulse costs 40, and dodge costs 20 from a shared pool of 100. Sprint drains 20 per second; normal regeneration restores 16 per second. Holding sprint while moving at exhaustion prevents regeneration until sprint is released. That is an explicit current behavior, not a claim that it feels right.

The resource and circle calculations live outside Unreal in `CombatRules.h`. This makes boundary checks fast to run on Windows and Linux. Integration remains in the actor: an affordable ability can still fail to work correctly because of input, collision, or camera behavior. Unit tests cannot answer those questions.

## What broke during the first build

The editor target stopped before compiling gameplay because the machine lacked the .NET Framework SDK required by Unreal's SwarmInterface module. Building the game target separately made it possible to check C++ while resolving that dependency.

That compilation found an incorrect call to `ADirectionalLight::GetDirectionalLightComponent`. The actor does not expose that runtime getter in this engine version. The fix obtains the light component through `GetLightComponent`, then casts it to `UDirectionalLightComponent`. The Windows Development game target compiled successfully after the fix.

## Evidence and remaining work

- The game target has compiled locally against Unreal 5.7.4.
- The portable rules suite has passed locally and in Windows/Linux GitHub Actions.
- Editor/content generation and Windows cooking/packaging have now succeeded after installing the SDK. The packaged executable has been launched and visually checked; actual captures are in `docs/images`.
- The packaged integration check passes 15 assertions, including ability costs, cooldown rejection, interruption, protection, extraction, and defeat. It calls gameplay actions directly and does not replace input or camera playtesting.
- In 0.1.0 the opponent used direct movement, lunge damage was immediate, and attacks lacked wall traces. Those were the concrete problems targeted by 0.2.0 below.

The first Windows preview is playable, but manual acceptance testing remains incomplete. The checklist distinguishes observed UI behavior, automated state checks, and untested cases rather than treating all three as equivalent.

## Version 0.2.0: contact and cover

The bite still uses reach and facing, but now also requires an unobstructed center-to-center visibility trace. Pulse and the enemy impact share that cover rule. Ignoring the attacker and target in the trace makes the relevant question whether arena geometry lies between them. This is deliberately conservative: a partially exposed creature may still be protected if its center is behind cover.

Lunge now records its launch position and direction and opens a 0.35-second contact window. Each gameplay tick sweeps a small attack sphere over the movement since the previous tick. A valid enemy contact must also pass the cover check, applies 32 damage, and closes the window. Starting the ability no longer performs a 450-unit instant damage check. Dodge cancels an active lunge. The integration test checks delayed contact and rejects a second hit from the same lunge.

## Version 0.2.0: getting around pillars

This scene is one flat arena, so it uses a bounded 32-by-24-cell A* grid rather than an engine-wide navigation system. The planner samples capsule occupancy and sweeps each candidate edge. Eight-direction movement is permitted, but diagonal edges cannot cut blocked corners. The engine-independent A* implementation has tests for the only opening in a wall, unreachable targets, blocked corners and rejected edges.

The creature walks directly when its capsule has clearance. Otherwise it follows waypoints and periodically replans against the target's location; shortcuts are accepted only after another capsule sweep. Occupancy is rebuilt when planning, allowing moved blockers to affect the next route. This is not a solution for slopes, multiple floors or larger maps, and no general performance claim is made.

The packaged test places the opponent and player on opposite sides of an actual pillar, checks the planned detour, then lets real AI and character-movement ticks run. It verifies that the opponent reaches the player's side, rather than treating a nonempty array of waypoints as proof of movement. All 24 integration assertions pass.

The updated combat was played in the packaged window. After opponent defeat, the user completed movement and F interaction at the beacon; the completion overlay was also inspected. The record identifies that human-assisted step explicitly. The README animation shows the updated combat, while the victory still records the final state.

## Assistance and ownership

The code, tests, build investigation, and documentation were produced with AI assistance. This write-up describes changes visible in the source and actual build results; it does not present an invented personal development history. A reviewer can follow the rules, reproduce the checks, and identify what is still unfinished.
