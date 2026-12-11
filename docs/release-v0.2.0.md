Combat polish preview for Windows x64 / DirectX 11.

Extract the entire ZIP and run `Windows/CreatureSandbox.exe`. Keep both accompanying folders together. Unreal Editor is not required; a fresh Windows machine may need Microsoft Visual C++ runtime prerequisites.

## What changed

- Bite, pulse, lunge, and the opponent's warning impact respect intervening arena geometry.
- Lunge damage resolves on a swept contact during its movement window, once per lunge. Starting a lunge no longer instantly damages a distant opponent.
- The enemy plans capsule-clear routes around pillars using a bounded arena grid. Diagonal paths cannot cut blocked corners; route shortcuts also require capsule clearance.
- Header and ability panels have darker backgrounds for more readable text.
- Versioned archive folders allow testing a new build without overwriting an older running copy.

## Controls

Enter: start. WASD: move. Mouse: look. LMB or J: bite. Q: lunge. E: pulse. Space: dodge. Shift: sprint. F: extract near the unlocked beacon. Escape: pause. R: restart.

## Validation

Unreal game/editor builds and Windows packaging pass locally. Both portable CTest suites pass. The packaged integration check passes 24 assertions, including wall blocking, delayed/single lunge contact, extraction/defeat transitions, and actual enemy movement around a pillar. Combat was played in the packaged window; the user completed movement and F interaction at the beacon, and the completion overlay was visually verified. The validation record separates automated checks from visual playtesting. GitHub Actions runs the portable tests on Windows and Linux; it does not build Unreal.

## Limits

Navigation is specific to this flat 32-by-24-cell arena, not a general navigation mesh. Thin obstacles rely on swept-edge clearance in addition to sampled occupancy. Attack visibility uses a center-to-center trace, so partially exposed targets may be protected by cover. Primitive art, debug ability effects, no audio, no multiplayer, and no clean-machine compatibility check remain. The main gameplay animation and arena/victory stills show 0.2.0; older defeat and beacon stills remain as historical material.

This is an independent, AI-assisted project and does not use an Alderon SDK. The ZIP includes the source revision; the accompanying SHA-256 file checks archive integrity.
