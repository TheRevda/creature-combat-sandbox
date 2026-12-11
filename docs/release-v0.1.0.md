First Windows preview of Creature Combat Sandbox.

Download `CreatureCombatSandbox-0.1.0-Windows.zip`, extract the whole archive, then run `Windows/CreatureSandbox.exe`. Unreal Editor is not required. Keep all accompanying folders together. Windows x64 and DirectX 11 are required; Microsoft Visual C++ runtime prerequisites may be needed on a fresh machine. Debug symbols are excluded from this download.

Controls: Enter to start; WASD to move; mouse to look; LMB or J to bite; Q to lunge; E to pulse; Space to dodge; Shift to sprint; F to extract after defeating the opponent; Escape to pause; R to restart.

Validation on the development machine:

- Unreal Engine 5.7.4 game and editor targets build successfully.
- Content generation and Windows packaging succeed.
- Packaged engine integration check: 15 assertions pass.
- Actual packaged gameplay captures show approach, attack warning, bite and pulse. Launch, pause/resume, restart, enemy defeat and the defeat overlay were visually observed.
- Portable combat rules pass on Windows and Linux in GitHub Actions.

Known limits: primitive art, no audio, direct enemy movement without navigation, distance/facing hits without wall traces, and immediate lunge damage before movement. Full manual extraction, warning-boundary movement, sustained sprint, clean-machine prerequisites and varied display sizes still need testing. This is an early independent, AI-assisted prototype, not an Alderon SDK mod.

The accompanying SHA256 file verifies the ZIP's integrity. It is not a code-signing certificate. Source, build scripts, and the validation record are in this repository.
