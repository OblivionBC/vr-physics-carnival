# VR Carnival — Claude Code context

Unreal Engine 5.8 VR project built on the VR Template. Player grabs and throws
physics props at carnival stalls using motion controllers. Module: `PhysicsCarnival`.

## Rules for Claude Code
- Work in C++ only. Do NOT attempt to edit `.uasset`/Blueprint files.
- Each carnival game is a C++ class extending `ACarnivalGameBase`.
- Keep per-game logic in the subclass; shared grab/throw/score stays in base classes.
- After generating a class, tell the human exactly what to wire up in the editor.
- Build target: PC VR (OpenXR). No Quest-standalone-specific code unless asked.

## Architecture
See `Docs/GDD.md`, Section 3, for the full class list and responsibilities.

## Build order (all classes exist as of scaffolding)
UGraspInteractionComponent -> AGrabbableProp -> UCarnivalScoreComponent -> AScoreZone
-> AProjectileRack -> ACarnivalGameBase -> ARingTossGame -> (stretch) BottleKnockdown,
HoopToss, CarnivalGameManager.

## Source layout
All classes live in `Source/PhysicsCarnival/`. The module depends on
`HeadMountedDisplay` (for `UMotionControllerComponent`) — see `PhysicsCarnival.Build.cs`.
