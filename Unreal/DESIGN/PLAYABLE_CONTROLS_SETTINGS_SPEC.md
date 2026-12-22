# JUICE JOINT CITY — First Playable Controls & Settings Specification

**Status:** First native C++ UMG shell committed to `ue5-foundation`. It has not yet been compiled or exercised in Unreal Editor or on a phone.

## Goal

The same character should feel natural on keyboard/mouse, Xbox/PlayStation-style gamepad, Android touch, and a browser Pixel Streaming session. Settings must remain reachable regardless of active input device.

## Input abstraction

Do not write gameplay logic against a physical controller brand. Define semantic actions and map devices to them:

- Move, Look, Jump, Sprint, Interact
- OpenMap, OpenPause, OpenSocialWheel, OpenEmoteWheel, OpenChat
- Confirm, Cancel, NavigateUI
- VehicleSteer, VehicleThrottle, VehicleBrake, VehicleExit (reserved for vehicle slice)

Maintain active-input state (KeyboardMouse, Gamepad, Touch). Update action glyphs when a different device is used, but do not steal UI focus or close menus during device switching.

## First-pass mappings

| Action | Keyboard/mouse | Gamepad |
|---|---|---|
| Move | WASD | Left stick |
| Look | Mouse | Right stick |
| Jump | Space | South face button |
| Sprint | Left Shift | Left stick click |
| Interact | E | West face button |
| Open map | M (planned) | View/Back (planned) |
| Pause/settings | Esc | Menu/Start |
| Social wheel | Q (planned) | Left shoulder (planned) |
| Emote wheel | G (planned) | North face button (planned) |
| Chat | Enter (planned) | Contextual UI; optional hold-to-talk later |

## Implemented first UI slice

- A custom `AJJCityPlayerController` is assigned by `JJCityGameMode`.
- A native C++ `UJJSettingsWidget` is created for the local player.
- A small on-screen MENU button remains available for touch users and mouse users.
- The panel is responsive to viewport size and its content scrolls on short/narrow screens.
- The panel lists current keyboard/mouse, gamepad and touch controls, and has a working Resume action. Its first control receives focus when opened so a gamepad can navigate the vertical control stack.
- A small live HUD indicator switches between Keyboard + Mouse, Gamepad and Touch when Unreal receives key, axis or touch events; the controller checks active finger state so virtual joystick axes are not mistaken for a physical Bluetooth gamepad. The on-screen MENU chip and contextual touch actions appear only while Touch is the active input mode.
- A look-sensitivity slider (0.5×–2.0×) and vertical-look inversion checkbox apply immediately and save to a local Unreal SaveGame slot.
- Escape and the gamepad Menu/Start key toggle the panel.
- Gamepad sprint is now mapped to left-stick click.
- The project continues to use Unreal's default virtual joystick touch interface as a starter layer.
- Contextual Jump, Interact and hold-to-Sprint buttons appear after touch input is detected and hide again when keyboard/mouse or gamepad input takes over.

## Not implemented yet

- Automatic action-glyph swapping and per-action prompt replacement. The first live device label is implemented, but has not been device-tested.
- Full settings suite, remapping and preference categories. Camera sensitivity and vertical inversion are the only implemented persistent settings so far.
- Editable touch-button positioning, custom thumb zones, safe-area editor and opacity/size controls. The first three contextual action buttons are implemented, but their placement and device behavior are not yet device-tested.
- Map, social wheel, emote wheel, chat and vehicle control actions.
- Browser gamepad detection and Pixel Streaming frontend handoff.
- End-to-end controller pairing and device/browser testing.

## Mobile touch layout target

**Default on-foot layout**
- Left virtual stick in bottom-left thumb zone.
- Right-side camera drag area.
- Three large action buttons on lower-right: Interact, Jump, Sprint.
- Map, social wheel, emotes and chat live in compact collapsible controls near upper/side edges.
- Hide controls unavailable in the current state.

**Contextual variants**
- On foot: movement, camera, interact, jump, sprint.
- Inside building: interact, camera, social/emote, map; movement stick remains.
- Driving: steering, throttle, brake/reverse, handbrake, exit; hide on-foot jump/interact.
- UI-only: touch targets and scrolling; hide gameplay buttons.

Touch layouts must respect notches, rounded corners, Android gesture areas and safe-area insets. Players can choose Clean / Standard / Expanded presets, edit positions and sizes, adjust opacity, and reset.

## Settings information architecture target

- Controls: device, presets, rebinding, sensitivity, inversion, dead zones, vibration, hold/toggle.
- Touch HUD: preset, edit layout, size, opacity, safe area, reset.
- Camera: sensitivity, distance, smoothing, invert Y.
- Gameplay: interaction hold duration, contextual prompts, auto-run.
- Audio: master/music/effects/ambience/voice.
- Graphics & streaming: resolution preference, frame target, data saver, connection diagnostics.
- Accessibility: subtitles, subtitle size/background, color-vision presets, UI scale, reduced camera shake, alternative hold/toggle.
- Privacy: chat/voice/friend/presence controls.

Persist preferences locally first for the prototype; account/cloud sync is a later service feature. Never store account credentials in client preferences.

## Controller pairing and browser handoff

Bluetooth pairing is an OS-level task. In the web client:
1. Show “Connect a controller in your device's Bluetooth settings.”
2. Explain controller-specific pairing steps via a help panel.
3. Detect `gamepadconnected` / `gamepaddisconnected` in the browser frontend.
4. Confirm the Pixel Streaming frontend's Gamepad Input is enabled.
5. Forward input to Unreal and show the detected device name where available.
6. If detection fails, keep touch and keyboard/mouse usable and provide a reconnect hint.

Do not claim controller support until a real end-to-end test passes on the named device/browser/controller combination.

## Acceptance criteria

- Keyboard and gamepad can both move/look/jump/sprint/interact.
- Player can open and close pause/settings with keyboard, gamepad and touch.
- Active input indicator changes for keyboard/mouse, gamepad and touch events.
- The panel fits and remains scrollable on portrait and landscape viewports.
- Input prompts change when the active device changes.
- Touch layout has safe margins and no overlapping action targets on supported phone aspect ratios.
- Touch HUD is contextual: no irrelevant controls on foot, in interiors, or in vehicles.
- Settings persist after restart.
- Bluetooth gamepad test passes from Android pairing through browser/Pixel Streaming into Unreal.
- Disconnect/reconnect does not trap the player or strand focus.
- No input path is marked complete without a recorded device/browser/editor test.

## Build order

1. Compile and validate the current C++ menu/player controller and local settings in Unreal 5.6.
2. Add input-device tracking and action glyph layer.
3. Expand saved controls/camera/audio/accessibility preferences and remapping.
4. Build touch HUD presets, contextual states and safe-area editor.
5. Add browser controller detection and Pixel Streaming handoff.
6. Test Xbox and DualSense on Android and desktop; document results.
