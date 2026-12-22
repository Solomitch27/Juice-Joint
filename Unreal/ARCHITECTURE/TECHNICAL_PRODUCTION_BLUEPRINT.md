# JUICE JOINT CITY — Technical Architecture & Production Blueprint

Status: Proposed target architecture; not yet implemented  
Branch: ue5-foundation  
Current engine association: Unreal Engine 5.6; review before production.

## 1. Architecture goals

1. Gameplay outcomes and valuable state are server-authoritative.
2. Rendering sessions are separate from multiplayer simulation capacity.
3. World content streams by region and relevance.
4. Multiple city/activity instances share player identity and global services.
5. Browser Pixel Streaming is secure, measurable, and cost-aware.
6. The vertical slice can be compiled, packaged, deployed, and tested end-to-end.
7. Avoid premature complexity; split services only when scale, ownership, or operations justify it.

## 2. Logical system map

    PLAYER DEVICES
    Desktop / Console / Android / iPhone / Tablet
                      |
           HTTPS web entry + auth
                      |
           Session directory / matchmaking
                      |
        +-------------+----------------+
        |                              |
    PIXEL STREAMING                GAME NETWORK
    GPU rendering process          Dedicated server
    Video/audio to browser         Authoritative world
    Browser input to client        Movement/activities
        |                              |
        +-------------+----------------+
                      |
                  GAME BACKEND
        +-------------+------------------+
        |             |                  |
     Identity       Profile          Economy ledger
     Friends        Inventory        Entitlements
     Parties        Progression      Audit trail
        +-------------+------------------+
                      |
          Events / Telemetry / Moderation / Ops

This is a logical separation, not a requirement to create a microservice for every box on day one.

## 3. Rendering versus simulation

Do not conflate these workloads.

- Pixel Streaming renders the game for browser viewers. It consumes GPU, encoder, memory, and network egress.
- A dedicated Unreal server simulates authoritative gameplay and replicates state. It consumes CPU, memory, network bandwidth, and replication budget.
- The stream transport does not provide persistence, matchmaking, anti-cheat, or server authority.

A 250–800 concurrent-user ambition therefore needs two capacity plans: gameplay server instances and streaming/rendering sessions. Ratios must be measured on the actual deployment model.

## 4. World/session topology

Logical spaces:
- **City region instances:** main city sectors with controlled population and spatially relevant replication.
- **Social hub instances:** hotel lobby, boardwalk plaza, event spaces; multiple copies may share global event identity and account services.
- **Activity instances:** isolated sessions for bowling, racing, paintball, ski challenges, etc. when rules/population need isolation.
- **DROP ZONE:** separate competitive world and matchmaking pool, entered from a city gaming hall.
- **Mountain resort:** city-connected region or separate travel destination depending on continuity/performance tests.

Treat 250–800 as total concurrent users distributed across spaces until load tests prove a larger single instance safe. A possible topology is multiple city/social instances, separate activity matches, separate DROP ZONE matches, and a session directory that routes parties/friends together while backend services preserve identity and aggregate events.

Illustrative test ramp: 2, 8, 16, 32, 64 clients per dedicated server. These are test stages, not capacity promises. Continue only when server frame time, bandwidth, replication cost, packet loss, and client experience remain within measured budgets.

## 5. Unreal project architecture

### Existing scaffold
Current code foundation includes:
- JJCityCharacter
- JJInteractable
- JJInteractionComponent
- JJActivityDefinition
- JJActivityStation
- JJActivityComponent
- JJCityPlayerState
- JJCityGameState
- JJCityGameMode

Static repository checks passed, but no Unreal Editor/UBT/UHT compile has run. No authored startup map exists. Treat this as a scaffold only.

### Proposed responsibility boundaries
- Core: game instance/mode/state, player controller/state, shared types/tags.
- Character: movement, camera, input, interaction.
- World: region identity, travel points, streaming hooks, interactable registry.
- Activities: definitions, session lifecycle, authoritative rules/scoring, reward calculation.
- Social: party/friends/presence/chat integration.
- UI: common HUD, prompts, menus, accessibility.
- Online: auth/session/matchmaking adapters; avoid hard-coding one provider into gameplay.
- Telemetry: structured events and diagnostics.
- Backend client: authenticated requests, retries/idempotency, schema versioning.

Do not make PlayerState own every system. It holds state needed by the current session; durable account/profile data belongs in backend services.

### Learn from Lyra without copying blindly
Study Lyra for modular architecture, online/session patterns, Gameplay Ability System, and Common UI. Adopt patterns that solve real requirements. Lyra is a learning sample, not a production backend or finished city.

## 6. Activity authority redesign

### Current risk
The scaffold accepts a client-submitted score. The server clamps it and checks proximity/minimum duration, but does not verify the activity itself. This is not cheat-resistant.

### Target lifecycle
1. Client requests to join.
2. Server checks identity, eligibility, location, cooldown, capacity, party/session rules.
3. Server creates unique ActivitySessionId, authoritative start time, rules version, challenge state, expiry.
4. Server sends the challenge presentation data.
5. Client sends inputs/actions/events—not a final trusted score or reward.
6. Server validates event order, legal timing, input bounds, state transitions, and challenge rules.
7. Server derives score/result.
8. Server closes the session and emits one immutable result with idempotency key.
9. Backend validates reward policy and records the ledger transaction once.
10. Client receives result snapshot; reconnect can query authoritative completed session.

Protections: unique session ID; one-time completion; server-owned time/expiry; challenge seed where useful; sequence numbers; duplicate-event rejection; rate limits; legal action bounds; server cooldown/eligibility; versioned rules; diagnostic logs; idempotent reward key.

A token alone is not anti-cheat. Server must validate rules and derive outcome.

## 7. Persistence and economy

### Ownership
**Unreal session state:** current position/rotation and movement; current activity; nearby replicated world/social state; temporary match state.

**Backend durable state:** account subject; profile/display preferences; cosmetics/inventory entitlements; progression/skills/achievements; property entitlements; wallet/ledger; friend/party/block relationships; moderation state; event participation/rewards.

### Ledger requirements
Every value-changing transaction includes transaction ID, player/account ID, reason/type, signed delta, source activity/session/event ID, rules/policy version, server timestamp, idempotency key, resulting balance/version, and audit metadata.

Never accept a client balance or reward amount. Never use browser storage as source of truth. Client cache may display a last-known snapshot but must reconcile with backend.

Reliability: idempotent writes; optimistic concurrency/version checks; session locks where needed; bounded retries; reconciliation for failed grants; separate dev/staging/prod data; schema migration and rollback; audited support tools.

## 8. Networking and replication

- Dedicated server for authoritative gameplay tests.
- Replicate only gameplay-relevant state.
- Relevancy by region, distance, party, activity, and interaction context.
- Lower update rates for distant/noncritical entities.
- Static world/cosmetic data should not be replicated as dynamic actors unnecessarily.
- Evaluate Replication Graph when profiling and scale justify it.
- Evaluate newer replication systems only after engine compatibility and measured benefit are known.

Each player receives high-frequency updates for immediate nearby players/targets, moderate updates for nearby district actors, low-frequency/abstract distant crowd representations, and no irrelevant simulation from isolated instances.

Do not spawn every ambient pedestrian as a fully replicated Actor. Use lightweight local ambient systems for non-interactive crowd dressing; promote selected nearby NPCs to authoritative interactive actors.

### Travel
A region transition validates destination, reserves capacity, flushes relevant session state, transfers party context, connects to target server, restores player state, and recovers safely on failure. Friends/party routing should influence instance selection. Global events should use backend event state or replicated snapshots, not independent inconsistent timers.


## 8A. Social communication and voice

Communication is a cross-session service, not just replicated character audio. Keep channel membership, identity, privacy and moderation in authenticated backend/provider services. The Unreal client owns presentation and spatial attachment, not authority over who may join a channel.

Required scopes:
- Nearby/proximity: positional voice for players in the same server-authorized spatial region.
- Party: persistent non-positional voice and text across district/activity travel.
- Team: activity/match-scoped voice and text with server-assigned membership.
- Direct: permission-controlled private messages/calls.
- Local/event text where needed.

Candidate integration: Unreal Voice Chat Interface with EOS or Vivox provider adapter. EOS offers cross-platform voice rooms and RTC text; Vivox offers positional and group channels plus text and moderation. Select only after proving the actual UE version, Android and browser-streaming path.

Critical streaming requirement: browser mic audio must be securely associated with the authenticated Pixel Streaming peer and bridged into the voice provider. Pixel Streaming microphone capture alone is not multiplayer voice chat; Epic documents that custom audio-sink/plugin work is required to forward raw mic audio to a provider. Provider playback is then mixed into Unreal audio and returned to each browser stream.

Implementation and privacy requirements are documented in:
- `Unreal/DESIGN/SOCIAL_COMMUNICATIONS_SYSTEM_SPEC.md`
- `Unreal/RESEARCH/VOICE_CHAT_COMPETITIVE_BENCHMARK.md`
- `Unreal/DEPLOYMENT/PIXEL_STREAMING.md`

## 9. World content pipeline

Evaluate World Partition for the main city if scale/streaming needs justify it. It offers grid-cell distance-based streaming and integrates with HLODs, Data Layers, Level Instancing, and One File Per Actor. It is not automatically beneficial for every compact interior/activity map.

Suggested Content organization:
- Maps/City
- Maps/Interiors
- Maps/Activities
- Environment/Architecture
- Environment/Props
- Environment/Nature
- Characters
- UI
- Audio
- Data
- VFX

Art rules:
- Establish scale and modular dimensions first.
- Build Grand Juice Hotel hero assets first.
- Use approved material families and trim sheets.
- Make LOD/Nanite decisions per asset and profile on target hardware.
- Use HLODs for distant silhouettes where appropriate.
- Use PCG to distribute approved assets, not replace art direction.
- Every asset has collision, LOD/material budget, naming, folder ownership, and validation.
- No emoji icons, generic app-store art, or final-facing cube buildings.

## 10. Mobile/browser streaming

Required chain:
1. Authenticated HTTPS entry.
2. Session allocator reserves rendering slot and game session.
3. Short-lived scoped connection token is issued.
4. Browser connects to Pixel Streaming frontend/signalling.
5. Unreal client joins authoritative game server.
6. WebRTC negotiates media; TURN relay is available when direct paths fail.
7. Browser forwards approved touch/gamepad/keyboard input.
8. Stream and game session terminate; capacity is released.

Security:
- Never put provider secrets, TURN credentials, backend keys, or admin endpoints in public JS/repository.
- Short-lived scoped tokens.
- Authenticate before allocating expensive GPU.
- Rate-limit session creation.
- Protect signalling/management ports.
- Idle timeout and orphan cleanup.
- Game authority independent of browser UI.

Mobile UX:
- Landscape-first if needed; portrait rotate prompt.
- Adjustable touch movement/look.
- Separate interact/jump/sprint buttons.
- Clear loading/connection/reconnect/failure states.
- Adaptive resolution/bitrate and mobile scalability profile.
- Test Wi-Fi/cellular, Android Firefox/Chrome, rotation, audio, thermal load, battery.
- Do not claim mobile-ready until real-device testing.

## 11. Engine version gate

Project currently declares Unreal 5.6. Epic's current Pixel Streaming Infrastructure version table must be checked before deployment. Research snapshot identifies newer 5.7/5.8 branches and 5.6 end-of-life. UE5.8 has worldbuilding updates; UE5.7 makes PCG production-ready.

Migration decision process:
1. Identify exact Pixel Streaming plugin/infrastructure branch and platform support per candidate engine.
2. Create a separate upgrade test branch; do not alter the only foundation in place.
3. Open project and resolve plugin availability.
4. Generate project files and compile Editor target.
5. Run UHT/UBT, load project, open map, PIE.
6. Package minimal test.
7. Verify Pixel Streaming handshake/browser input.
8. Compare stability, plugin compatibility, content pipeline, hosting support.
9. Pin engine/infrastructure pair.

Changing EngineAssociation alone is not a migration.

## 12. Initial performance gates

Budgets must be measured on actual cloud GPU, target browser, and server hardware. Proposed first-slice acceptance goals:

| Metric | Proposed gate | Notes |
|---|---:|---|
| Client rendering | Stable 60 fps on agreed desktop reference; mobile stream measured separately | Encoding/network adds cost |
| Input-to-visible response | Record median and p95; set threshold after baseline | Include browser, network, server, encode |
| Server frame time | Aim average within 16.7 ms at target test load; record p95 | Average alone hides spikes |
| Join-to-play | Under 30 seconds on healthy test connection | Measure cold/warm |
| Reconnect | Recover or explain safe exit; never duplicate reward | Test Wi-Fi/cellular drops |
| Activity reward | Exactly one ledger grant per completed session | Duplicate/replay test |
| Memory | No unbounded growth in 60-minute soak | Track server/client/GPU separately |
| Network | Record RTT, loss, bandwidth, replication bytes/player | Test Wi-Fi/cellular |

These are proposed gates, not measured results or guarantees.

## 13. Test strategy

**Build/content:** clean checkout; reproducible project generation; UHT/UBT Editor compile; static checks; map load; cook/package; missing-reference validation.

**Multiplayer:** two clients; movement/interaction replication; join-in-progress; late join; disconnect/reconnect; party travel; server restart/persistence recovery.

**Activity security:** valid completion; too-early completion; out-of-range action; invalid sequence; duplicate completion; expired session; modified score/reward payload; replay; disconnect mid-activity.

**Streaming/mobile:** Android Firefox/Chrome; Wi-Fi/cellular; rotation/audio/touch/reconnect; TURN relay; browser background/foreground; GPU/encoder saturation; session allocation/cleanup.

**Load:** ramp 2 → 8 → 16 → 32 → 64 clients per server with repeatable test clients. Continue toward larger targets only after bottlenecks are measured and corrected.

## 14. Operations

Before public test: crash reporting; structured server logs/correlation IDs; versioned deployment/rollback; environment-specific secrets; health checks/capacity alarms; orphan session cleanup; moderation/report queue; player support/account recovery; backup/restore; migration rehearsal; incident runbook; cost per active player-hour for simulation and streaming.

## 15. Implementation gates

**Gate A — Engine/build truth**
- Select supported engine + matching Pixel Streaming infrastructure.
- Obtain local/cloud Windows build environment.
- Compile current project and fix actual compiler errors.
- Create minimal startup map and package.

**Gate B — Vertical slice**
- Grand Juice Hotel exterior/lobby.
- One connected street/plaza.
- Movement and mobile controls.
- Two-player dedicated server.
- One server-authoritative activity.
- Durable profile and idempotent reward.
- First real browser stream.

**Gate C — City systems**
- Region streaming/HLODs.
- Session directory and travel.
- Friends/party and event state.
- First activities/social tools.
- Moderation and operations.

**Gate D — Scale**
- Replication profiling/graph configuration.
- Multi-instance routing.
- Load/soak tests.
- GPU streaming pool and cost model.
- Expand city/population only when evidence supports it.

## Official references
- Lyra sample: https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine
- Lyra Common User/sessions: https://dev.epicgames.com/documentation/en-us/unreal-engine/common-user-plugin-in-unreal-engine-for-lyra-sample-game
- Dedicated servers: https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-dedicated-servers-in-unreal-engine
- Replication Graph: https://dev.epicgames.com/documentation/en-us/unreal-engine/replication-graph-in-unreal-engine
- World Partition: https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-in-unreal-engine
- Gameplay Ability System: https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-ability-system-for-unreal-engine
- Pixel Streaming: https://dev.epicgames.com/documentation/en-us/unreal-engine/pixel-streaming-in-unreal-engine
- Pixel Streaming Infrastructure: https://github.com/EpicGames/PixelStreamingInfrastructure
- UE 5.7 release: https://www.unrealengine.com/en-US/news/unreal-engine-5-7-is-now-available
- UE 5.8 release: https://www.unrealengine.com/en-US/news/unreal-engine-5-8-is-now-available
- Roblox streaming: https://create.roblox.com/docs/workspace/streaming
- Roblox networking: https://create.roblox.com/docs/onboarding/developers
- Roblox DataStores: https://create.roblox.com/docs/cloud-services/data-stores

## Current implementation truth
This is proposed architecture, not implemented. Verified status remains: static repository validation passes; no Unreal Editor compile, authored map, durable backend, server-verified activity scoring, packaged build, or deployed Pixel Streaming session has been verified.
