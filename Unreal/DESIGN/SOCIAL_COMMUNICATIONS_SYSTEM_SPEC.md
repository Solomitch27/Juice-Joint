# JUICE JOINT CITY — Social Communication System

Status: communication data model and preference persistence added; provider integration and live chat are not yet connected.
Branch: `ue5-foundation`

## Product direction

Communication is a first-class social system for the coastal city. It must work across PC, console, mobile, and browser Pixel Streaming, and must not force every player into one global voice room.

### Communication scopes

| Scope | Voice behavior | Text behavior | Membership |
|---|---|---|---|
| Nearby / proximity | 3D positional voice, distance falloff and occlusion where supported | Local-area channel, optional | Players in the same spatial voice cell and permitted range |
| Party | Non-positional, persistent across districts and activity transitions | Persistent party thread | Current authenticated party |
| Team / activity | Non-positional squad/team channel | Team channel | Server-assigned activity team |
| Direct | Private 1:1 or small-group voice only when explicitly started | Private messages | Accepted relationship / invite policy |
| Event / venue | Optional temporary group channel | Event/venue text | Server-authorized event roster |

Party and Team must remain separate. Party chat is allowed to continue while travelling or entering a new activity; Team chat is scoped to the current activity. The game must never silently route proximity speech into Party or Team.

### Proximity behavior

- Nearby voices are spatialized relative to the listener and attenuate with distance.
- Occlusion/indoor attenuation is a later audio-world enhancement; it must be tested, not assumed.
- Player voice indicators show who is speaking; the nearby-player list exposes mute, block and report actions.
- Players can disable proximity voice without leaving party/team channels.
- Server/backend determines channel membership and spatial cell. The client cannot choose arbitrary channel IDs or spoof another player's membership.
- Proximity is limited to the same city/activity instance; no voice leaks across separate instances or DROP ZONE matches.

### Party and team behavior

- Party channel is independent of current map/region. Reconnect and travel should restore membership after backend authorization.
- Team channel is created for an activity session and removed/closed when the session ends.
- DROP ZONE gets its own squad/team voice and text scope. Competitive team membership is assigned by matchmaking/server, not by client-supplied strings.
- Optional radio/vehicle voice effects are cosmetic filters, never a substitute for a separate secure channel.

## UX pattern

Use a compact social/voice strip, with a larger communication drawer:

- Always-visible compact state: current channel, microphone mute state, connection state, speaking indicator.
- Quick controls: mute mic, deafen, open channel drawer, push-to-talk.
- Drawer tabs: Nearby, Party, Team, Messages.
- Each participant row: avatar, display name, speaking indicator, individual volume, mute, block, report.
- Party/team roster includes invite/join/leave affordances based on permissions.
- Message composer supports send, edit/delete own message, report, block, and rate-limit feedback.
- Mobile: large thumb-safe mic and channel controls, collapsible drawer, no permanent full-screen keyboard; message composer expands only when used.
- Gamepad: focusable channel tabs, roster navigation, push-to-talk binding and mute/deafen shortcuts.
- Device prompts must explain when the browser/OS has not granted microphone permission.

## Audio settings

Persist user preferences locally, but never treat local save data as proof of identity, channel permission, or moderation state.

- Voice chat master: off by default until explicitly enabled.
- Microphone: mute/unmute and input-device selection.
- Output: output-device selection and master voice volume.
- Per-channel volumes: proximity, party, team.
- Per-player volume and local mute.
- Transmission: Push-to-Talk default; Voice Activation optional; Open Mic opt-in only.
- Voice activation threshold / noise gate.
- Echo cancellation, noise suppression and automatic gain control where provider/platform exposes them.
- Microphone test / loopback test with clear stop control.
- Deafen: stops all incoming voice locally; it must not change microphone mute state.
- Accessibility: captions/transcription only if a suitable provider and privacy policy are approved; never silently record voice.

## Chat and safety

- Text scopes mirror Nearby, Party, Team and Direct.
- Server-side rate limits, spam controls, link restrictions and abuse reporting.
- Per-player mute is local; block is account-level and suppresses future direct contact/invites where appropriate.
- Report flow records the minimum necessary evidence and metadata under a published retention policy. Do not retain raw voice by default.
- Moderation can remove a participant from a channel; it cannot silently unmute or override a user's local mute.
- Privacy settings: Everyone / Friends & Party / Team Only / Nobody, subject to age/parental policy.
- Age-appropriate defaults and parental controls must be implemented before public launch. Voice and direct messages should default off for accounts subject to child restrictions.
- Text/voice moderation state is backend-owned and auditable.

## Technical recommendation

Use an adapter boundary rather than coupling gameplay to a vendor API.

### Provider capabilities required

1. Cross-platform user identity and secure short-lived authentication.
2. 3D positional channels for proximity.
3. Non-positional group channels for Party and Team.
4. Text channels or a companion authenticated text service.
5. Participant join/leave/speaking events.
6. Per-player mute/block and device selection.
7. Moderation kick/ban and channel lifecycle.
8. Reconnect handling and quality telemetry.
9. Support for PC/console/mobile plus the browser Pixel Streaming client.

Epic's Unreal Voice Chat Interface abstracts provider APIs such as EOS and Vivox and exposes channel, device, mute/block and transmission controls. EOS additionally offers cross-platform voice rooms and real-time text. Vivox documents positional 3D channels, group channels, text, local mute and moderator removal. The final provider choice must be based on a working cross-platform proof of concept, service terms, operational cost and Pixel Streaming microphone compatibility—not brand preference.

## Critical Pixel Streaming constraint

Pixel Streaming already sends Unreal game audio down to the browser. Browser microphone uplink is a separate path. Epic's Pixel Streaming microphone feature can pass the browser mic into Unreal, but Epic's infrastructure documentation says the raw WebRTC stream is not automatically exposed as a voice-provider input; custom audio-sink/plugin work is required to forward it.

Therefore test this full path before committing to a provider:

1. Android/desktop browser obtains mic permission over HTTPS.
2. Pixel Streaming frontend sends the browser microphone to the correct Unreal streamer/peer.
3. Unreal identifies the authenticated player associated with that stream.
4. A custom audio bridge feeds microphone frames into the selected voice provider.
5. Provider distributes voice to authorized recipients.
6. Recipients' provider audio is mixed into their Unreal audio output.
7. Pixel Streaming returns that mix to each recipient browser.
8. Spatial voice is attached to the correct replicated avatar and attenuated by world position.

Do not use the basic Pixel Streaming mic loopback component as a finished multiplayer voice system. It can play a peer's microphone into Unreal, but does not by itself authenticate voice identity, create group channels, route voice to other players, or moderate communication.

### Instance topology implications

The current plan streams one Unreal process per browser player while multiplayer simulation is separate. A player's voice identity and channel membership must be independent of their rendering process. The voice service must connect the right users across separate rendering processes while keeping spatial coordinates/region identity authoritative. Never make one global channel per city instance if the instance is too large; use spatial cells/rooms and controlled handoff.

## Data model now in source

- `JJCommunicationTypes.h`: logical channel, transmit-mode, connection-state enums and participant snapshot.
- `JJCitySettingsSaveGame.h`: local preferences for voice enable, mic mute, deafen, transmit mode, input/output levels, proximity range and text-chat preference.

These are data definitions and local preference storage only. They do not connect to a voice server or send chat messages.

## Implementation stages

1. **Provider spike:** compare EOS Voice Chat and Vivox with the current UE version; prove positional + group channels on desktop and Android; document browser microphone bridge.
2. **Identity/token service:** issue short-lived provider credentials from a trusted backend. Never embed provider secrets in the client or GitHub.
3. **Native provider adapter:** connect/login, device enumeration, channel join/leave, transmit policy, mute/block, participant events and reconnect.
4. **Pixel Streaming bridge:** implement per-stream mic capture and secure audio-frame handoff to the provider; validate one user cannot impersonate another stream.
5. **Social UI:** voice strip, channel drawer, roster, participant controls and message panel.
6. **Text service:** authenticated channels, history policy, delivery, rate limits, moderation and reporting.
7. **Spatial audio:** positional room/cell membership, avatar attachment, attenuation, occlusion and transitions.
8. **Scale and safety:** test 2, 8, 16, 32, 64 users per voice room; reconnect, packet loss, echo, moderation, privacy, abuse and parental defaults.

## Acceptance gates

- [ ] Two separate clients can hear each other in a proximity room and voice fades with distance.
- [ ] Party voice persists across city district and activity travel.
- [ ] Team voice is restricted to server-assigned team members.
- [ ] A user can mute one player without muting the whole channel.
- [ ] Deafen stops all incoming voice; mic mute stops outgoing voice.
- [ ] Push-to-talk has reliable press/release and focus-loss release behavior.
- [ ] Device selection and permission errors are understandable.
- [ ] Text channel membership matches the selected scope.
- [ ] Block/report/moderation work across reconnects and platforms.
- [ ] Browser Pixel Streaming mic uplink works over HTTPS on Android and desktop.
- [ ] No audio leaks between separate city instances or DROP ZONE matches.
- [ ] Voice quality, bandwidth and provider cost are measured at target concurrency.

## Current honest status

The communication scopes, privacy defaults, channel types and persistent preference fields are now represented in the Unreal source. There is no live voice provider, voice backend, text transport, Pixel Streaming audio bridge, participant roster UI or working microphone transmission yet. The project still needs an Unreal Editor compile and real multi-client/device tests.
