# VR Physics Carnival

A physics-based VR carnival built on Unreal Engine 5.8's VR Template. Grab and
throw props at carnival stalls with motion controllers — ring toss, bottle
knockdown, hoop toss — each sharing one grab/throw/score spine.

See [`Docs/GDD.md`](Docs/GDD.md) for the full design and [`CLAUDE.md`](CLAUDE.md)
for the build brief.

## Architecture

A component-based core decouples per-stall logic from the shared mechanics:

- `UGraspInteractionComponent` — grab/release + velocity-transfer throw + haptics
- `AGrabbableProp` — physics-enabled throwable (ring, ball), tagged for filtering
- `UCarnivalScoreComponent` — per-stall score, broadcasts changes to UI
- `AScoreZone` — trigger volume; scores on valid prop (with optional settle check)
- `AProjectileRack` — spawns/refills throwables
- `ACarnivalGameBase` — abstract stall; wires zones to score, handles reset/state
- `ARingTossGame` / `ABottleKnockdownGame` / `AHoopTossGame` — concrete stalls
- `ACarnivalGameManager` — running ticket total across all stalls

New stall = subclass `ACarnivalGameBase` and override `OnScored` — only the rule,
no plumbing.

## Building

C++ source is complete; the scene is not. This is the split the GDD mandates:
Claude Code wrote the behavior, **you assemble and test in the editor.**

1. Open `PhysicsCarnival.uproject` (right-click → Generate Visual Studio project
   files first if needed), or build the `PhysicsCarnivalEditor` target from your IDE.
2. In the editor, do the wiring listed below, then PIE / headset test.

### Editor wiring (per the GDD, Section 5)

- **Grab input:** In your VR pawn, on grab/trigger, find the overlapped
  `AGrabbableProp`'s `Grasp` component and call `TryGrab(Controller)`; on
  release call `Release(ControllerVelocity, AngularVelocity)` using the motion
  controller's linear + angular velocity.
- **Props:** Make a `BP_Ring` (etc.) child of `AGrabbableProp`, assign a static
  mesh, set `PropTag` (e.g. `Ring`), tune mass/damping.
- **Score zones:** Place `AScoreZone` actors (pegs). Set `PointsValue`,
  `RequiredPropTag = Ring`, `bRequireSettle = true` for ring toss.
- **Rack:** Place `AProjectileRack`, set `PropClass` and `SpawnTransforms`.
- **Stall:** Place `ARingTossGame`, assign its `ScoreZones` array + `Rack`.
- **UI:** World-space Widget bound to `UCarnivalScoreComponent::OnScoreChanged`.

## Milestones

MVP = M0–M3 (module builds → grab & throw → one stall scores → reset works).
Bottle knockdown, hoop toss, and the game manager are stretch. See the GDD.
