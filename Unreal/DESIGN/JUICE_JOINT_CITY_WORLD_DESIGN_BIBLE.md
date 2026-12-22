# JUICE JOINT CITY — World & Game Design Bible

Status: Proposed production design baseline  
Branch: ue5-foundation  
Scope: Original fictional coastal resort city; not a recreation of any real city or copyrighted game world.

## 1. The promise

JUICE JOINT CITY is a living coastal resort destination where players arrive as themselves, meet people, explore distinct neighborhoods, build a reputation, discover activities, personalize their lives, and return for social moments and evolving events.

It should feel like a place—not a menu with a 3D background.

**Player fantasy:** "I have a place here. My friends know me. There is always somewhere to go and something worth doing."

### Five pillars
1. **A place worth exploring:** a compact, recognizable coast-to-mountain setting with memorable silhouettes, real sightlines, inviting interiors, and a strong sense of arrival.
2. **Social by default:** friends, parties, public gathering spots, shared activities, expressive avatars, and opt-in communication are core systems.
3. **Play, don't pretend:** every advertised activity has real controls, rules, feedback, outcomes, and replay value.
4. **Progress that belongs to the player:** identity, cosmetics, achievements, collections, reputation, and permitted property progression persist.
5. **Trust is part of the product:** server-authoritative rewards, transparent rules, moderation, privacy controls, and separation between social play and competitive outcomes.

## 2. World identity and boundaries

- Medium-sized, carefully composed resort city—not an endless metropolis.
- Curved coastline, beach, boardwalk, marina, downtown, Grand Juice Hotel, entertainment district, residential pockets, and a mountain backdrop with ski resort, trails, and waterfalls.
- Mountain resort should feel nearby: roughly 10–15 minutes of in-game travel from the beach/hotel core, subject to final road layout and traversal tuning.
- DROP ZONE is a separate competitive world/session entered through a gaming hall or similar city destination. It is not a physical neighborhood in the city.
- No alcohol-based venues or alcohol gameplay. Cannabis-related businesses and designated social spaces may exist as fictional locations, subject to platform policies; no real-world purchase or use functionality.
- No breeding, babies, or child-rearing systems.
- Original district names, brands, signage, characters, and visual assets.

## 3. Player journey

### First 10 minutes
1. Arrival: a cinematic but skippable coastal approach and a clear enter-city moment.
2. Identity: confirm avatar, display name, input preferences, accessibility, and privacy defaults.
3. Orientation: point out Grand Juice Hotel, boardwalk, transport, activity directory, and social controls without a forced long tutorial.
4. First social contact: show nearby public activity and offer a low-pressure shared activity or greeting.
5. First meaningful action: enter the hotel, use reception/destination board, and complete one short activity.
6. First reward: server confirms the result and explains what was earned and where it was recorded.
7. Return hook: show an event, cosmetic goal, friend invite, or next destination.

Never force voice chat, public text chat, spending, or competitive play during onboarding.

### Normal 30-minute session
- Check the city/event board.
- Meet a friend or join a public gathering.
- Travel to a destination.
- Play one or more short activities.
- Earn skill, reputation, or cosmetic progression through understandable rules.
- Discover a place or collect a memory/achievement.
- Invite a friend or save a plan for next time.

### Long-term return reasons
- Rotating city events and seasonal environmental changes.
- Skill mastery and fair activity leaderboards.
- Cosmetics, décor, photo moments, and achievements.
- Player-personalized spaces after persistence and moderation are ready.
- Friends, groups, clubs/crews, scheduled meetups, and community challenges.
- City-wide goals that change decorations or unlock events without invalidating player progress.

## 4. City composition

### Coastal edge
- Curved beach and promenade.
- Boardwalk with food, shops, arcades, public seating, street performers, and event pockets.
- Marina with docks, boats as scenery or future transport, waterfront venues, and a public plaza.
- Beach access, lifeguard/rescue dressing, showers, changing facilities, and viewpoints.

### Central resort core
- Grand Juice Hotel as the primary orientation landmark.
- Downtown streets with retail, cafés, restaurants, services, and gathering spaces.
- Transit, parking, and vehicle pickup points.
- Casino/social gaming venue with transparent game information and responsible-play controls where applicable.

### Entertainment district
- Amusement park and water park.
- Cinema, bowling, go-karts, batting cages, skate park, paintball arenas, and race track.
- Each playable venue needs a visible entrance, queue/party rules, activity host or kiosk, duration expectation, and clear return route.

### Residential and services
- Apartments and neighborhood streets.
- Grocery, pharmacy, bank, phone shop, post office, clinic, police/fire, garages, dealership/rental, barber/salon, and clothing stores.
- Services must have meaningful interactions when advertised as usable. Decorative storefronts must not masquerade as working gameplay.

### Mountain district
- Ski resort, lift base, lodge, trails, waterfalls, overlooks, and roadside stops.
- Mountain visible from the city; city visible from selected mountain viewpoints.

### Street hierarchy
1. Grand promenade: pedestrian-first, broad views, events, landmark lighting.
2. Resort boulevard: hotel, downtown, transit, high footfall, controlled vehicle crossings.
3. District streets: neighborhood retail and services, lower speeds, walkable sidewalks.
4. Destination roads: scenic drive to mountain and entertainment venues.
5. Service lanes: delivery, emergency, maintenance paths.

Avoid a uniform grid. Use memorable curves, elevation changes, plazas, framed views, and a legible main route.

### Landmark hierarchy
- Primary: Grand Juice Hotel, Ferris wheel/amusement skyline, marina, mountain ridge/ski resort.
- Secondary: boardwalk gateway, cinema sign, water park feature, central plaza, waterfall overlook.
- Tertiary: murals, shop signs, bus shelters, sculpture, street furniture.

Primary landmarks need recognizable silhouettes at distance and distinct night lighting.

## 5. Grand Juice Hotel — first vertical slice

The hotel proves architecture, art direction, interaction, social gathering, interior streaming, and a first-session loop in one contained space.

### Arrival sequence
- Coastal boulevard sightline leads to a landscaped porte-cochère.
- Distinctive canopy and original signage.
- Vehicle drop-off, pedestrian path, accessible route, and front-door focal point.
- Warm interior light contrasts with cool coastal dusk/night palette.
- Exterior audio: surf, distant traffic, wind, subtle resort ambience.

### Lobby composition
- Double-height central volume with a custom sculpture or illuminated installation.
- Reception desk where first-time players naturally look.
- Lounge seating in social clusters, not empty rows.
- Concierge/destination board for city activities and events.
- Elevator bank with clear floor labels and access feedback.
- Visible route to the first playable destination.
- Restrooms/service doors can be dressing initially; do not imply inaccessible spaces are open.

### First interaction loop
**Reception:** contextual prompt; concise destination/event directory; pin a destination; invite a party member; request route guidance. Persistent choices/rewards are server validated; local UI preferences can remain client-side.

**First activity:** one activity fully built inside or adjacent to hotel. It has authoritative start state, timer/rules, valid inputs, server-derived result, and clear completion. Reward recorded once with a unique activity session ID. Result explains score, personal best, skill progress, and next action.

### Hotel quality bar
- No placeholder cubes in final presentation.
- Distinct material families: stone/terrazzo, timber, brushed metal, glass, fabric, foliage, water, emissive signage.
- Believable scale and circulation.
- Wayfinding readable at phone resolution.
- Lighting designed for faces and social spaces, not just screenshots.
- Audio zones transition between exterior, lobby, elevator, and activity.
- Networked players remain visible and synchronized.
- Interior content streamable independently where appropriate.

## 6. Activity design standard

Every activity specifies entry point/eligibility, solo/party/public modes, duration/player count, controls/accessibility, rules/failure/restart, server-authoritative scoring, reward formula/caps/anti-farming, spectator/queue behavior, exit route, telemetry, and moderation needs.

| Activity | Core loop | Social hook | Release tier |
|---|---|---|---|
| Arcade/social mini-games | Short, understandable challenge | Easy join/rematch | First candidates |
| Beach/marina | Social gathering, photo moments, optional skill activity | Meetups/events | First city atmosphere |
| Bowling | Aim, release, frames, match | Party lanes, spectators | Later |
| Go-karts | Laps, checkpoints, clean driving | Party races, ghost times | Later |
| Batting cages | Choose pitch, time swing, hit targets | Friend challenges | Later |
| Mini golf | Aim, power, putt, complete holes | Party rounds | Later |
| Ski/snow activities | Lift/trail, carving, gates, skill score | Group runs | Later |
| Paintball | Objective-based team rounds | Teams and spectators | Separate match session |
| DROP ZONE | Competitive ruleset in separate world | Ranked/party matchmaking | Separate world |
| Cinema | Screening/room, synchronized session | Watch parties | Later |

Build one excellent complete activity before a collection of half-finished ones.

## 7. Social systems

### Presence and identity
- Persistent display name and player identity.
- Avatar silhouette, outfit, emotes, earned titles, privacy settings.
- Nearby player list with zone context, not invasive exact tracking.
- Friend/party invites with accept/decline and block controls.
- Party leader can choose activity/destination; members see it and can leave freely.

### Communication
- Moderated proximity text as a first step.
- Voice only with consent, mute/block/report, and age/platform compliance.
- Party chat separate from public/local chat.
- Defaults minimize unsolicited contact.
- Rate limits, spam controls, reporting workflow, moderation audit trail.
- Never expose private account identifiers or precise real-world location.

### Events
- Scheduled events with local-time display.
- Public events may run in multiple instances while sharing event identity and aggregate results.
- Rewards server-issued and auditable.
- No pay-to-win advantage in competitive events.

## 8. Progression and expression

Progression rewards participation and mastery without turning every interaction into a grind.

Tracks:
- City reputation: participation and positive community contributions.
- Activity skills: bowling, driving, racing, snow sports, timing/aim.
- Collections: cosmetics, décor, photo memories, event souvenirs.
- Social milestones: party sessions, hosted meetups, cooperative goals; never reward spam or harassment.
- Exploration: discover landmarks and viewpoints.

Rewards should focus on cosmetics, titles, emotes, décor, access to optional challenges, and personal records. Valuable items/currency require server-side ledger records and anti-fraud controls. Avoid opaque randomized paid rewards; disclose rules and review platform/legal requirements if random rewards ever exist.

Player apartments/personal rooms are later features. Ownership is a backend entitlement, decoration has item limits and safe curated assets, and persistence is versioned. Start with curated furnishings, not user-uploaded content.

## 9. Vehicles and traversal

- Pedestrian movement must feel good before vehicles.
- Distinct modes: walking, sprinting, driving, riding lifts, future transit.
- Rental/dealership/garage access has clear rules.
- Boardwalk remains pedestrian-first; separate fast routes from dense social plazas.
- Ownership waits for persistence, anti-theft/ownership, garage UI, server physics, and recovery.
- Start with a small tuned roster.
- Provide safe vehicle recovery when abandoned or session ends.

## 10. Visual identity and audio

**Core mood:** premium coastal resort, lively and welcoming, with sunlit daytime contrast and rich night lighting.

- Custom illustrated/photorealistic hybrid direction with material detail and purposeful lighting.
- Real building silhouettes and readable storefronts.
- Rich dressing: palms, coastal planting, planters, bollards, railings, benches, bins, signs, streetlights, umbrellas, boats, parked vehicles, public art.
- District palettes vary but share one material and lighting language.
- Avoid generic asset-store sameness, emoji-like icons, flat clip-art, and procedural cube blocks in final-facing spaces.
- Procedural tools may distribute approved assets; artists own composition and final art direction.

District palettes:
- Boardwalk: weathered timber, warm bulbs, sea glass, coastal paint, event accents.
- Hotel: stone, warm brass, dark timber, rich textiles, glass, signature accent lighting.
- Downtown: brick/stone/concrete, storefront color, practical signage, street trees.
- Marina: salt-worn metal, rope, timber, cool water reflections, navigation lights.
- Mountain: alpine timber/stone, cool snow light, warm lodge interiors, trail markers.
- Entertainment: bolder saturated accents with legibility and premium finish.

Build a strong fixed lighting baseline before adding a day/night cycle. Events can use controlled states. Keep faces and navigation readable at night; avoid aggressive flashing and offer reduced-effects options.

Audio includes district ambience, spatial activity sounds, readable interaction feedback, original music identity, volume controls, and visual cues/subtitles for important information.

## 11. Accessibility and mobile-first interaction

- Landscape-first if camera/gameplay requires it; portrait shows a clear rotate prompt.
- Thumb-safe movement/look zones and configurable sensitivity.
- Large interact/jump/sprint/menu/chat targets.
- No required multi-finger gestures.
- Rebindable keyboard/controller controls.
- Text scaling, subtitles, contrast options, color-independent indicators, reduced motion, safe chat defaults.
- UI remains legible without covering center action.
- Reconnect/stream failure states explain what happened and offer retry.
- Test on real Android Firefox and Chrome; desktop success does not prove mobile readiness.

## 12. Launch scope

### First public-quality slice
- One authored hotel exterior and lobby.
- One connected coastal street/plaza segment.
- One complete interactive activity.
- Basic avatar appearance and movement.
- Two or more networked players on a dedicated test server.
- Profile persistence and one auditable reward transaction.
- Mobile-friendly HUD and one verified Pixel Streaming phone session.
- Basic friend/party invite or controlled QA substitute.

### Explicitly not first slice
- Entire city.
- 250–800 players in one instance.
- Full vehicle economy.
- User-generated content.
- Full voice moderation platform.
- Every listed activity.
- DROP ZONE production launch.
- Player property ownership at scale.
- Paid economy/monetization.

These are sequenced, not abandoned.

## 13. Definition of done

A feature is not done because a button exists. It is done when it works end-to-end; behaves with at least two networked players; server validates outcomes and rejects replay; survives reconnect or fails safely; UI works on phone and desktop; has feedback/error states; emits useful diagnostics; and has been tested on target build.

## 14. Product metrics

Track onboarding completion/time to first meaningful activity; time to first social interaction using privacy-preserving aggregation; activity starts/completions/quits/rematches; party invite conversion; return sessions D1/D7/D30; event participation; client/server frame time; RTT, packet loss, replication bytes; stream bitrate/encode latency/reconnect; moderation report resolution; and economy anomalies.

Collect the minimum necessary, disclose practices, and apply retention/access controls.

## Reference principles
- Lyra modular sample and multiplayer patterns: https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine
- Replication Graph: https://dev.epicgames.com/documentation/en-us/unreal-engine/replication-graph-in-unreal-engine
- World Partition: https://dev.epicgames.com/documentation/en-us/unreal-engine/world-partition-in-unreal-engine
- Roblox instance streaming: https://create.roblox.com/docs/workspace/streaming
- Roblox server/client model: https://create.roblox.com/docs/onboarding/developers
- Roblox DataStores: https://create.roblox.com/docs/cloud-services/data-stores

## Scope honesty
This is a proposed product/world design baseline, not an implementation claim. The current Unreal branch still requires a real engine compile, authored map, durable backend, production activity validation, and deployed Pixel Streaming endpoint.
