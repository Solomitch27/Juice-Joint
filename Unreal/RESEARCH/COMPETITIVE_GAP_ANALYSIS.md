# JUICE JOINT CITY — Competitive Research & Gap Analysis

Research date: 2026-12-21
Branch: `ue5-foundation`
Status: research baseline; recommendations are not claims of implemented features.

## Executive finding

JUICE JOINT CITY should not try to beat Fortnite, GTA Online roleplay servers, or Roblox by copying their entire feature sets. It should combine:
- a distinctive, authored coastal resort destination;
- immediately understandable social activities and places worth visiting;
- persistent player identity, property, progression, and social reputation;
- reliable multiplayer with server-owned economy and activity outcomes;
- browser access through Pixel Streaming without confusing rendering capacity with multiplayer simulation capacity.

The current Unreal branch is a small C++ foundation, not yet a playable world. The next milestone is a high-quality, tightly scoped vertical slice, not a large empty map.

## Competitive comparison

| Reference | What it demonstrates | Lesson for JUICE JOINT CITY | What not to assume |
|---|---|---|---|
| Fortnite / Epic Replication Graph | Epic documents Replication Graph as designed for large player/actor counts; its example cites Fortnite matches with 100 players and roughly 50,000 replicated actors. | Use relevancy, spatial grouping, prioritized update rates, and server profiling from the beginning. | This does not mean our current project can support 250 players. The example is a specialized system in a mature game. |
| Roblox experiences | Instance streaming loads/unloads world content to improve join time, memory use, and client performance. Roblox documents up to 100 players per server in its platform overview. | Stream the city by region and keep distant representations lightweight. Treat 250–800 concurrent users as multiple coordinated instances/regions until load tests prove otherwise. | Roblox's managed platform limits and infrastructure are not directly transferable to a self-hosted Unreal project. |
| Fortnite UEFN persistence | Persistence systems let players return with saved progress, inventory, class/team level, and stats. | Long-term reasons to return matter: player identity, owned spaces, collection/progression, achievements, and evolving events. | UEFN devices are platform-specific; we need our own secure persistence service. |
| Unreal Lyra sample | Modular multiplayer sample with cross-platform architecture, online subsystem integration, Gameplay Ability System, and reusable UI patterns. | Study Lyra's patterns before inventing all multiplayer, input, ability, and UI infrastructure ourselves. | Lyra is a learning/reference project, not a drop-in production backend or finished city. |
| Unreal Pixel Streaming | A packaged Unreal application can run remotely and stream interactive video/audio to a browser; the frontend supports touch, keyboard, mouse, and gamepad. | Browser play is feasible, including phone access, after packaging and infrastructure work. | Pixel Streaming is a remote rendering/input path, not the dedicated server, matchmaking, persistence, or economy. |

## Current branch versus target

| Area | Current verified state | Target standard | Gap / priority |
|---|---|---|---|
| World | No authored .umap map found | Authored coastal resort district with readable landmarks and believable scale | Critical |
| First playable loop | Movement/interaction/activity C++ foundation only | Spawn, explore, enter hotel, use reception/elevator, complete a meaningful activity, receive a server-validated reward | Critical |
| Art | No authored final environment assets in branch | Custom coherent art direction; high-quality silhouettes, materials, lighting, props, signage, interiors | Critical |
| Multiplayer | Replicated character/player state foundation | Dedicated server authority, relevance/interest management, session/shard routing, load tests | Critical |
| Activity security | Client submits score; server checks range/minimum duration | Server owns challenge state and derives result from validated inputs/events | Critical |
| Persistence | Runtime PlayerState only | Durable account/profile, wallet, inventory, property, progression, audit trail | High |
| Mobile | Starter virtual joystick config | Thumb-friendly touch HUD, orientation/reconnect handling, Android Firefox/Chrome tests | High |
| Browser streaming | Plugin enabled and notes prepared; no deployment | Packaged build, matching infrastructure, signaling/SFU/TURN, GPU host, secure session authorization | High |
| City streaming | No authored world or streaming setup | World Partition / level streaming with measured cell sizes, HLODs, Data Layers where appropriate | High |
| NPCs/crowds | Not implemented | Use lightweight/data-oriented simulation for ambient crowds; reserve full Actors for nearby interactive NPCs | Medium |
| Social layer | Not implemented | Friends/party, proximity chat with moderation, emotes, events, report/block tools | Medium |
| Live operations | Not implemented | Scheduled events, rotating activities, telemetry, moderation/admin tools | Medium |

## Recommended world and server topology

Do not promise 250–800 people in one seamless simulation before measurement. Design for a set of connected spaces:
1. **Main city regions** — coastal/boardwalk, hotel/downtown, entertainment, residential, mountain resort. Stream content by proximity and use distant HLOD representations.
2. **Social hubs** — hotel lobby, boardwalk plaza, casino/lounges and event spaces. These may need multiple instances ("copies") that share account identity and global event state.
3. **Activities** — bowling, go-karts, paintball, batting cages, ski activities, DROP ZONE. Launch these as separate sessions/worlds where their gameplay or competitive rules require isolation.
4. **DROP ZONE** — separate competitive world/session, entered through a city gaming hall; it is not a physical neighborhood in the main city.
5. **Backend services** — identity, profile/persistence, wallet/inventory ledger, matchmaking/session directory, moderation, telemetry and event schedule. Unreal dedicated servers remain authoritative for live gameplay outcomes.

A Pixel Streaming GPU process is a rendered player session. A dedicated Unreal server is the authoritative simulation. They are separate capacity pools and must be budgeted and load-tested separately. One streamed game process does not magically provide a 250-player server.

## First vertical slice: Grand Juice Hotel + coastal block

Build one polished, complete slice before expanding:
- exterior approach from a recognizable coastal street;
- landscaped entrance, signage, lighting, curb/parking/drop-off;
- walkable lobby with reception and seating;
- at least one accessible interior destination (elevator/guest area);
- one meaningful interaction/activity with a complete start → play → result loop;
- a second networked player visible and synchronized;
- persistent player profile/reward round-trip;
- responsive mobile controls and UI;
- performance capture on the target cloud GPU and phone browser.

The city should feel premium and authored, not a grid of generic cubes. Use real building modules, materials, props, decals, signage, landscape, lighting, sound, and a coherent coastal palette. Graybox only the hidden layout and collision; do not call a graybox a finished visual milestone.

## Engineering decisions to validate

### Engine and Pixel Streaming version
The project currently declares Unreal Engine 5.6. Epic's Pixel Streaming Infrastructure repository currently lists UE5.8 as Current, UE5.7 as Supported, and UE5.6 as End of life, and warns that branches have breaking changes. Before building substantial content, evaluate a controlled move to UE5.7 or UE5.8. Do not just edit EngineAssociation: verify plugins, C++ APIs, project generation, compile, and a packaged test. Choose the engine and matching Pixel Streaming infrastructure as a pair.

### Multiplayer and authority
- Use dedicated servers for authoritative state; clients send intent/input, never final wallet amounts or trusted scores.
- Replace client-submitted activity scores with server-owned activity sessions, challenge seeds/state, validated input/event streams, server-derived scoring, expiry, one-time completion tokens, and duplicate/replay protection.
- Use Replication Graph or another measured replication strategy when player/actor counts justify it. Define network relevancy by region, distance, team/party, and activity.
- Load-test progressively: 2, 8, 16, 32, 64 players per instance before considering larger targets. Record server frame time, bandwidth, packet loss, replication cost, join/leave churn, and client frame time. These are test gates, not promised capacities.

### World performance
- Evaluate World Partition and HLODs for the city; use Data Layers for independently managed world states only where useful.
- Stream only relevant nearby content; do not load every interior and activity at once.
- Use MassEntity/data-oriented approaches for large ambient populations where appropriate; nearby interactive NPCs can be full Actors.
- Establish art budgets early: texture sizes, material complexity, draw calls, shadow casters, foliage density, LOD transitions, and GPU frame time.
- Profile the actual target cloud GPU and streamed client experience; Pixel Streaming adds encoding/network constraints beyond local rendering.

### Persistence and economy
- Create a backend-owned profile and transaction ledger before introducing meaningful currency, property, or inventory.
- Every wallet change should have a reason, unique transaction ID, server authorization, idempotency, and an auditable record.
- Separate cosmetic/progression rewards from competitive results; define rollback and support tooling.
- Never trust browser-side storage or client RPC payloads as proof of ownership or balances.

### Mobile browser
- Design for landscape-first if the camera/gameplay requires it, with a clear rotate prompt in portrait.
- Use large thumb targets for movement, look, interact, jump/sprint, menus and chat.
- Test Android Firefox and Chrome on Wi-Fi and cellular; measure input latency, bitrate adaptation, reconnect, audio, battery/thermal behavior and data usage.
- Keep a lower-cost visual scalability mode for streamed mobile sessions.

## Priority roadmap

**P0 — decisions before heavy production**
- Confirm supported Unreal/Pixel Streaming version pair.
- Establish a reproducible Windows/cloud build machine and successful Editor compile.
- Define the backend trust boundary and activity anti-replay model.
- Set a vertical-slice performance target and initial session topology.

**P1 — first playable slice**
- Grand Juice Hotel exterior + lobby + one interior.
- Character movement, interaction, mobile HUD.
- Two-player dedicated-server test.
- One complete server-validated activity.
- Durable profile/wallet transaction proof.
- First packaged Pixel Streaming proof on a phone.

**P2 — city expansion**
- Boardwalk/marina and adjacent street.
- First activity cluster.
- World streaming/HLOD and asset budgets.
- Social features and moderation foundations.

**P3 — scale and live operations**
- Session/shard orchestration and matchmaking.
- Load tests and regional hosting strategy.
- Events, analytics, moderation operations, recovery/rollback tooling.
- Expand toward 250–800 concurrent users only after measured capacity and cost tests.

## Sources

- Epic Pixel Streaming Infrastructure version table: https://github.com/EpicGames/PixelStreamingInfrastructure
- Epic dedicated servers: https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-dedicated-servers-in-unreal-engine
- Epic Replication Graph: https://dev.epicgames.com/documentation/en-us/unreal-engine/replication-graph-in-unreal-engine
- Epic Unreal networking overview: https://dev.epicgames.com/documentation/en-us/unreal-engine/networking-overview-for-unreal-engine
- Epic World Partition Data Layers: https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-data-layers-in-unreal-engine
- Epic Pixel Streaming: https://dev.epicgames.com/documentation/en-us/unreal-engine/pixel-streaming-in-unreal-engine
- Epic Lyra sample: https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine
- Epic Gameplay Ability System: https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-ability-system-for-unreal-engine
- Epic UEFN persistence: https://dev.epicgames.com/documentation/en-us/fortnite/persistence-devices-in-unreal-editor-for-fortnite
- Roblox instance streaming: https://create.roblox.com/docs/workspace/streaming
- Roblox player/server reference: https://create.roblox.com/docs/reference/engine/classes/Players

## Honesty / scope note

This document is a research-backed architecture and product gap analysis, not a claim that any recommended system has been implemented or tested. The current branch still has no compiled Unreal build, authored map, durable backend, production activity validation, or deployed Pixel Streaming endpoint.
