# Ring Toss scene builder (GDD M2). Run inside the UE editor with a level open:
#   Tools -> Execute Python Script...  (or paste in the Output Log Python console)
#
# Spawns and wires the ring-toss stall entirely from our C++ classes:
#   3 peg AScoreZones (settle-scoring, "Ring" tag, rising point values)
#   3 grabbable rings (AGrabbableProp) with a placeholder mesh + "Ring" tag
#   1 ARingTossGame that owns the zones
#
# Meshes are engine primitives as PLACEHOLDERS. Swap them for real ring/peg
# meshes in the editor afterwards (a solid cylinder can't actually ring a peg).
# Grab INPUT is still Blueprint/Enhanced Input work (call Grasp.TryGrab/Release)
# per GDD section 5 — this script only builds the scene, not the input bindings.
#
# Idempotent-ish: re-running spawns another set. Delete the old actors first if
# you re-run.

import unreal

# ---- tunables (Unreal units = cm; run in a level that has a floor at Z~0) ----
PEGS = [  # (x, y, z, points)
    (300.0, -70.0, 20.0, 100),
    (300.0,   0.0, 20.0, 200),
    (300.0,  70.0, 20.0, 300),
]
RINGS = [  # (x, y, z)
    (60.0, -30.0, 90.0),
    (60.0,   0.0, 90.0),
    (60.0,  30.0, 90.0),
]
PLACEHOLDER_MESH = "/Engine/BasicShapes/Cylinder"  # TODO: swap ring + peg meshes


def _mesh(path):
    m = unreal.load_asset(path)
    if m is None:
        raise RuntimeError("Could not load mesh: %s" % path)
    return m


def _spawn(actor_subsystem, cls, x, y, z):
    return actor_subsystem.spawn_actor_from_class(
        cls, unreal.Vector(x, y, z), unreal.Rotator(0.0, 0.0, 0.0)
    )


def build():
    eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    cyl = _mesh(PLACEHOLDER_MESH)

    # --- pegs: visible cylinder + a co-located settle-scoring ScoreZone ---
    zones = []
    for (x, y, z, points) in PEGS:
        # visible peg (static, non-physics) — thin and tall
        peg = _spawn(eas, unreal.StaticMeshActor, x, y, z)
        peg.set_actor_label("RingToss_Peg_%d" % points)
        smc = peg.get_editor_property("static_mesh_component")
        smc.set_editor_property("mobility", unreal.ComponentMobility.STATIC)
        smc.set_static_mesh(cyl)
        peg.set_actor_scale3d(unreal.Vector(0.12, 0.12, 0.5))

        # scoring trigger sitting around the top of the peg
        zone = _spawn(eas, unreal.ScoreZone, x, y, z + 25.0)
        zone.set_actor_label("RingToss_Zone_%d" % points)
        zone.set_editor_property("points_value", points)
        zone.set_editor_property("required_prop_tag", "Ring")
        zone.set_editor_property("require_settle", True)  # bRequireSettle
        zones.append(zone)

    # --- rings: physics-enabled grabbable props tagged "Ring" ---
    for (x, y, z) in RINGS:
        ring = _spawn(eas, unreal.GrabbableProp, x, y, z)
        ring.set_actor_label("RingToss_Ring")
        ring.set_editor_property("prop_tag", "Ring")
        mesh_comp = ring.get_editor_property("mesh")  # UStaticMeshComponent Mesh
        mesh_comp.set_static_mesh(cyl)  # TODO: real ring/torus mesh with a hole
        ring.set_actor_scale3d(unreal.Vector(0.35, 0.35, 0.1))

    # --- the stall: owns the zones (auto-starts on BeginPlay) ---
    game = _spawn(eas, unreal.RingTossGame, 300.0, 0.0, 0.0)
    game.set_actor_label("RingTossGame")
    game.set_editor_property("score_zones", zones)

    unreal.log("RingToss built: %d pegs/zones, %d rings, 1 stall. "
               "Swap placeholder meshes and wire grab input next."
               % (len(zones), len(RINGS)))


build()
