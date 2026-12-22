# First playable walkaround slice

This is the first **testable Unreal Editor map setup**, not a packaged game or a finished city.

## What it creates

- A saved level at `/Game/JuiceJoint/Maps/L_JuiceJoint_Walkaround`
- The existing coastal district blockout generator
- A PlayerStart near the hotel/promenade approach
- Basic sun, sky light, sky atmosphere and fog
- The project's C++ GameMode so the third-person character and custom player controller spawn

The current district generator is intentionally a graybox. It gives us a walkable spatial test, not final art.

## Requirements

- Windows with Unreal Engine **5.6** matching the current `.uproject` EngineAssociation
- Visual Studio 2022 with the Game development with C++ workload
- The project C++ code must compile successfully before the generator class can be loaded
- Enable the Python Editor Script Plugin if the editor asks for it

> Important: the current Pixel Streaming infrastructure support matrix lists UE 5.6 as end-of-life. This first local walkaround test deliberately does not change the project's engine version or claim browser streaming is ready. We will validate the engine/streaming version separately before deployment.

## Create the map

1. Clone or download the `ue5-foundation` branch.
2. Open `Unreal/JuiceJointCity.uproject` in Unreal Editor and allow it to build/compile the C++ module.
3. In the editor, enable **Python Editor Script Plugin** if needed, then restart.
4. Choose **Tools → Execute Python Script**.
5. Select `Unreal/Tools/create_walkaround_map.py` from this repository.
6. Wait for the Output Log message `JUICE JOINT CITY WALKAROUND MAP CREATED`.
7. The new map is saved in the Content Browser under `JuiceJoint/Maps`. Open it and press **Play**.

If the editor reports that the generator class cannot be found, the C++ module did not compile or load; resolve that before rerunning the script.

## Controls

| Action | Keyboard / mouse | Gamepad |
|---|---|---|
| Move | WASD | Left stick |
| Look | Mouse | Right stick |
| Jump | Space | South face button |
| Sprint | Left Shift | Left stick click |
| Interact | E | West face button |
| Settings | Escape | Menu/Start |

A persistent on-screen MENU button also opens the settings panel for touch users. The panel has a Resume action, lists first-pass controls, and exposes a live look-sensitivity slider plus invert-Y toggle. A small HUD indicator is intended to show the most recently used input device. Those two camera preferences are saved locally. The default Unreal virtual joystick interface remains enabled. After a touch event, contextual INTERACT and hold-to-SPRINT buttons appear; they hide when keyboard/mouse or gamepad input takes over. The panel and input bindings are new C++ code and still require a real Unreal Editor compile/play test.

## Acceptance checklist

- [ ] Project opens and C++ module compiles in the selected Unreal version
- [ ] Python script creates and saves the map
- [ ] Play spawns the JJCityCharacter and custom player controller at the promenade start
- [ ] Character can walk, turn, jump and sprint without falling through the ground
- [ ] Hotel, boardwalk, plaza, market and residential blockout are visible
- [ ] Escape, gamepad Menu and on-screen MENU open settings; Resume closes it
- [ ] Camera sensitivity and invert-Y controls change the camera and persist after restarting
- [ ] Input indicator switches between keyboard/mouse, gamepad and touch when each is used
- [ ] Touch reveals Jump, Interact and hold-to-Sprint buttons; switching to keyboard/gamepad hides them
- [ ] No fatal errors in Output Log

## Known limitations

- No authored `.umap` is checked into this branch yet; the script creates it inside the local Unreal project.
- No final environment art, collision polish, building interiors, vehicles, NPCs, activity stations, multiplayer server, persistence or Pixel Streaming deployment yet.
- The generator creates primitive placeholder geometry and may need collision/lighting adjustments after the first Editor run.
- Settings currently include only persistent camera sensitivity and invert-Y; full remapping, other preference categories and editable/repositionable touch HUD are not implemented.
- Do not merge this branch into `main`; the live Three.js site remains untouched.
