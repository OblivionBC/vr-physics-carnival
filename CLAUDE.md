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

## Class list
AGrabbableProp -> UCarnivalScoreComponent -> AScoreZone -> APopTarget (: AScoreZone)
-> AProjectileRack -> ACarnivalGameBase (abstract) -> concrete stalls: ARingTossGame,
ATargetGalleryGame, AWhackAMoleGame, ABottleKnockdownGame, AHoopTossGame.
High scores persist via UCarnivalSaveGame.

Grabbing is the VR template's `BP_GrabComponent` on `BP_Grabbable_Base` (reparented to
AGrabbableProp) — there is no C++ grab component. Scoring is tag-based: props/projectiles
carry an actor Tag that AScoreZone matches against RequiredPropTag.

Per-stall rules override `ACarnivalGameBase::OnScored` (a BlueprintNativeEvent, so C++ or
Blueprint). Reactive targets override `AScoreZone::Score` (see APopTarget).

## Source layout
All classes live in `Source/PhysicsCarnival/`.
