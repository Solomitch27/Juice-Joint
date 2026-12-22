# Voice, chat and social audio research benchmark

Research snapshot: 22 December 2026

## Fortnite

Official support separates Party Chat (friends/party across the Epic ecosystem) from Game Chat (players on the same team/game session). The Social menu offers mute, unmute, deafen, text chat, voice method and communication settings. Account communication preferences can restrict chat to Everyone, Friends/Team/Connections, Friends Only or Off. Party joinability is separately controlled.

Sources:
- https://www.epicgames.com/help/c-34254770/c-33726977/a16697235?lang=en-US
- https://www.epicgames.com/help/c-34254770/c-37371353/a12434495?lang=en-US
- https://dev.epicgames.com/documentation/fortnite/voice-channels

Takeaway: persistent party voice must be distinct from activity/game voice, and channel selection plus mute/deafen/report belongs in the social surface.

## Call of Duty Mobile

Activision documents voice enable/disable in Audio settings, with separate incoming Voice Chat and outgoing Microphone volume controls. In team-based matches, voice is typically limited to teammates; lobby behavior is broader.

Source:
- https://activision.helpshift.com/hc/en/3-cod-mobile/faq/514-how-do-i-turn-voice-chat-on-or-off/

Takeaway: make mic and speaker gain independently adjustable; show a clear voice status and scope rather than one ambiguous voice toggle.

## PUBG

PUBG's official support describes Sound > Voice options for Mute, Push-to-Talk or Always On, and a channel choice between Everyone and Team.

Source:
- https://support.pubg.com/hc/en-us/articles/115004198814-How-do-I-setup-voice-chat

Takeaway: PTT should be a first-class default; Open Mic is opt-in and team/all scope is explicit.

## ARC Raiders / WARDOGS

Public official material found in this research pass did not provide a sufficiently detailed, stable voice-chat specification to ground exact feature claims. Do not infer their exact audio routing or settings. Their accessibility, team-oriented and tactical context can inform future playtests, but the architecture below is based on documented platform capabilities.

## Unreal voice provider options

### Unreal Voice Chat Interface

Epic's Unreal Voice Chat Interface is an abstraction over service-specific implementations, including EOS, Vivox and supported platform providers. It includes channel membership, device selection, mute/block and audio transmission controls.

- https://dev.epicgames.com/documentation/unreal-engine/voice-chat-interface-in-unreal-engine

### Epic Online Services

EOS supports cross-platform voice rooms for matches/lobbies and real-time text chat. The EOS Voice Chat plugin uses Unreal's familiar IVoiceChat / IVoiceChatUser interfaces and offers Lobby and Trusted Server integration paths.

- https://dev.epicgames.com/docs/epic-online-services/eos-overview
- https://dev.epicgames.com/documentation/en-us/unreal-engine/voice-chat-with-epic-online-services

### Vivox

Vivox documents:
- Positional 3D channels with distance-aware spatial audio.
- Non-positional group channels commonly used for teams and parties.
- Text channels, local mute, channel moderation/kick, and cross-platform channel IDs.
- Channel creation on demand.

- https://docs.unity.com/en-us/vivox-unreal/developer-guide/channels
- https://docs.unity.com/en-us/vivox-unreal/developer-guide/channels/channel-types
- https://docs.unity.com/en-us/vivox-unreal/get-started

Takeaway: EOS and Vivox are both credible candidates. Do not lock the provider until a small test proves our current UE version, Android device, desktop client and browser-streaming path.

## Pixel Streaming microphone: critical finding

Epic's Pixel Streaming infrastructure has a browser microphone feature. It can send the streamer's microphone audio to Unreal. However, the infrastructure documentation explicitly states that the raw WebRTC audio is not automatically exposed/handled as a voice provider input; custom audio sink/plugin work is needed to forward it.

- https://github.com/EpicGamesExt/PixelStreamingInfrastructure/blob/master/Frontend/Docs/Using%20the%20Microphone%20Feature.md
- https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/PixelStreaming/UPixelStreamingAudioComponent
- https://dev.epicgames.com/documentation/unreal-engine/pixel-streaming-sample-project-for-unreal-engine

This matters because our browser user is not running Unreal locally. The remote Unreal process is the stream client. Voice must bridge browser microphone audio into a provider and return other players' mixed voice through the streamed game audio. A local mic loopback is not multiplayer voice chat.

## JUICE JOINT CITY design decision

Use separate logical scopes:
1. Nearby / proximity (spatial 3D voice, same region/cell only).
2. Party (persistent non-spatial voice/text across city and activities).
3. Team (activity/match-scoped voice/text; server-owned roster).
4. Direct (private, permission-controlled messages/calls).
5. Local/venue/event text where needed.

Use a compact always-visible voice status strip and a larger Nearby / Party / Team / Messages drawer. Support mute, deafen, per-player volume, block, report, PTT, voice activation, input/output device choice, independent mic/speaker gain, and clear connection/permission errors.

Voice defaults off until user opts in; PTT is the default transmit mode. Deafen affects incoming audio only; mic mute affects outgoing audio only. Server/backend owns channel membership and moderation. Never record raw voice by default. Apply age/parental restrictions and communication privacy defaults before public launch.

## Current implementation state

Added to `ue5-foundation`:
- `JJCommunicationTypes.h`: channel/transmit/connection enums and participant snapshot.
- `JJCitySettingsSaveGame.h`: saved user preferences for voice enabled, mic mute, deafen, transmit mode, input/output levels, proximity range and text chat.
- `SOCIAL_COMMUNICATIONS_SYSTEM_SPEC.md`: architecture, UX, security, privacy, Pixel Streaming bridge, stages and acceptance gates.

Not implemented: provider connection, trusted token service, real voice channels, actual chat transport, participant UI, Pixel Streaming custom audio sink, browser microphone integration or live multi-client tests. No Unreal compile has run.
