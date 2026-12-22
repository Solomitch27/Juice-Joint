# JUICE JOINT CITY — First Playable Controls & Settings Specification

**Status:** Design/implementation target for the first playable slice. This is not yet a shipped or tested UI.

## Goal

The same character should feel natural on keyboard/mouse, Xbox/PlayStation-style gamepad, Android touch, and a browser Pixel Streaming session. The game must explain controls contextually and keep settings reachable regardless of active input device.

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
| Open map | M | View/Back |
| Pause/settings | Esc | Menu/Start |
| Social wheel | Q | Left shoulder |
| Emote wheel | G | North face button |
| Chat | Enter | Contextual UI; optional hold-to-talk later |

Use prompts from the semantic action map. Never hardcode a glyph into an interaction prompt.

## Mobile touch layout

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

## Settings information architecture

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
3. Detect gamepadconnected / gamepaddisconnected in the browser frontend.
4. Confirm the Pixel Streaming frontend's Gamepad Input is enabled.
5. Forward input to Unreal and show the detected device name where available.
6. If detection fails, keep touch and keyboard/mouse usable and provide a reconnect hint.

Do not claim controller support until a real end-to-end test passes on the named device/browser/controller combination.

## Acceptance criteria

- Keyboard and gamepad can both move/look/jump/sprint/interact.
- Player can open and navigate pause/settings with the active device.
- Input prompts change when the active device changes.
- Touch layout has safe margins and no overlapping action targets on supported phone aspect ratios.
- Touch HUD is contextual: no irrelevant controls on foot, in interiors, or in vehicles.
- Settings persist after restart.
- Bluetooth gamepad test passes from Android pairing through browser/Pixel Streaming into Unreal.
- Disconnect/reconnect does not trap the player or strand focus.
- A settings menu can still be operated with touch when the controller is connected.
- No input path is marked complete without a recorded device/browser/editor test.

## Implementation status snapshot

Existing: legacy input axes/actions for keyboard/gamepad; default Unreal virtual joystick touch interface; third-person character movement and sprint.

Missing: input-device tracking/glyph layer, action mapping/rebind UI, settings persistence, UMG pause/settings panels, editable/contextual mobile HUD, Pixel Streaming frontend integration test, real device compatibility matrix.

## Build order

1. Validate current movement bindings in PIE.
2. Add action prompt/input-device layer.
3. Build pause/settings UMG shell.
4. Implement persisted controls/camera/audio/accessibility preferences.
5. Build touch HUD and safe-area editor.
6. Add browser controller detection and Pixel Streaming handoff.
7. Test Xbox and DualSense on Android and desktop; document results.
