# VR Physics Carnival — Build Plan & Claude Code Brief

A small, physics-based VR carnival built on Unreal Engine's VR Template. Player uses motion controllers to grab and throw objects at carnival stalls (ring toss, bottle knockdown, hoop toss), each with its own scoring and reset logic.

This document defines the architecture, the C++ classes to generate, and — importantly — what Claude Code should build vs. what the human must do in the Unreal Editor.

## 0. Scope & guardrails (read first)

- **Target:** 1 core interaction system + 3 stalls. Ship 1 stall fully working before adding the others. One stall done cleanly beats three half-working ones.
- **Engine:** Unreal Engine 5.3+ (this repo is on 5.8). Start from the built-in VR Template.
- **Time budget:** ~1 weekend. Core system + ring toss = MVP. Bottle knockdown and hoop toss are stretch.
- **Platform:** PC VR (SteamVR / Quest Link / PICO). Standalone is a stretch goal only.

### What Claude Code CAN do
- Write all C++ classes (actors, components, game logic, scoring, events).
- Set up the module / build files (`.Build.cs`, module `.cpp/.h`, `.uproject` edits).
- Write README, code comments, and documentation.
- Refactor and add new stalls once the base class exists.

### What Claude Code CANNOT do (human tasks — do these in the Editor)
- Create the project from the VR Template / enable plugins.
- Edit or wire up Blueprints (binary `.uasset` files).
- Place actors in the level, assign static meshes, build lighting.
- Configure Enhanced Input mappings and motion-controller bindings.
- Test in the headset.

**Rule of thumb:** Claude Code writes the behavior; you assemble the scene and test.

## 2. Architecture overview

Component-based so every stall shares one grab/throw/score spine and only adds its own rules.

```
ACarnivalGameBase (Actor)        <- abstract stall; owns score, state, reset
  |-- UCarnivalScoreComponent    <- tracks points, broadcasts score changes
  |-- AScoreZone (Actor)         <- trigger volume; detects a scoring event
  |-- AProjectileRack (Actor)    <- spawns/refills throwable objects
AGrabbableProp (Actor)           <- throwable (ring, ball); physics-enabled
UGraspInteractionComponent       <- attach/detach from motion controller + haptics
ACarnivalGameManager (Actor)     <- session-wide ticket/score total across stalls
```

Concrete stalls extend `ACarnivalGameBase`: `ARingTossGame`, `ABottleKnockdownGame`, `AHoopTossGame`.

## 3. Class specifications

Build order = the order listed.

### 3.1 UGraspInteractionComponent : UActorComponent
Bridges the VR template's grab to our props and adds haptics.
- `TryGrab(UMotionControllerComponent*)` — attach owner to controller, stop physics sim, fire `OnGrabbed`.
- `Release(FVector ControllerVelocity, FVector AngularVelocity)` — detach, re-enable physics, apply controller velocity so throws feel real.
- `TriggerHaptic(float Intensity, float Duration)` — haptic pulse on grab/impact.
- Events: `OnGrabbed`, `OnReleased`.
- Throw feel = transferring controller linear+angular velocity on release. `ThrowLinearMultiplier` / `ThrowAngularMultiplier` are tunable.

### 3.2 AGrabbableProp : AActor
- Static mesh + simulate physics.
- Owns a `UGraspInteractionComponent`.
- `ResetToSpawn()` — return to rack transform, zero velocity.
- `PropTag` so score zones can filter (only rings score on pegs).

### 3.3 UCarnivalScoreComponent : UActorComponent
- `AddScore(int32)`, `ResetScore()`, `GetScore()`.
- `OnScoreChanged(int32)` event — world-space UI binds here.

### 3.4 AScoreZone : AActor
- Box trigger volume.
- On overlap, validate the prop's tag and that it's moving (optionally that it settled, for ring-on-peg), then broadcast `OnScored(Zone, Points, ScoringActor)`.
- `PointsValue`, `RequiredPropTag`, `bRequireSettle`.

### 3.5 AProjectileRack : AActor
- Holds N spawn transforms; spawns props on begin play.
- `Refill()` — respawn consumed props.

### 3.6 ACarnivalGameBase : AActor (abstract)
- Owns `UCarnivalScoreComponent`, references its `AScoreZone`(s) and `AProjectileRack`.
- `StartGame()`, `ResetGame()`, `EndGame()`. State enum: Idle / Active / Complete.
- Binds each `AScoreZone::OnScored` → `ScoreComponent::AddScore`.
- Virtual `OnScored(...)` so subclasses add special rules.

### 3.7 Concrete stalls
- **ARingTossGame** — pegs = ScoreZones with `bRequireSettle=true`; ring must rest around a peg. Points scale with peg difficulty (per-zone `PointsValue`).
- **ABottleKnockdownGame** — physics bottles; score when a bottle falls below a height. Ball is the prop.
- **AHoopTossGame** — a ScoreZone under the hoop scores only when the ball passes downward through it (velocity check avoids scoring on upward passes).

### 3.8 ACarnivalGameManager : AActor
- Subscribes to every stall's score component; maintains a running "tickets" total.
- Optional win condition / session summary.

## 4. Milestones (test in headset after each)

| # | Milestone | Definition of done |
|---|-----------|--------------------|
| M0 | Project + C++ module builds | VR template runs in headset, C++ module compiles |
| M1 | Grab & throw | Grab a prop, throw it, physics + haptics feel right |
| M2 | One stall scores | Ring toss: land a ring on a peg → score UI increments |
| M3 | Reset works | Reset button/overlap restores props + zeroes score |
| M4 | Second stall | Bottle knockdown reuses the base with only its own rule |
| M5 | Polish | World-space score panels, audio cue, third stall if time |

**MVP = M0–M3.** Everything after is stretch. Commit at each milestone.

## 5. Human/editor tasks per milestone
- Place the rack, stalls, and score zones; assign meshes.
- Wire Enhanced Input: map grab/trigger to `UGraspInteractionComponent::TryGrab/Release`.
- Attach a world-space Widget showing score (bind to `OnScoreChanged`).
- Build lighting, set collision presets, tune mass/velocity multipliers by feel.
- Test in the headset every milestone.
