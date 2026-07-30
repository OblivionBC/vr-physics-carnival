# VR Physics Carnival

A room-scale VR carnival built in Unreal Engine 5.8. Grab and throw physics props at four
carnival stalls — ring toss, balloon dart, duck shoot, and whack-a-mole — each with its own
scoring, a timed round, and a grabbable bell to reset it.

<!-- Replace with a 15–20s capture of grabbing/throwing and a score ticking up. -->
![Gameplay demo](docs/demo.gif)

## Highlights

- **Four playable stalls** sharing one gameplay core, so a new stall is a small subclass rather than a rewrite.
- **Physics grab-and-throw** on OpenXR motion controllers (built and tested on Meta Quest via Link).
- **Timed rounds** with a world-space score panel showing time, current score, and session best.
- **Persistent high scores** per stall via `USaveGame`.
- **Tag-based scoring** — rings, darts, and projectiles all score through one code path.

## Tech

Unreal Engine 5.8 · C++ · OpenXR (Meta Quest) · Blueprint · Git

## Architecture

The design keeps per-stall rules out of the shared mechanics:

- `ACarnivalGameBase` — abstract stall. Owns the score component, wires its score zones, runs the
  timed round, and drives the panel. Exposes `OnScored` as a `BlueprintNativeEvent`, so a stall's
  rule can be overridden in C++ *or* Blueprint.
- `UCarnivalScoreComponent` — score, high score, and save/load; broadcasts changes to the UI.
- `AScoreZone` — trigger volume that scores a valid prop by **actor tag**; optional "settle" mode
  waits for a prop to come to rest (ring-on-peg).
- `APopTarget` (`: AScoreZone`) — a target with visuals that reacts on hit: vanish, flash-and-keep-going,
  or rise-from-a-hole (whack-a-mole).
- `AGrabbableProp` — a physics prop that registers its tag for scoring.

Concrete stalls: `ARingTossGame`, `ATargetGalleryGame` (balloon dart / duck shoot), `AWhackAMoleGame`,
plus `ABottleKnockdownGame` and `AHoopTossGame`.

Part of the level was assembled through a Model Context Protocol (MCP) editor-automation pipeline —
spawning and wiring actors programmatically rather than by hand.

## Building

1. Open `PhysicsCarnival.uproject` (it will prompt to build the `PhysicsCarnival` module).
2. Load `Content/XRFramework/Levels/L_XRTemplate`.
3. Play in **VR Preview** with an OpenXR headset connected, or standard Play-in-Editor to look around.

## Controls

- **Grip** — grab a prop or a reset bell.
- **Release** — throw; the prop keeps the controller's velocity.
- **Grab a bell** — resets that stall's score and restarts its round.

## Layout

- `Source/PhysicsCarnival/` — all gameplay C++.
- `Content/Carnival/` — prop and target Blueprints built on the C++ classes.
- `Docs/GDD.md` — the original design brief.
