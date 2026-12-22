# JUICE JOINT CITY — Gameplay Blueprint
Version: 0.1 | Status: foundation design | Reference research: December 2026

## Product definition
JUICE JOINT CITY is a persistent-feeling coastal resort town built around player identity, social life, exploration, skills, businesses, homes, vehicles, and activities. It is not a city-sized lobby and not a collection of decorative buildings. Every major destination must support a repeatable player action, a social reason to visit, and a progression or story outcome.

DROP ZONE is a separate competitive game environment. Players enter it through a gaming hall/portal, then load into a separate match/session. It is not a physical district in the city.

## What the reference games teach us
| Reference | Proven play pattern | What we adapt | What we do not copy |
|---|---|---|---|
| GTA Online | Free-roam discovery; vehicles; properties; businesses; jobs; races; heists; ambient events; social hubs | A city where travel, ownership, work, events and friends connect into one loop | Criminal theme, map, missions, characters or branded assets |
| The Sims 4 | Contextual interactions; relationships; skills; careers; aspirations; mood/emotion; routines; multitasking | Meaningful venue interactions, player goals, skill progression, relationships and personal spaces | Needs micromanagement that becomes chores; Sims characters/assets |
| Fortnite / UEFN | Clear traversal flow; readable landmarks; points of interest; quests/NPCs; creator-style activities; density discipline | Strong district navigation, discoverable activities, event spaces and clean sightlines | Fortnite map, art, characters or proprietary mechanics |
| Xadu Vice City | Public concept emphasizes coastal luxury, nightlife, clubs, DJs, vehicles, fashion, private spaces and reputation | Premium coastal social-life tone and a strong nightlife identity | Treating concept/promotional material as proof of a released playable system |

Research grounding: Rockstar's GTA Online feature and property guides; EA's Sims 4 official gameplay and skill guides; Epic's Fortnite level-design guidance; Xadu Vice City's own public status page. Xadu currently states public playable access is not open, so it is a concept reference only.

## Core player loops
1. **Explore → discover → participate → earn → personalize → return.** Landmarks and district signage point players toward useful activities. Activities pay currency, reputation, cosmetics, skill XP, or access.
2. **Social life → meet → build a connection → group activity → recurring event.** Emotes, parties, group invitations, clubs, crews and scheduled city events should make social play valuable without forcing it.
3. **Work / business → serve customers or complete contracts → improve the business → unlock services and status.** Businesses must have gameplay, not just an ownership badge.
4. **Home → decorate → invite friends → set spawn → collect lifestyle rewards.** Apartments and hotel suites are personal spaces, not menu-only purchases.
5. **Skill → practice → measurable improvement → new challenge / cosmetic / role access.** Skills include driving, fitness, board sports, social, performance, hospitality and business.

## District plan
- **Coast & Boardwalk:** beach, pier, shops, restaurants, arcade, cinema, public events and the first onboarding route.
- **Marina:** boats, rentals, fishing/water activities, yacht events and waterfront social spaces.
- **Downtown:** civic services, shopping, cafés, jobs, apartments and transit.
- **Grand Juice Hotel:** reception, guest services, elevator, rentable suite, room customization and hosted events.
- **Entertainment District:** casino with transparent RTP, clubs, bowling, batting cages, go-karts, skate park and DROP ZONE access hall.
- **Residential Hillside:** homes, garages, neighborhood parks and quiet social spaces.
- **Mountain Resort:** ski lifts, slopes, lodge, hiking routes and waterfalls; target in-game drive of roughly 10–15 minutes from the coast.
- **Emergency / civic services:** clinic, police, fire, post office, bank/ATM and transit.

## Venue acceptance rule
A venue is not "done" when its exterior exists. It must have:
- A readable entrance and physically navigable interior.
- At least one complete, testable activity or service loop.
- Clear feedback for action, result, reward and cooldown/availability.
- A reason to return (skill, daily rotation, social event, collection, ownership or progression).
- Keyboard/controller and touch interaction plans.
- Performance budget and collision/navigation validation.

## First vertical slice — prove the game, not the whole city
**Playable slice:** one boardwalk street, Grand Juice Hotel exterior + real lobby + elevator + one suite, one walk-in shop/café, one activity venue, one drivable vehicle, one ambient NPC routine, one complete player profile/progression loop, and a second networked player.

Acceptance tests:
1. Spawn, move, look, jump, sprint and interact reliably on keyboard/controller; define touch UI before mobile acceptance.
2. Walk through real doorways; no teleport-only entrances; interior/exterior collision and navigation agree.
3. Enter hotel, check in, ride elevator, enter suite, leave suite and return outside without scene glitches.
4. Complete one activity with a scored result; server validates reward; profile updates and persists.
5. Drive a vehicle through the street; enter/exit; collision and camera remain stable.
6. Two clients see each other and receive the same authoritative activity/event/profile state.
7. Reconnect and recover saved profile and owned items.
8. Test low/medium/high scalability settings and a mobile-control prototype.

## Systems architecture
- **Server-authoritative economy and progression:** client requests actions; server validates eligibility, cooldown, score, rewards and ownership. Never trust client-submitted cash or inventory.
- **PlayerState:** replicated public session identity, wallet balance, reputation, skill levels and current activity state.
- **GameState:** shared event state, city announcements and public activity schedule.
- **GameMode:** server-only rules, spawn policy, session rules and validation.
- **Character + interaction component:** movement, camera, interaction trace and server-validated interaction.
- **Data-driven venues/activities:** venue definitions describe activities, requirements, rewards, cooldowns and skill categories; avoid hardcoding every shop.
- **Persistence:** account/profile/inventory/property records belong in a backend service; SaveGame is only a local development fallback, not the production authority.
- **World streaming:** district cells and interiors load by relevance. Instanced venues and event spaces prevent every player from forcing every interior to remain active.
- **Observability:** log activity starts/completions, reward grants, failed validations, disconnects, server frame time and network latency.

## Multiplayer reality check
The ambition of about 250 regular players and peaks near 800 is a capacity target, not a proven promise. World Partition streams world content; it does not automatically make one server handle hundreds of active players. Plan for authoritative dedicated servers, zone/venue instances, matchmaking, persistence, load tests and operational monitoring. Measure concurrent players per server with real AI, vehicles, interiors and event load before setting shard sizes.

## Visual production rules
- Use real modular architectural kits, PBR materials, glass, trim, decals, signage, lighting, landscape and authored interiors.
- Establish one art direction and material library before mass-producing buildings.
- Build roads, coast, skyline and district silhouettes as a coherent whole, then refine individual venues.
- Use Nanite/Lumen only where supported by the target hardware; create mobile scalability tiers, LODs/HLODs, baked or cheaper lighting alternatives, occlusion and streaming.
- No emoji symbols, generic flat clip-art, placeholder box buildings presented as finished art, or fake "photorealistic" claims.
- Use original game-specific signage, logos, props and characters.

## Technical decision
The existing GitHub Pages Three.js page is a movement/blockout experiment. It is not a credible route to the visual target. The new foundation is an Unreal Engine 5 C++ project scaffold, with gameplay separated into framework classes and server-authoritative interaction. This scaffold is not yet an editor-tested or packaged game; the next step requires an Unreal-capable workstation/cloud workstation and authored 3D assets.

## Research links
- Rockstar GTA V / GTA Online: https://www.rockstargames.com/gta-v
- Rockstar GTA Online properties: https://www.rockstargames.com/gta-online/guides/k329
- EA The Sims 4 gameplay: https://thesims-api.ea.com/game-info/powerful-creative-tools
- EA The Sims 4 skills: https://help.ea.com/en/articles/the-sims/the-sims-4/skills/
- Epic Fortnite level design: https://dev.epicgames.com/documentation/fortnite/level-design-best-practices-in-fortnite-creative
- Xadu Vice City status/concept: https://xvcgame.com/en
- Unreal Gameplay Framework: https://dev.epicgames.com/documentation/unreal-engine/gameplay-framework-in-unreal-engine
- Unreal World Partition: https://dev.epicgames.com/documentation/unreal-engine/world-partition-in-unreal-engine
- Unreal Networking: https://dev.epicgames.com/documentation/unreal-engine/networking-overview-for-unreal-engine
- Unreal Pixel Streaming: https://dev.epicgames.com/documentation/unreal-engine/pixel-streaming-in-unreal-engine
