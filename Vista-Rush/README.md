# VISTA RUSH

**Active game title:** Vista Rush  
**Former working title:** Juice Joint City  
**Project type:** Large-scale Unreal Engine coastal metropolis / open-world experience.

## Creative identity

Vista Rush is an expansive, premium, cinematic coastal city-world. Its visual identity combines two complementary owner-supplied references:

1. A spectacular aerial coastal metropolis at dusk/night: deep ocean, turquoise sheltered bays and lagoons, marinas, illuminated connected roads, distinctive landmarks, resort architecture, and neighborhoods extending into the distance.
2. A bright, colorful, approachable beach-town panorama: a broad sandy beach, lively boardwalk and pier, Ferris wheel, palm-lined streets, walkable storefronts, colorful low-rise architecture, and a dramatic mountain backdrop.

These are complementary layers of one world, not competing styles. The city should have both the breathtaking metropolitan scale and the human-scale charm of a beach town. Players should be able to move from a lively beachfront and family attractions into a spectacular illuminated city, then out toward mountain recreation and quieter scenic districts.

Carry forward the qualities the owner liked in the Novara and Everglow explorations: inviting, aspirational, beautiful, premium, expansive, atmospheric, and full of discovery. Those are mood descriptors, not the project title. The game is named **Vista Rush**.

The world should make players want to enter, explore, find hidden places, take part in activities, and see what lies beyond the next district. It must feel like a connected, living place rather than a resort menu or disconnected collection of minigames.

## World vision

An original fictional coastal metropolis with a beach-and-mountain setting, connected districts, a beautiful waterfront, and varied attractions. The supplied references guide atmosphere, composition, scale, and art direction; they are not literal maps to copy.

### Planned districts and attractions
- Oceanfront neighborhoods, broad beaches, turquoise bays/lagoon, waterfront promenades, boardwalk, pier, Ferris wheel, marina, boats, and scenic viewpoints.
- Colorful, walkable beach-town streets with shops, cafés, plazas, palms, and welcoming low-rise architecture.
- Dense central city, distinctive skyline, luxury towers, resort hotels, neighborhoods, roads, bridges, and recognizable landmarks.
- Mountain region with ski resort, hiking trails, and waterfalls.
- Amusement park and water park.
- Arcades, movie theater, internet café, bowling, skating, batting cages, go-karts, paintball, and other activity venues.
- Restaurants, lounges, shops, gas stations, and social gathering spaces, subject to final content rating and platform rules.
- A separate gaming hall that launches the **Drop Zone** arena. Drop Zone is not physically embedded as a combat arena inside the city map.


## Locked world geography and biome requirement

<badge>Owner-approved / locked</badge>

Vista Rush is **not a fully tropical island**. Its world must be one large, connected coastal-to-alpine region with substantial environmental variety. The coast and snowy mountain wilderness are both major pillars of the world.

### Major connected zones

1. **Coastal metropolis and beach towns:** oceanfront city districts, beaches, turquoise bays and lagoons, boardwalks, piers, marinas, waterfront neighborhoods, resort architecture, entertainment and a recognizable skyline.
2. **Alpine mountain and evergreen wilderness:** a substantial snow-covered mountain range, dense evergreen/pine forests, a major ski resort, ski lifts, snowboarding, snowmobile routes, frozen lakes, mountain cabins and villages, winter roads, hiking routes, waterfalls, wildlife and scenic overlooks. This is a major region with its own identity—not a tiny attraction or distant decorative backdrop.
3. **Natural transition belt:** believable green hills, forested foothills, rivers, lakes, mountain villages, winding scenic highways and changing vegetation/weather as elevation and distance increase. Avoid an abrupt visual jump from tropical beach directly into deep snow.

### World connectivity and travel fantasy

The intended experience is traveling through one coherent region: leave the waterfront, pass through green countryside and evergreen foothills, visit mountain towns, and reach the snowy alpine resort. Roads, trails and points of interest should make the journey itself enjoyable. Distinct local climates and seasonal conditions should feel geographically plausible.

This requirement is approved and locked as a core world-design constraint. Do not reduce the alpine area to a small side activity, omit the evergreen forest belt, or turn the whole setting into a tropical island. Map scale and exact biome boundaries remain subject to technical feasibility and vertical-slice validation, but the coast-to-alpine composition is not optional without explicit owner approval.

## Player experience and systems

- A connected world built for exploration, discovery, travel, social presence, and activities.
- First-person and third-person camera options remain part of the design direction, subject to implementation and usability testing.
- Multiplayer should use connected, appropriately sized game spaces rather than assuming hundreds of players must occupy one monolithic server. Earlier planning discussed accounts, friends, parties, reputation, collections, and events; these remain proposed systems until approved and implemented.
- Server-authoritative validation for multiplayer activities and persistent progression should be evaluated in the technical design.
- Browser/mobile access through Unreal Pixel Streaming was previously explored so players could experience the Unreal world on phones without a local Unreal install. This is a delivery option to validate, not a verified shipping capability.

## Technical and production direction

- Unreal Engine is the intended long-term production direction.
- Multi-platform ambition remains a goal; platform feasibility, input, performance, certification, and streaming constraints must be validated before making promises.
- Early scale targets discussed: approximately **250 concurrent players** with an **800-player peak aspiration**. These are planning aspirations only, not verified capacity or approved architecture.
- Build a genuine vertical slice before calling the world test-ready. The slice should prove spawn, traversal, driving a boulevard, entering a venue such as the Grand Juice Hotel, meeting another player if multiplayer is in scope, reaching the boardwalk, core interactions, art quality, streaming/performance, and intended networking foundation.
- Validate world streaming, networking, performance budgets, content pipeline, and target hardware before expanding the map.
- Keep Drop Zone a separate experience/module with a clear transition from the city.

## Art direction and player feeling

- Premium, highly detailed, cinematic coastal metropolis.
- Strong day-to-night identity; the night reference emphasizes spectacular illuminated city scale, while the beach-town reference emphasizes bright daytime charm.
- Deep ocean blues, luminous turquoise water, warm city lights, lush landscaping, architectural variety, and clear landmark silhouettes.
- A world that feels inviting and exciting to enter, with discovery and activities around every corner.
- Use art-first development: establish environment identity, composition, district mood, and production asset requirements before designing interface around them.

## Development gates

1. Recover and inventory the original Unreal Engine planning documents and references. This brief consolidates the owner's established direction; the original Unreal planning documents still need to be recovered if they are stored elsewhere.
2. Consolidate the approved world vision, districts, player systems, target platforms, player scale, and separate Drop Zone architecture.
3. Produce a technical feasibility plan and representative vertical-slice specification.
4. Establish art direction and asset inventory before production environment construction.
5. Validate performance, streaming, networking, and platform constraints with measurable tests.
6. Obtain owner approval at material design, architecture, budget, and release gates.

## Open questions

- Which platforms are launch-critical versus later targets.
- Whether 250 concurrent / 800 peak remain desired targets after feasibility work.
- Multiplayer modes, persistence, voice/chat, moderation, and privacy requirements.
- Final content rating and which adult-oriented brainstorm concepts are excluded.

## Project boundary

Vista Rush is separate from **Solo & Buhbba's World**, the browser-playable family coastal game. Do not merge their code, assets, roadmaps, rulebooks, player data, or assumptions. Shared ideas require explicit owner approval before transfer.
