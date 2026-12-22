# JUICE JOINT CITY — Browser streaming deployment

Status: integration prepared; **not deployed**. This document records the browser-streaming target and the exact gates before a public link can work.

## Target experience

A player opens the JUICE JOINT CITY web page on Android, iPhone, tablet, or desktop. The Unreal application runs on a remote GPU host. Epic Pixel Streaming sends its live video/audio to the browser over WebRTC and forwards supported touch, keyboard, mouse, and gamepad input back to the Unreal application.

Official Epic references:
- Pixel Streaming overview: https://dev.epicgames.com/documentation/en-us/unreal-engine/overview-of-pixel-streaming-in-unreal-engine
- Getting started: https://dev.epicgames.com/documentation/en-us/unreal-engine/getting-started-with-pixel-streaming-in-unreal-engine
- Hosting/networking: https://dev.epicgames.com/documentation/en-us/unreal-engine/hosting-and-networking-guide-for-pixel-streaming-in-unreal-engine
- Infrastructure repository: https://github.com/EpicGamesExt/PixelStreamingInfrastructure

## Current repository state

- Unreal Engine project association: 5.6.
- The `PixelStreaming` Unreal plugin is enabled in `JuiceJointCity.uproject`.
- Default virtual joystick/touch interface is enabled in `Config/DefaultInput.ini`; this is a starter input layer, not a finished thumb-friendly HUD.
- Existing C++ gameplay foundation remains on branch `ue5-foundation`.
- There is not yet a finished city map, authored environment art, packaged Windows/Linux build, cloud GPU instance, signalling deployment, TURN service, or public stream URL.
- The project has not been compiled or opened in Unreal Editor in this environment. Enabling the plugin is configuration only; it is not proof of a successful build.

## Required deployment pipeline

1. **Build the actual first playable Unreal slice.** Create and test the Grand Juice Hotel exterior/lobby, a walkable street, character movement, interaction, and mobile-friendly HUD. Save a real startup map and set it as the game default.
2. **Compile and package.** Use the matching Unreal 5.6 editor/toolchain to compile and package a Windows or Linux build. Confirm the target GPU supports a hardware video encoder (NVENC, AMF, or VideoToolbox as appropriate).
3. **Prepare Pixel Streaming Infrastructure.** Use Epic's current Pixel Streaming Infrastructure release matching the engine/plugin version. Configure signalling/web services and STUN/TURN; carrier networks may require TURN relay.
4. **Version-match the infrastructure.** The project is currently pinned to Unreal 5.6, so use Epic's `UE5.6` Pixel Streaming Infrastructure branch and matching frontend packages—not `master` or the current UE5.8 branch. Epic's repository marks UE5.6 end-of-life in its current branch table, so before production we should evaluate upgrading the project and plugin to a supported engine version. Keep the engine and infrastructure versions aligned; Epic warns that cross-version changes can break compatibility.
5. **Deploy to a GPU host.** Upload the packaged build, configure the app launch command and stream endpoint, open required network paths, and verify WebRTC connectivity from a phone on cellular data as well as Wi-Fi.
6. **Publish the browser entry page.** Host the player frontend over HTTPS and connect it to the deployed signalling endpoint. Do not publish a fake “Play” link before a real endpoint exists.
7. **Run device and cost tests.** Verify Android Firefox/Chrome touch controls, orientation, reconnect, audio, bitrate adaptation, latency, and GPU utilization. Measure per-session GPU cost before inviting more players.

## Cloud-host choice

A managed Unreal Pixel Streaming provider can reduce infrastructure setup. Eagle 3D Streaming publicly advertises a free trial of 60 lifetime minutes and a $29/month Core plan with 300 minutes/month (pricing can change; confirm terms before subscribing): https://www.eagle3dstreaming.com/pricing

That trial is suitable only for a short proof-of-concept after a packaged Unreal build exists. It is not enough to host an always-on multiplayer city. No account has been created, no paid plan has been selected, and no billing authorization has been made.

A scalable production deployment may instead use GPU cloud infrastructure with Epic's signalling/SFU stack and a TURN relay. That requires operational work, security configuration, autoscaling/session orchestration, and a cost model. A single streamed Unreal process is not a 250–800-player multiplayer server: rendering sessions and authoritative multiplayer simulation are separate capacity problems.

## Mobile acceptance checklist

- [ ] First screen includes a clear tap-to-connect action and connection status.
- [ ] Landscape mode is supported; portrait shows a rotate-device prompt if the game requires landscape.
- [ ] Touch movement/look controls are visible and usable without a keyboard.
- [ ] Interact and jump/sprint controls are reachable with thumbs.
- [ ] Stream adapts resolution/bitrate to network conditions.
- [ ] Wi-Fi and cellular connection tested on a real Android phone.
- [ ] Reconnect and idle timeout behavior tested.
- [ ] A real deployed endpoint is verified before the URL is shared.

## Security and production notes

Never put cloud credentials, API keys, TURN secrets, or provider tokens in this repository or browser JavaScript. Use provider-side secrets/environment variables. Do not expose admin/signalling management ports publicly. Add session authorization and short-lived connection credentials before public access. The game backend, wallet, inventory, and progression must remain server-authoritative; Pixel Streaming itself is only the remote rendering/input transport.


## Voice chat and browser microphone

The Pixel Streaming frontend can request microphone permission and send the browser microphone stream into Unreal. This is not a complete multiplayer voice-chat integration. Epic's infrastructure documentation states that the raw WebRTC microphone stream is not automatically exposed to a voice provider; forwarding it requires a custom audio sink/plugin path.

For JUICE JOINT CITY:
- Downstream game audio (including voice-provider playback mixed by Unreal) is streamed to the browser.
- Upstream browser microphone audio must be authenticated to the correct player/stream, captured from the Pixel Streaming peer, and forwarded to the chosen voice provider.
- The basic Pixel Streaming microphone loopback is useful for proving mic capture, but it is not a voice channel, party system, moderation layer, or cross-player router.
- Do not deploy public voice until the custom bridge proves identity binding, channel authorization, mute/deafen semantics, reconnection and no cross-instance leakage.
- Browser mic permission requires HTTPS in production; Firefox also requires HTTPS for successful capture.

Research/spec:
- `Unreal/RESEARCH/VOICE_CHAT_COMPETITIVE_BENCHMARK.md`
- `Unreal/DESIGN/SOCIAL_COMMUNICATIONS_SYSTEM_SPEC.md`

Official references:
- https://github.com/EpicGamesExt/PixelStreamingInfrastructure/blob/master/Frontend/Docs/Using%20the%20Microphone%20Feature.md
- https://dev.epicgames.com/documentation/unreal-engine/pixel-streaming-sample-project-for-unreal-engine
