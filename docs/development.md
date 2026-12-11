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
- The opponent uses direct movement rather than navigation. The pillars may obstruct it.
- Lunge applies its damage check immediately within reach; it is not a swept hit along the later movement path.
- Bite and lunge currently use distance and facing checks, without a line-of-sight trace. Walls can therefore produce incorrect hits.

The first Windows preview is playable, but manual acceptance testing remains incomplete. The checklist distinguishes observed UI behavior, automated state checks, and untested cases rather than treating all three as equivalent.

## Assistance and ownership

The code, tests, build investigation, and documentation were produced with AI assistance. This write-up describes changes visible in the source and actual build results; it does not present an invented personal development history. A reviewer can follow the rules, reproduce the checks, and identify what is still unfinished.
