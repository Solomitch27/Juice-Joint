# JUICE JOINT CITY — Controls, HUD & Settings Benchmark

**Purpose:** Permanent, evidence-based comparison for the first playable slice. This is a design reference, not a claim that the referenced games are currently running in a live browser session.

## Reference gallery

### Fortnite Mobile — HUD presets and movable controls

![Fortnite mobile HUD layout comparison](https://cdn2.unrealengine.com/Fortnite%2Fblog%2Fgetting-started---fortnite-on-mobile%2F1-1920x1080-293b9c1c3f5ad88d3926bf4001308bbce45ac1d1.jpg)

![Fortnite mobile HUD layout tool](https://cdn2.unrealengine.com/Fortnite%2Fblog%2Fgetting-started---fortnite-on-mobile%2F5-494x807-62c62dca8690b41bfb9a9f5b69621c8b1d555179.jpg)

Epic's mobile guide documents selectable firing modes, draggable/resizable/addable/removable HUD buttons, multiple HUD presets, and three touch-interaction modes. The lesson for our city is to let players choose a clean minimal HUD or a more visible action-oriented HUD. [Official mobile guide](https://www.fortnite.com/news/getting-started---fortnite-for-mobile) · [Epic HUD customization support](https://www.epicgames.com/help/c-34254770/c-33726977/kyf-ymknny-tkhsys-shashh-ardh-almalwmat-ldy-fortnite-ala-aljhaz-almhmwl-a15581195)

### Call of Duty: Warzone Mobile — deep control configuration

[Official controls and customization walkthrough](https://www.callofduty.com/blog/2024/03/call-of-duty-warzone-mobile-complete-control-plus-customization-controller-options)

The official guide describes touchscreen, Backbone-style phone controller and Bluetooth controller input. It documents eight HUD/control presets, per-mode HUD editing for Battle Royale and Multiplayer, button size/visibility/position changes, weapon trigger behavior, automation options, and separate Gameplay, Interface and Sensitivity tabs. Borrow the progressive depth, not the combat HUD.

### Call of Duty: Mobile — explicit controller limitations

[Supported controller list](https://activision.helpshift.com/hc/en/3-cod-mobile/faq/86-what-kind-of-controllers-are-supported/) · [Controller setup](https://activision.helpshift.com/hc/en/3-cod-mobile/faq/87-how-do-i-pair-my-controller/) · [Where controllers work](https://activision.helpshift.com/hc/en/3-cod-mobile/faq/85-how-do-i-use-a-controller-to-play-call-of-duty-mobile/)

Activision's current help pages list Xbox One/Series, DualShock 4 (excluding first generation), DualSense and Backbone One as supported. Its support page says controller play is for Multiplayer and Battle Royale matches; phone-native touch is required for lobbies, settings and loadouts. Our settings must remain accessible even with a controller connected.

### ARC Raiders — accessibility and remapping

[Embark accessibility and button remapping support](https://id.embark.games/arc-raiders/support/faq/136-accessibility-and-button-remapping-1759328829)

Embark documents colorblind modes, remappable keyboard controls, subtitle visibility/size and subtitle background opacity. Settings are reached through a gear icon, with remapping under Settings > Controls. Accessibility belongs in the main settings architecture, not hidden as an afterthought.

### PUBG: BATTLEGROUNDS — consistent control language and radial communication

[Official Update 43.2 patch notes](https://pubg.com/en/news/11136) · [Official console control-scheme roadmap](https://pubg.com/en/news/10385?category=dev_notes) · [PUBG key settings support](https://support.pubg.com/hc/en-us/articles/115004198734-How-do-I-change-key-settings)

PUBG's official 2026 notes describe PUBG Standard, designed to reduce the learning curve, and Shooter Standard, designed to keep similar actions consistent across situations. The left hand owns movement/view and the right hand owns actions/attacks. Message radials and world markers show how contextual communication can reduce menu friction. Adapt this to emotes, social actions, navigation and quick communication.

### WARDOGS — large-scale team sandbox

[WARDOGS on Steam](https://store.steampowered.com/app/1867240/WARDOGS/)

The likely title meant by “War Dogs” is **WARDOGS**, developed by BULKHEAD and published by Team17. Its Steam page describes a 100-player, three-team tactical sandbox with vehicles, destruction, construction and player-driven team roles. It is Early Access; its public store page is not an authoritative full control-binding list. Use it as a reference for role/context complexity and large-scale team communication, not exact keybinds. There is also an older mobile flight-sim called War Dogs; that is a different game.

## Android Bluetooth controller pairing

Google's current Android help page documents this flow:

1. Put the controller into its own Bluetooth pairing mode (the exact button sequence depends on controller model).
2. On Android, open Settings → Connected devices → Pair new device.
3. Select the controller from the discovered-device list.
4. If Android exposes controller customization, open the paired device's Game Controller settings.

[Google Android controller setup](https://support.google.com/android/answer/17149243)

For PlayStation DualSense, Sony documents holding Create + PS until the light bar blinks, then selecting the controller in the phone's Bluetooth list. [Sony DualSense pairing guide](https://www.playstation.com/en-us/support/hardware/pair-dualsense-controller-bluetooth/)

**Product rule:** JUICE JOINT CITY must not pretend a website can pair Bluetooth hardware itself. The player pairs at the operating-system level. Our web client detects a connected controller and reports its state; it can show pairing instructions when none is detected.

## Browser + Pixel Streaming constraint

Epic documents keyboard, mouse, touch, gamepad/XR and custom HTML UI as Pixel Streaming input types. The Pixel Streaming Infrastructure frontend has a Gamepad Input setting. Browser Gamepad API detection varies by browser, OS and controller; the page receives controller state only after the browser recognizes the device and the user interacts with it.

- [Epic Pixel Streaming overview](https://dev.epicgames.com/documentation/unreal-engine/pixel-streaming-in-unreal-engine)
- [Epic Pixel Streaming settings panel](https://github.com/EpicGames/PixelStreamingInfrastructure/blob/master/Frontend/Docs/Settings%20Panel.md)
- [Epic Pixel Streaming input options](https://github.com/EpicGames/PixelStreamingInfrastructure/blob/master/Frontend/Docs/Customizing%20Player%20Input%20Options.md)
- [MDN Gamepad API](https://developer.mozilla.org/en-US/docs/Web/API/Gamepad_API)

Controller support is a three-part acceptance test: OS pairs it → browser/Pixel Streaming frontend detects and forwards it → Unreal input mappings respond. Android showing a connected controller is not proof the whole stream path works.

## JUICE JOINT CITY implementation decisions

### Input profiles

- Keyboard + mouse: desktop default; remappable.
- Xbox-style gamepad: first-class controller layout.
- PlayStation-style gamepad: first-class layout with correct glyphs where device identification allows.
- Touch: dedicated mobile layout, not a shrunk PC HUD.
- Hybrid: allow touch UI navigation while a controller drives the character; avoid unexpected focus switching.

### First-pass social-city gamepad mapping

| Input | Action |
|---|---|
| Left stick | Move |
| Right stick | Camera |
| Left stick click | Sprint toggle/hold (player-selectable) |
| South / A / Cross | Jump / confirm context |
| West / X / Square | Interact |
| East / B / Circle | Back / cancel |
| North / Y / Triangle | Emote wheel |
| Left shoulder | Quick social wheel |
| Right shoulder | Quick map / navigation |
| View / Back | City map |
| Menu / Start | Pause and settings |
| D-pad | Quick slots / contextual shortcuts |
| Triggers | Contextual vehicle controls when driving |

This is a starting layout to validate, not a final locked mapping. Context-sensitive prompts must always show the current action and matching controller glyph.

### Settings panel structure

1. **Controls** — input device, key/button remapping, controller preset, hold/toggle choices, invert Y, look sensitivity, dead zones, vibration.
2. **Touch HUD** — presets (Clean / Standard / Expanded), edit mode, drag/resize controls, opacity, safe-area guides, reset layout.
3. **Camera** — sensitivity, camera distance, shoulder side, invert vertical, camera smoothing.
4. **Gameplay** — interaction style (tap/hold), auto-run, contextual prompts, vehicle control preference.
5. **Audio** — master, music, effects, ambience, voice chat, output device.
6. **Graphics / Streaming** — quality preference, stream resolution preference, frame-rate target, bandwidth/data saver, connection diagnostics. These are preferences; actual stream quality remains constrained by host and network.
7. **Accessibility** — subtitles, size/background, color-vision presets, UI scale, reduced camera shake, hold/toggle alternatives, text readability.
8. **Account & Privacy** — voice/chat permissions, friend requests, presence, crossplay and block/report controls.

### Mobile HUD principles

Epic's mobile design guidance recommends one primary focus per screen, no more than 5–6 active controls, context-adaptive HUDs, thumb-zone actions and collapsible map/timer/score information. [Designing for Mobile in Fortnite](https://dev.epicgames.com/documentation/fortnite/designing-for-mobile-in-fortnite).

Our default mobile HUD should be lighter than a shooter:
- Left thumb zone: movement stick.
- Right thumb zone: camera drag plus 2–3 context buttons (Interact, Jump, Sprint).
- Top edge: compact compass/location, party status and network indicator.
- Lower/side edge: map, emotes/social wheel and chat—collapsed until needed.
- Driving mode replaces on-foot controls with steering/throttle/brake/exit.
- Interior mode prioritizes interact, social and navigation; no permanent vehicle or movement clutter.
- Keep touch targets comfortably sized, separated, and inside device safe areas.
- Offer a one-thumb-friendly option for casual city browsing.

## First implementation/test gates

1. Verify existing Unreal keyboard/gamepad mappings with the actual character.
2. Add an input-device indicator and contextual action prompts.
3. Add a pause/settings shell with persistent preferences.
4. Implement a mobile touch HUD for walk/jump/sprint/interact; create a separate driving layout only when vehicles exist.
5. Test Android Bluetooth pairing with Xbox and DualSense hardware if available.
6. Test the same controller through browser → Pixel Streaming frontend → Unreal.
7. Record actual device, browser, controller, input latency, missed inputs and reconnect behavior. Never mark a device supported from assumptions.

## Current project reality

The Unreal branch currently has C++ movement bindings for keyboard and gamepad axes, jump, sprint and interact. It has a default virtual joystick touch interface configured. There is not yet an authored UMG settings screen, editable touch HUD, input rebinding UI, browser controller detection integration, or verified controller playtest. The current project is Unreal 5.6; no engine upgrade is implied by this research. No Unreal compile or in-game test has been performed as part of this document.
