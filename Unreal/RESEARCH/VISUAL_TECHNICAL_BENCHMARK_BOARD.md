# JUICE JOINT CITY — Visual & Technical Benchmark Board

**Living reference board**  
**Branch:** `ue5-foundation`  
**Last research pass:** 2026-12-22  
**Rule:** references are study material, not assets to copy. JUICE JOINT CITY must retain an original identity.

This board keeps visual examples and production lessons beside an honest snapshot of the repository. Update the **Our build today** section only when evidence changes (committed content, successful compile, playable test, screenshot, or measured result).

---

## 1. Visual reference wall

### Coastal city, beach, pier and amusement waterfront — GTA V / GTA Online

![GTA V coastal beach and city](https://rockstarintel.com/wp-content/uploads/2022/03/FOsyCxvXMAQg07s-1-scaled.jpg)

**Study:** coastline composition, road-to-water relationship, distant skyline, watercraft scale, beach depth and how a city reads from the shoreline.

**Bring into JJ City:** curved coast, beach, boardwalk, marina and entertainment pier should read as one connected resort destination. Give the player a recognizable view from the beach toward the city and mountains.

**Do not copy:** Los Santos layout, landmarks, logos, characters or proprietary art.

Sources:
- Rockstar — [GTA Online Freemode Basics](https://www.rockstargames.com/gta-online/guides/7772)
- Rockstar — [GTA Online world and activities overview](https://www.rockstargames.com/newswire/article/k49a58878okoak/some-more-details-on-grand-theft-auto-online.html)

### Waterfront neighborhood and pedestrian promenade — The Sims 4: San Sequoia

![San Sequoia waterfront neighborhood](https://sims4.cz/images/svet/San_Sequoia/Anchorpoint_Wharf_01s.jpg)

**Study:** human-scale storefronts, promenade width, seating, planting, color blocking, pedestrian routes and the way a waterfront neighborhood mixes residential and commercial uses.

**Bring into JJ City:** the boardwalk needs reasons to slow down—cafés, shopfronts, benches, lighting, small events and clear entrances. Buildings should have distinct silhouettes and readable ground floors.

**Do not copy:** Sims art style or the exact San Sequoia street plan. Our target is a more grounded, premium, photoreal resort look.

Additional view: [San Sequoia seaside promenade](https://www.simtimes.de/bilder/2023/02/sims4-zusammen-wachsen-welt8.jpeg)

Source: EA — [The Sims 4 features: homes, worlds and venues](https://www.ea.com/games/the-sims/the-sims-4/features)

### Unreal environment quality and worldbuilding — Fortnite / Epic

![Fortnite UE5 environment](https://img.edc-cdn.net/imgproxy/GOybEv2SOCgjjFuXahELh1cZypEpMLlnK39rUtvCsl4/filename%3Aisland-center.png/resizing_type%3Afit/width%3A0/height%3A0/aHR0cHM6Ly9kMWl2N2RiNDR5aGd4bi5jbG91ZGZyb250Lm5ldC9kb2N1bWVudGF0aW9uL2ltYWdlcy80MTlhNDNkMy1kNDkxLTRkM2ItODI4My1iODI4YzViZDAwOGUvaXNsYW5kLWNlbnRlci5wbmc)

**Study:** terrain readability, foreground/midground/background separation, silhouette, material response, lighting, vegetation density and visual clarity at gameplay distance.

**Bring into JJ City:** every district needs a strong long-range landmark; the mountain ridge should frame the skyline; roads and pedestrian routes must remain readable under attractive lighting.

**Do not copy:** Fortnite's stylized proportions, branded locations or battle-island layout.

Sources:
- Epic — [Fortnite UE5 rendering features](https://www.fortnite.com/news/drop-into-the-next-generation-of-fortnite-battle-royale-powered-by-unreal-engine-5-1)
- Epic — [Lyra sample game](https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine)

### Premium coastal resort architecture — Unreal Engine environment study

![Coastal resort architectural visualization](https://mir-s3-cdn-cf.behance.net/project_modules/1400/1f94d1164311911.69240c5a7ecf6.png)

**Study:** resort massing, pool-to-beach relationship, curved architecture, planted courtyards and the way a hotel can act as a destination rather than a generic box.

**Bring into JJ City:** Grand Juice Hotel should be a signature landmark with a memorable arrival court, visible pool/terrace composition, layered wings and a clear connection to the beach and promenade.

**Caution:** this is an architectural visualization reference, not a gameplay benchmark. We must test walkable routes, interiors, sightlines and player density in-engine.

Source: [Hotel Mackay architectural visualization](https://www.behance.net/gallery/164311911/HOTEL-MACKAY)

---

## 2. Technical references to keep beside the build

| Reference | What we inspect | Production decision for JJ City |
|---|---|---|
| [Epic Lyra sample](https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine) | Modular gameplay features, multiplayer patterns, input, animation, UI and sample maps | Borrow architecture and implementation patterns; do not assume Lyra is a turnkey open-world game |
| [Epic Replication Graph](https://dev.epicgames.com/documentation/en-us/unreal-engine/replication-graph-in-unreal-engine) | Spatial relevancy, actor grouping, per-client replication cost | Plan replication around zones and relevance; capacity must be load-tested |
| [Epic World Partition](https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-in-unreal-engine) | Distance-based cell streaming, Data Layers, HLODs and level instancing | Evaluate for a larger coast-to-mountain map after a small playable slice exists |
| [Roblox Instance Streaming](https://create.roblox.com/docs/workspace/streaming) | Faster joins, memory management, predictive streaming and distant LOD | Use the same design principle: players should load what matters near them, not the whole world |
| [Roblox Data Stores](https://create.roblox.com/docs/cloud-services/data-stores) | Persistent identity and player data patterns | Persistent wallet/inventory needs transactional, server-owned storage—not client-trusted values |
| [GTA Online Freemode](https://www.rockstargames.com/gta-online/guides/7772) | Open-world destinations, businesses, social hubs, properties and map navigation | The city must be a usable social hub, not just scenery |
| [The Sims 4 features](https://www.ea.com/games/the-sims/the-sims-4/features) | Custom homes, neighborhoods, venue identity and social activities | Build meaningful interiors and social spaces, not inaccessible facades |
| [Pixel Streaming overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/overview-of-pixel-streaming-in-unreal-engine) | Remote rendering, WebRTC, browser input, signalling and stream delivery | Measure latency, bandwidth, GPU session cost, reconnect and touch usability |
| [Pixel Streaming Infrastructure](https://github.com/EpicGames/PixelStreamingInfrastructure) | Engine-version branches, frontend/server compatibility, SFU and signalling services | Pin the exact compatible branch; avoid mixing versions |

### Engine-version decision — important new finding

The repository currently declares **Unreal Engine 5.6** in `Unreal/JuiceJointCity.uproject`.

Epic announced **Unreal Engine 5.9 on December 10, 2026**. UE 5.9 adds an experimental WebAssembly/WebGPU browser target for code-based projects and source builds, while Pixel Streaming remains a separate remote-rendering path. This is worth testing as an alternative, not treating as production-ready or silently switching the project.

The official Pixel Streaming Infrastructure repository currently lists UE 5.8 as Current, UE 5.7 as Supported and UE 5.6 as End of life in its README. The current 5.9 release therefore creates a version-selection decision:
1. Keep 5.6 only long enough to establish a reproducible baseline.
2. Evaluate a separate 5.8 branch for the currently listed Pixel Streaming infrastructure.
3. Evaluate 5.9 Web platform experimentally in a separate branch.
4. Compare compile success, browser support, mobile input, visual quality, latency, GPU cost and deployment complexity.
5. Do not merge an engine upgrade into the active foundation until those gates pass.

Sources:
- Epic — [UE 5.9 is now available](https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available)
- Epic — [UE 5.9 release notes](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-5-9-release-notes)
- Epic — [Pixel Streaming Infrastructure version matrix](https://github.com/EpicGames/PixelStreamingInfrastructure)
- Epic — [Pixel Streaming infrastructure documentation](https://dev.epicgames.com/documentation/en-us/unreal-engine/pixel-streaming-infrastructure)

---

## 3. Our build today — verified repository evidence

**Repository:** [Solomitch27/Juice-Joint](https://github.com/Solomitch27/Juice-Joint)  
**Branch:** [`ue5-foundation`](https://github.com/Solomitch27/Juice-Joint/tree/ue5-foundation)  
**Project descriptor:** [JuiceJointCity.uproject](https://github.com/Solomitch27/Juice-Joint/blob/ue5-foundation/Unreal/JuiceJointCity.uproject)

| Area | Verified state | Compared with reference target |
|---|---|---|
| Engine/project | Project descriptor declares UE 5.6; Enhanced Input and Pixel Streaming plugins enabled | Needs engine/version gate before production |
| Character | Third-person character C++ foundation and replicated sprint | Movement foundation only; no visual animation quality review yet |
| Interaction | Trace/interface and server-side range/line-of-sight checks | Foundation only; needs interaction UI, authored targets and multiplayer tests |
| Activities | Activity framework and server award path exist | No complete authored activity loop verified |
| City geography | Runtime graybox generator source added for coast, beach, boardwalk, marina, roads, hotel mass, plaza, market, residences and mountain silhouette | Layout concept only; not an authored map |
| Content folder | No `Unreal/Content` directory exists on this branch at the time of inspection | No authored terrain, meshes, materials, textures, foliage, audio or map assets verified |
| Level | No authored `.umap` level exists in the inspected project tree | Not yet a playable city |
| Grand Juice Hotel | Design direction exists; generator includes a simple placeholder volume | No exterior model, interior, floor plan or functioning hotel interactions |
| Vehicles/NPCs | No implementation verified | Not built |
| Persistence | No production persistence backend verified | Not built |
| Multiplayer scale | Basic replicated classes exist; no load test | No proven concurrency target |
| Browser delivery | Plugin/config and deployment guide exist | No deployed Pixel Streaming session or mobile test |
| Visual quality | No current Unreal viewport/gameplay screenshot exists in the branch | Cannot honestly score visual parity yet |

**Current evidence ceiling:** source files and static validation. No Unreal Editor compile, map load, Play-In-Editor session, packaged build or Pixel Streaming session has been verified.

The runtime blockout generator is not a screenshot of a finished city. It creates primitive graybox blocks when placed in a level. Its job is to test geography and scale before art production.

---

## 4. Side-by-side quality gates

Use this table every time a district or venue is reviewed. A feature is not marked complete just because an asset exists.

| Review dimension | Reference benchmark | JJ City acceptance test |
|---|---|---|
| Skyline / silhouette | Recognizable from a distance | Beach, hotel, marina and mountain ridge each have distinct silhouettes |
| Coastline | Natural shoreline, readable water depth and beach transition | Curved coast, walkable sand, promenade and marina read as one connected place |
| Streets | Clear hierarchy and believable block spacing | Main boulevard, neighborhood streets, pedestrian paths and service access are distinct |
| Architecture | Layered façades, believable materials, varied rooflines and signage | No repeated box buildings as final art; every hero venue has a custom façade |
| Interiors | Purposeful rooms, lighting, furniture, sound and routes | Player can enter the venue and complete its core interaction loop |
| Social density | People naturally gather at destinations | Spawn, plaza, hotel lobby and boardwalk support visible social gathering |
| Interaction | Clear affordance and immediate feedback | Every advertised activity can actually be started, completed and exited |
| Performance | Stable frame time and responsive controls | Measured client/server budgets and mobile streaming tests |
| Persistence | Progress survives reconnects | Wallet, inventory and progression reconcile after disconnect/rejoin |
| Visual identity | Cohesive art direction | Premium photoreal coastal resort style, not generic placeholder art |

### Scoring method

Score each reviewed category from 0–4:
- **0 — Absent:** no implementation.
- **1 — Blockout:** rough geometry or design notes.
- **2 — Prototype:** present and testable, but incomplete.
- **3 — Polished slice:** authored, playable and reviewed against acceptance tests.
- **4 — Production-ready:** tested across target devices, multiplayer conditions and performance budgets.

A score of 3 or 4 requires an evidence link: screenshot/video, test report, build artifact or measured telemetry. No evidence, no score inflation.

---

## 5. What we build next

1. **Engine/version spike:** compare 5.8 + matching Pixel Streaming infrastructure against 5.9 experimental web build in separate branches. No migration until both are compiled.
2. **Coastal district blockout map:** create a real level with landscape, curved beach edge, road corridors, hotel placement, plaza, marina and mountain sightline.
3. **Hotel hero slice:** authored exterior, lobby, reception, one lounge/social floor and one premium suite.
4. **Visual proof captures:** fixed camera positions from beach toward hotel, boardwalk toward marina, hotel arrival court, hotel lobby and mountain-facing boulevard.
5. **Side-by-side review:** use the same camera angle and time-of-day targets where possible; compare composition, material richness, lighting, density, readability and player-scale details.
6. **Playable proof:** compile, launch, walk, enter the hotel, interact, reconnect and test with multiple players.

## 6. Visual capture protocol

When the first Unreal map exists, save captures in:
`Unreal/RESEARCH/CAPTURES/`

Use stable camera labels:
- `01_Coast_To_Hotel`
- `02_Boardwalk_To_Marina`
- `03_Hotel_Arrival_Court`
- `04_Hotel_Lobby`
- `05_Mountain_Boulevard`

For each capture, record:
- commit SHA and engine version
- map name and camera location/rotation
- time of day and weather
- scalability preset and output resolution
- whether the shot is editor viewport, PIE, packaged build or Pixel Streaming

This makes comparisons repeatable instead of relying on memory or flattering one-off screenshots.

---

## Research update log

### 2026-12-22
- Added official Epic Lyra, Replication Graph, World Partition and Pixel Streaming references.
- Added Roblox streaming and persistence references.
- Added GTA Online and Sims 4 social-world references.
- Added visual study examples for coastal gameplay spaces, waterfront neighborhoods, Unreal terrain and resort architecture.
- Identified the UE 5.6 / Pixel Streaming infrastructure version-status issue and UE 5.9 experimental web target as an engine decision gate.
- Audited the current branch and confirmed there is no Content directory or authored map at this point.
