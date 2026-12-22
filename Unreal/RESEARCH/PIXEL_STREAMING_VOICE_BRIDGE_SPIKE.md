# Pixel Streaming 2 ↔ Voice Provider Bridge — Technical Spike

**Status:** research-backed integration design; not implemented or compiled.
**Project constraint:** current Unreal project remains on 5.6. This spike does not silently upgrade it or change the live site.

## New technical finding

Epic's current Pixel Streaming 2 API exposes the two key audio boundaries needed for a browser-hosted multiplayer voice bridge:

- IPixelStreaming2Streamer::GetPeerAudioSink(PlayerId) returns the audio sink associated with a specific connected browser peer.
- IPixelStreaming2Streamer::AddAudioProducer(...) adds an audio producer to the streamer.
- IPixelStreaming2AudioProducer::PushFrame(Buffer, NumSamples, NumChannels, SampleRate) pushes audio frames into the Pixel Streaming mix; Epic notes pushed audio is mixed with other producers before streaming.

This is more useful than relying on the older UPixelStreamingAudioComponent alone. The older component plays a browser peer's microphone into the Unreal audio scene; that is useful for loopback/spatial playback, but is not itself a multiplayer voice-provider integration.

## Proposed per-player stream topology

The product architecture uses one authenticated browser stream session per player. That lets each stream be the private audio return path for exactly one player.

**Outgoing microphone path**
1. Browser grants mic permission over HTTPS.
2. Pixel Streaming 2 associates the browser connection with a peer/player ID.
3. A trusted backend resolves that peer ID to an authenticated game account/session. Never trust a client-supplied account ID or provider channel ID.
4. The per-peer Pixel Streaming 2 audio sink provides incoming audio frames.
5. A bridge normalizes format (sample rate, channel count, frame duration), applies mute/PTT state, and passes frames to a provider-specific external capture adapter.
6. The voice provider routes audio to authorized Nearby/Party/Team recipients based on server-issued membership and transmission policy.

**Incoming voice return path**
1. Provider delivers decoded voice audio to the recipient's authenticated UE session.
2. The provider adapter normalizes PCM format and applies per-player mute/volume and spatial attenuation as appropriate.
3. A Pixel Streaming 2 audio producer pushes frames into that recipient's stream mix.
4. Only that recipient's browser receives the stream audio.

The per-player stream boundary is important: a shared streamer with a global audio producer could leak one player's voice to every browser connected to that streamer. Do not use a shared producer for private voice without explicit recipient routing and a proven isolation test.

## Provider decision gate: Vivox vs EOS

Do not choose based only on feature lists.

### Vivox candidate
- Official Unreal SDK supports directed and group voice/text communication and cross-platform integration.
- Its Unreal Core SDK exposes capture/render device enumeration, selection, mute, and volume controls.
- It has explicit transmission policy for choosing which joined channels receive mic audio.
- The unresolved question for this architecture is the supported path for feeding arbitrary PCM frames from Pixel Streaming 2 into Vivox as a live capture source. File-based audio injection is not a production microphone bridge.

### EOS Voice Chat candidate
- Epic's plugin implements the engine IVoiceChat and IVoiceChatUser interfaces.
- Supports Lobbies and Trusted Server integration patterns.
- It is the native Unreal option and provides channel/device/mute abstractions.
- The unresolved question is the supported path for custom browser PCM input and whether the target EOS Voice Chat implementation accepts a custom capture source without replacing internal SDK components.

### Decision rule
Build a minimal two-client proof of concept against the exact candidate SDK versions and selected Unreal engine version. The provider must accept a live external PCM source, deliver remote participant audio, support channel transmission policy, and allow secure server-issued identity/tokens. If neither provider exposes a supported live PCM injection path, stop and design a dedicated media gateway rather than shipping a fragile SDK fork.

## Audio format and quality work

The bridge must explicitly handle:
- sample rate and channel layout conversion;
- frame duration and timestamp continuity;
- bounded jitter buffering;
- clipping prevention and gain staging;
- echo cancellation, noise suppression, and automatic gain control ownership (avoid duplicate processing in browser and provider);
- device hot-swap and permission revocation;
- packet loss, jitter, congestion, and reconnect;
- voice activity/speaking indicators;
- per-channel transmit priority (PTT must not accidentally broadcast into every joined channel);
- no audio loopback into the sender's own receive path unless the user explicitly requests sidetone.

Do not use a single global gain knob as a substitute for proper device and per-participant controls.

## Required two-client proof

Use two independent accounts and two independent browser devices:
1. Client A joins the test instance and grants microphone permission.
2. Client B joins a different session instance.
3. A and B join the same permitted Nearby scope and exchange voice.
4. A walks outside B's proximity range; B hears a smooth fade, not a hard cutoff or persistent voice.
5. A and B join a Party scope; they remain connected when separated or moved to another activity.
6. A joins Team Red while B joins Team Blue; they must not hear each other through Team.
7. Test mic mute, deafen, PTT press/release, local mute, block, leave/rejoin, tab background, permission denial, headset removal, and network interruption.
8. Verify no cross-instance leakage and no audio loopback.
9. Record end-to-end latency, jitter, packet loss, audio dropouts, CPU, memory, and bandwidth.
10. Repeat on Android Firefox and Chrome over HTTPS, plus desktop browser.

## Engine/version gate

- The current repo project is configured for Unreal 5.6.
- Epic's Pixel Streaming 2 API documentation is for UE 5.8/5.9 and must not be copied into a 5.6 codebase without checking the exact plugin API.
- Before implementation, run a separate engine compatibility branch/POC with matching Pixel Streaming Infrastructure. Do not upgrade the primary foundation branch until project compilation, browser input, mic capture, controller forwarding, and reconnect tests pass.
- If UE 5.8 is selected, use the matching Pixel Streaming 2 plugin/infrastructure version. If UE 5.9 experimental native web export is evaluated, treat it as a separate delivery experiment, not an assumed replacement for streaming.

## Official technical references

- Epic, Pixel Streaming 2 Core API: https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/PixelStreaming2Core
- Epic, Pixel Streaming 2 Audio Producer: https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/PixelStreaming2Core/IPixelStreaming2AudioProducer
- Epic, Pixel Streaming 2 Streamer: https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/PixelStreaming2Core/IPixelStreaming2Streamer
- Epic, Pixel Streaming Audio Component: https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/PixelStreaming/UPixelStreamingAudioComponent
- Epic, Voice Chat Interface: https://dev.epicgames.com/documentation/en-us/unreal-engine/voice-chat-interface-in-unreal-engine
- Epic, EOS Voice Chat: https://dev.epicgames.com/documentation/unreal-engine/voice-chat-with-epic-online-services
- Unity, Vivox Unreal SDK: https://docs.unity.com/en-us/vivox-unreal
- Unity, Vivox audio device selection: https://docs.unity.com/en-us/vivox-unreal/developer-guide/audio/in-game-audio-control/in-game-audio-device-selection
- Unity, Vivox transmission policy: https://docs.unity.com/en-us/vivox-unreal/developer-guide/transmission/transmission-overview
- Epic, Pixel Streaming microphone feature: https://github.com/EpicGames/PixelStreamingInfrastructure/blob/master/Frontend/Docs/Using%20the%20Microphone%20Feature.md

## Honest status

This is a documented architecture and test plan, not a working voice bridge. No Pixel Streaming 2 sink/producer adapter, provider PCM capture adapter, token service, or end-to-end browser test has been committed. The project must first move through a separately compiled and tested engine/plugin compatibility spike.
