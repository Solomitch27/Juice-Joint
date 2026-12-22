# JUICE JOINT CITY — Controls & Audio Rehearsal Standard

This is the rehearsal checklist for the first invited test. A control or audio feature is not "done" because its code exists or a static check passes; it is done only after the relevant device and multiplayer test is recorded.

## Current implementation snapshot

Implemented in source:
- Third-person keyboard/mouse movement, camera, jump, sprint and interact.
- Gamepad movement/look, jump, sprint, interact and menu bindings.
- Touch virtual joysticks plus touch Jump, Interact and hold-to-Sprint actions.
- Input-device detection and a settings overlay with look sensitivity and invert-Y preferences.
- Local SaveGame persistence for the current camera preferences.
- Voice/chat channel data types and saved privacy preferences (voice disabled and mic muted by default).

Not yet implemented or proven:
- Unreal Editor compilation and packaged builds.
- Actual Android, iOS, Windows, console, or Bluetooth-controller play tests.
- Enhanced Input action assets, full runtime key/button remapping, editable touch HUD, per-device sensitivity/dead-zone tuning, aim assist, vibration/haptics, and accessibility presets.
- Voice provider login, authenticated channel membership, text transport, moderation service, browser microphone bridge, or end-to-end voice playback.
- A committed authored map or hosted multiplayer test server.

A recent safety correction makes opening the settings overlay release held jump/sprint and hide touch gameplay buttons while the overlay is open. Touch menu access remains available. This is source-level only until compiled and tested.

## Control design principles

1. **One action, consistent intent:** interact, jump, sprint, menu and camera should behave consistently across devices.
2. **No stuck inputs:** opening a menu, losing focus, changing input device, disconnecting a controller, or releasing a touch must not leave sprint/jump held.
3. **No accidental gameplay behind menus:** settings/chat overlays suppress movement and camera input.
4. **Device-aware UI:** show touch controls only on touch input; detect gamepad/keyboard activity and show the correct prompt set.
5. **Comfort before speed:** expose sensitivity and invert-Y; add dead-zone and per-device tuning before public test if the target hardware needs it.
6. **No fake control options:** don't display remapping, vibration, aim assist, or touch-layout editing as available until each has a real implementation.

## Control test matrix

### Keyboard + mouse
- WASD movement in all directions; diagonal speed is not faster than straight movement.
- Mouse camera horizontal/vertical, invert-Y, sensitivity minimum/default/maximum.
- Jump tap and hold; sprint press/release; interact once per press.
- Escape opens settings; Escape or Resume closes; no movement/look while overlay is open.
- Alt-tab/browser focus loss and return: no stuck sprint/jump; input resumes cleanly.
- Rapid device switching between mouse and gamepad updates the prompt without duplicate actions.

### Gamepad
Test at minimum one Xbox-layout controller and one PlayStation-layout controller; test Bluetooth on Android separately from USB/PC.
- Left stick movement and right stick camera; verify correct axes/signs and no drift at rest.
- Verify analog movement strength, diagonal normalization, and a practical dead zone.
- A/Cross jump; X/Square interact; left-stick click sprint; Menu opens settings.
- Disconnect/reconnect while moving, sprinting, in a menu, and during an activity.
- Verify button labels match the detected layout; do not hard-code a PlayStation glyph for an Xbox controller or vice versa.
- Verify no phantom inputs when the controller is paired but not active.
- Test browser/Pixel Streaming forwarding separately; OS pairing alone does not prove game input works.

### Touch / mobile
Test Android phone portrait and landscape, Android tablet, and iPhone/iPad if supported by the chosen stream client.
- Left virtual stick movement and right virtual stick camera do not fight each other.
- Buttons have comfortable hit areas, respect device safe areas, and do not cover the activity/interact target.
- Sprint is hold-to-sprint and always releases on finger-up, focus loss, menu open, or input-device transition.
- Jump does not remain held after finger-up or overlay open.
- Interact is one-shot; moving a finger off the button does not trigger repeated interactions.
- Two-thumb movement/look plus a third finger for Jump/Interact is tested.
- Touch HUD is hidden while settings are open and returns after resume.
- Rotation, browser chrome changes, viewport resize, tab background/foreground, and network reconnect do not strand controls.
- Test with on-screen keyboard open and with browser audio permission prompts.

### Settings and accessibility
- Preferences persist across relaunch and fail safely if the save slot is missing/corrupt.
- Settings panel is usable with mouse, touch and controller focus navigation.
- Slider values have readable labels and do not cause visible gameplay hitching while adjusted.
- Text size/contrast, colorblind-safe status indicators, subtitles, reduced motion, and remapping are explicit follow-up gates before broad public access.

## Audio / communications design

Use separate, explicit scopes:
- **Nearby voice:** positional 3D voice, distance falloff, occlusion only if performant and reliable.
- **Party voice/text:** persistent private group across city travel.
- **Team voice/text:** scoped to the current activity/match; never leaks to other teams.
- **Local text:** nearby/local event channel with server rate limits and moderation.
- **Direct messages:** private, reportable and blockable; do not enable direct voice calls in the first test unless abuse controls are ready.

Default behavior:
- Voice off until the player opts in.
- Microphone muted on first entry.
- Push-to-talk as default; voice activation optional; open mic requires explicit opt-in.
- Separate input/output volume, per-player mute, block, deafen, and visible channel selection.
- Deafen means no incoming voice; mic mute means no outgoing voice. They must not be conflated.
- No raw voice recording by default.
- Text/voice membership and channel permissions are server-owned, with authenticated identity and instance isolation.

### Pixel Streaming audio path that must be proven

For browser-hosted Unreal clients, test the complete path—not just local mic loopback:

1. Browser requests microphone permission over HTTPS.
2. The authenticated streaming peer is mapped to the correct player identity by trusted backend logic.
3. A custom audio capture/sink bridge forwards microphone frames into the selected voice provider.
4. Provider routes only to authorized Nearby/Party/Team recipients.
5. Recipient audio is mixed/routed into the correct Unreal streaming session and heard by the correct browser.
6. Muting, deafen, leave/rejoin, disconnect, reconnect, and cross-instance boundaries take effect immediately.

The Pixel Streaming audio component's ability to play browser mic audio inside Unreal is not, by itself, multiplayer voice chat. Do not call voice functional until a second independent client can hear the first through the provider and all isolation/mute tests pass.

## Audio acceptance tests

- Two clients in the same nearby space can hear each other; walking away produces a smooth, predictable fade.
- Two clients in different city instances cannot hear each other through Nearby.
- Party voice persists when party members travel between permitted activities/areas.
- Team voice reaches only the correct team and ends when the activity session ends.
- Mic mute, per-player mute, block, deafen, PTT release, voice activation, and open-mic opt-in work.
- Mic permission denied, device missing, browser tab backgrounded, and network interruption produce clear UI state and safe mute behavior.
- Android Firefox and Chrome are tested over HTTPS; desktop browsers tested separately.
- Bluetooth headset input/output selection and echo cancellation are tested on actual devices.
- No feedback loop, double monitoring, excessive echo, clipped speech, or one-way audio.
- Measure end-to-end voice latency, jitter, packet loss, reconnect time, and CPU/bandwidth at 2, 8, 16, and 32 simultaneous voice participants before increasing room size.
- Run moderation drills: report, block, mute, remove from channel, and prevent rejoin where policy requires.

## Rehearsal order and release gates

1. Compile and launch the Unreal project in the selected engine version.
2. Run single-player keyboard/mouse smoke tests.
3. Run gamepad tests, then Android touch tests.
4. Run two independent clients in one session; verify movement, identity, activity start/finish, disconnect and rejoin.
5. Select and integrate the voice provider only after a small proof-of-concept confirms custom browser audio injection and routing.
6. Run two-client voice path tests, then channel isolation/moderation tests.
7. Run 4–8 human testers with a host; only then expand.
8. Record results, device/OS/browser/engine versions, defects, severity, owner, and retest evidence.

## GO / NO-GO

**GO** only when the target test devices pass their complete control paths, no held input sticks after focus/device transitions, two independent clients can interact, and audio is either fully proven end-to-end or clearly disabled with no misleading UI. If voice is not ready, the test may proceed with working text chat and a clearly stated voice-disabled status; do not advertise voice as available.

The project currently has not passed an Unreal compile or any physical-device rehearsal. This standard defines what must be verified before the first invited test.
