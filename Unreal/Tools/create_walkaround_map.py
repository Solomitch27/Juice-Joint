"""Create and save the first JUICE JOINT CITY walkaround test map.

Run inside Unreal Editor with the project's C++ modules compiled:
Tools > Execute Python Script > select this file.
"""
import unreal

MAP_PATH = "/Game/JuiceJoint/Maps/L_JuiceJoint_Walkaround"

def spawn(cls, location=(0.0, 0.0, 0.0), rotation=(0.0, 0.0, 0.0), label=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        cls, unreal.Vector(*location), unreal.Rotator(*rotation))
    if actor and label:
        actor.set_actor_label(label)
    return actor

# Ensure the destination content folders exist.
unreal.EditorAssetLibrary.make_directory("/Game/JuiceJoint")
unreal.EditorAssetLibrary.make_directory("/Game/JuiceJoint/Maps")

if unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
    unreal.log_warning("Replacing existing walkaround test map: " + MAP_PATH)

if not unreal.EditorLevelLibrary.new_level(MAP_PATH):
    raise RuntimeError("Could not create level at " + MAP_PATH)

# The runtime generator lays out the beach, boardwalk, hotel, plaza,
# entertainment hall, market, residential blocks and mountain backdrop.
generator_class = unreal.load_class(None, "/Script/JuiceJointCity.JJCityBlockoutGenerator")
if not generator_class:
    raise RuntimeError("JJCityBlockoutGenerator class not found. Compile the C++ project first.")
generator = spawn(generator_class, label="JJ_Coastal_District_Generator")
if not generator:
    raise RuntimeError("Could not place city blockout generator.")

# Spawn on the promenade near the hotel approach, with safe clearance.
start = spawn(unreal.PlayerStart, (1250.0, -180.0, 180.0), (0.0, 90.0, 0.0), "JJ_Player_Start")
if not start:
    raise RuntimeError("Could not place PlayerStart.")

# Basic daylight so the first test map is visible without manual setup.
sun = spawn(unreal.DirectionalLight, (-1200.0, 0.0, 1800.0), (-35.0, -35.0, 0.0), "JJ_Sun")
if sun:
    light_component = sun.get_component_by_class(unreal.DirectionalLightComponent)
    if light_component:
        light_component.set_editor_property("intensity", 8.0)
        light_component.set_editor_property("mobility", unreal.ComponentMobility.MOVABLE)

sky = spawn(unreal.SkyLight, (0.0, 0.0, 500.0), label="JJ_Sky_Light")
if sky:
    sky_component = sky.get_component_by_class(unreal.SkyLightComponent)
    if sky_component:
        sky_component.set_editor_property("mobility", unreal.ComponentMobility.MOVABLE)
        sky_component.set_editor_property("real_time_capture", True)

spawn(unreal.SkyAtmosphere, label="JJ_Sky_Atmosphere")
spawn(unreal.ExponentialHeightFog, label="JJ_Atmospheric_Fog")

# Assign the project's C++ GameMode to this map.
world = unreal.EditorLevelLibrary.get_editor_world()
world_settings = world.get_world_settings()
game_mode_class = unreal.load_class(None, "/Script/JuiceJointCity.JJCityGameMode")
if game_mode_class:
    world_settings.set_editor_property("default_game_mode", game_mode_class)
else:
    unreal.log_warning("JJCityGameMode class unavailable; project default GameMode will be used.")

if not unreal.EditorLevelLibrary.save_current_level():
    raise RuntimeError("Map was created but could not be saved.")

unreal.log("JUICE JOINT CITY WALKAROUND MAP CREATED: " + MAP_PATH)
unreal.log("Press Play. WASD move, mouse look, Space jump, Left Shift sprint.")
