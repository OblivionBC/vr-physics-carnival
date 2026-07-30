# Scene builder for the three new stalls (balloon dart, duck shoot, whack-a-mole).
# Run inside the UE editor with a level open:
#   Tools -> Execute Python Script...  (or: py "<path>/Scripts/build_minigames.py")
#
# Self-diagnosing: it verifies each C++ class is exposed to Python and logs the exact
# failing step. Watch the Output Log (Window -> Output Log) for [PhysicsCarnival] lines.
#
# Placeholder engine meshes; swap them after. Input is still template work:
#   balloon dart : darts are AGrabbableProps tagged "Dart" (grab + throw)
#   duck shoot   : tag the VR template projectile "Bullet" (shoot)
#   whack-a-mole : mallet is an AGrabbableProp tagged "Mallet" (grab + swing)

import traceback
import unreal

SPHERE = "/Engine/BasicShapes/Sphere"
TAG = "[PhysicsCarnival]"


def log(msg):
    unreal.log("%s %s" % (TAG, msg))


def fail(msg):
    unreal.log_error("%s %s" % (TAG, msg))


def get_class(name):
    """Return the exposed unreal.<name> class or None (with a clear log)."""
    cls = getattr(unreal, name, None)
    if cls is None:
        fail("Class 'unreal.%s' is NOT exposed to Python. Is the C++ module built and "
             "loaded? (the class must be a compiled UCLASS)" % name)
    return cls


def get_mesh(path):
    m = unreal.load_asset(path)
    if m is None:
        fail("Could not load mesh '%s'." % path)
    return m


def make_pop_target(eas, PopTargetCls, x, y, z, tag, points, mesh,
                    respawn=False, drift=0.0, scale=0.4, label="Target"):
    t = eas.spawn_actor_from_class(PopTargetCls, unreal.Vector(x, y, z), unreal.Rotator(0, 0, 0))
    if t is None:
        fail("spawn_actor_from_class returned None for %s at (%s,%s,%s)" % (label, x, y, z))
        return None
    t.set_actor_label(label)
    # Set each property defensively so a bad name names itself instead of aborting.
    for prop, value in (("required_prop_tag", tag), ("points_value", points),
                        ("respawn_after_hit", respawn), ("drift_amplitude", drift)):
        try:
            t.set_editor_property(prop, value)
        except Exception as e:
            fail("set_editor_property('%s') failed on %s: %s" % (prop, label, e))
    try:
        t.get_editor_property("mesh").set_static_mesh(mesh)
    except Exception as e:
        fail("assigning mesh to %s failed: %s" % (label, e))
    t.set_actor_scale3d(unreal.Vector(scale, scale, scale))
    return t


def set_prop(actor, prop, value):
    try:
        actor.set_editor_property(prop, value)
    except Exception as e:
        fail("set_editor_property('%s') failed on %s: %s" % (prop, actor.get_actor_label(), e))


def build():
    eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    if eas is None:
        return fail("EditorActorSubsystem unavailable (is this running in the editor?).")

    PopTargetCls = get_class("PopTarget")
    GalleryCls = get_class("TargetGalleryGame")
    MoleGameCls = get_class("WhackAMoleGame")
    mesh = get_mesh(SPHERE)
    if not all((PopTargetCls, GalleryCls, MoleGameCls, mesh)):
        return fail("Aborting: prerequisites missing (see errors above).")

    # balloon dart — respawning balloons popped by thrown darts
    balloons = [make_pop_target(eas, PopTargetCls, 300.0, y, 180.0, "Dart", 100, mesh,
                                respawn=True, scale=0.5, label="Balloon")
                for y in (-120.0, -60.0, 0.0, 60.0, 120.0)]
    g1 = eas.spawn_actor_from_class(GalleryCls, unreal.Vector(300, 0, 0), unreal.Rotator(0, 0, 0))
    g1.set_actor_label("BalloonDartGame")
    set_prop(g1, "score_zones", [b for b in balloons if b])

    # duck shoot — drifting ducks shot with the template pistol
    ducks = [make_pop_target(eas, PopTargetCls, 400.0, y, 120.0, "Bullet", 150, mesh,
                             drift=80.0, scale=0.4, label="Duck")
             for y in (-150.0, -50.0, 50.0, 150.0)]
    g2 = eas.spawn_actor_from_class(GalleryCls, unreal.Vector(400, 0, 0), unreal.Rotator(0, 0, 0))
    g2.set_actor_label("DuckShootGame")
    set_prop(g2, "score_zones", [d for d in ducks if d])

    # whack-a-mole — grid the game raises one at a time; whack with a "Mallet" prop
    moles = []
    for gx in (100.0, 160.0, 220.0):
        for gy in (-60.0, 0.0, 60.0):
            moles.append(make_pop_target(eas, PopTargetCls, gx, gy, 60.0, "Mallet", 50, mesh,
                                         scale=0.35, label="Mole"))
    g3 = eas.spawn_actor_from_class(MoleGameCls, unreal.Vector(160, 0, 0), unreal.Rotator(0, 0, 0))
    g3.set_actor_label("WhackAMoleGame")
    set_prop(g3, "moles", [m for m in moles if m])  # game registers these as ScoreZones

    log("Done: balloon dart, duck shoot, whack-a-mole. Swap placeholder meshes and wire input.")


try:
    build()
except Exception:
    fail("Unhandled error:\n" + traceback.format_exc())
