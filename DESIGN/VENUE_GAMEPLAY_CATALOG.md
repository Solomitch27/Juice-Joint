# JUICE JOINT CITY — Venue Gameplay Catalog
Version 0.1 | Companion to CITY_GAMEPLAY_BLUEPRINT.md

The rule: a destination must contain a playable verb. A sign, doorway, shop counter or decorative machine is not an activity by itself.

## Boardwalk and coast

### Beach / public promenade
- Core verbs: walk, swim, join a beach game, take photos, meet people, join a public event.
- Repeat loop: discover a rotating beach challenge → participate solo or in a group → earn reputation/cosmetics → return for a new rotation.
- Social: group emotes, beach parties, photo spots, event hosts.
- Build requirement: safe swim volumes, shore transitions, readable beach access and accessible mobile interaction.

### Pier / arcade
- Core verbs: queue, play, compete, challenge a friend, claim a leaderboard reward.
- First minigame candidates: skee-ball, basketball shot timing, reaction game, rhythm/timing cabinet.
- Repeat loop: improve score → earn tickets/arcade reputation → redeem cosmetic prizes.
- Do not fake the game with a button that simply grants currency; input and score must affect the result.

### Marina
- Core verbs: rent a small boat, drive, dock, join a water time trial, take a group cruise.
- Repeat loop: complete route/skill challenge → improve boating skill → unlock cosmetics or better rental classes.
- Later: player-owned boats/yachts, marina slips and hosted cruise events.

## Grand Juice Hotel

- Reception: book a room, check in/out, view reservation, choose room tier and arrival spawn.
- Elevator: physically enter, choose a floor, ride to the selected floor; do not teleport through a menu.
- Suite: enter/exit, change approved furnishings, set lighting, invite friends, set as a temporary spawn point.
- Hotel service loop: guest request → staff/service interaction → quality rating/tip/reputation. This can later become a player job/business role.
- Social loop: invite a group to a suite or rooftop event; host reputation increases through attendance and positive participation.
- Required test: walk from street through lobby, use elevator, enter suite, and return to the street without loading/collision glitches.

## Downtown work and services

### Café / restaurant
- Core verbs: order, prepare, serve, collect tips, sit and socialize.
- First job loop: accept a short shift → receive a small order queue → complete a timed preparation/serving sequence → receive pay and hospitality XP based on accuracy and speed.
- Customer NPCs need believable arrival, queue, table selection, wait, consume and leave behavior.
- Social: players can sit together and place group orders.

### Retail / fashion / barber
- Core verbs: browse, preview, purchase, equip, save outfit/style.
- Repeat loop: collect looks and complete style challenges; unlocks are cosmetic, never pay-to-win.
- Barber/salon interactions should visibly change hair or style, not just deduct currency.

### Garage / dealership
- Core verbs: browse, inspect, test-drive, buy, store, retrieve, repair and customize.
- Ownership loop: purchase → garage storage → customization → drive → join events.
- Vehicle data must be server-authoritative: ownership, garage slot, condition and upgrades.
- Test drive should put the player in an actual vehicle with enter/exit and collision, not a static showroom camera.

## Entertainment district

### Casino
- Core verbs: enter, inspect rules/RTP disclosures, join permitted social casino games, review session history and responsible-play controls.
- Repeat loop: social play and event participation; no real-money wagering in this city foundation.
- Transparency: game rules, RTP methodology and session history should be visible. No misleading claims that a displayed theoretical RTP proves every session outcome.
- Casino interior should connect physically to the city and support spectators/social gathering.

### Nightclub / live venue
- Core verbs: enter, dance, request a song from the approved catalog, join a dance crew, host an event, DJ/perform.
- Host tools: schedule event, set access/guest rules, moderate, start/stop event activities and see attendance.
- DJ loop: build a set from licensed/cleared music → host a session → receive event reputation from attendance and participation.
- Dance crew loop: rehearse timing/formation → perform synchronized routine → earn crew reputation and cosmetics.
- Never imply that a DJ can play any copyrighted track without the appropriate rights.

### Bowling
- Core verbs: select lane, pick ball, aim, set power/spin, throw, score frame, play a full match.
- Repeat loop: improve accuracy and consistency → earn bowling skill and leaderboard placement.
- Multiplayer: lane reservation, turn order, shared scorecard and spectator seating.

### Batting cages
- Core verbs: choose pitch speed, time swing, aim, build a streak.
- Repeat loop: improve timing and contact score → unlock harder pitch patterns and cosmetic gear.
- Accessibility: assist mode and touch-friendly timing window.

### Go-karts / race track
- Core verbs: join queue, select kart class, race laps, drift/brake/steer, compare lap times.
- Repeat loop: time trial → leaderboard → skill progression → new track conditions and kart cosmetics.
- Multiplayer: synchronized start, authoritative lap timing, anti-shortcut checkpoints, server-owned results.
- Vehicle physics must be tested at different frame rates and network latency.

### Skate park
- Core verbs: push, steer, ollie, grind, land, chain tricks.
- Repeat loop: build combos → land cleanly → gain board-sport skill and style reputation.
- First build should prioritize a small, well-tested park with clear collision and trick zones rather than a huge decorative skatepark.

### Cinema
- Core verbs: browse schedule, buy a seat, sit with friends, attend a scheduled screening/event.
- Use original trailers, licensed content or in-game productions; don't embed unlicensed films.
- Social loop: group booking and synchronized showtime.

### DROP ZONE access hall
- Core verb: enter a portal/queue and join a separate competitive session.
- The city is the social/economy hub; DROP ZONE is its own match world with separate rules, matchmaking, and session lifecycle.
- Never build DROP ZONE as a physical neighborhood or a seamless extension of the city map.

## Mountain resort

### Ski / snowboard
- Core verbs: choose gear, board lift, descend slope, carve, jump, land, finish route.
- Repeat loop: complete route challenges → gain mountain-sport skill → unlock equipment cosmetics and more difficult routes.
- Required: slope collision, fall/recovery, lift boarding, route gates, speed control and safe mobile input.

### Hiking / waterfalls
- Core verbs: follow marked trail, discover lookout, complete photo/scenic challenges, reach waterfall.
- Repeat loop: exploration stamps and reputation; group hikes can become scheduled events.
- Navigation: strong landmarks, trail signage and clear route hierarchy.

## Homes and personal identity

### Apartments / houses
- Core verbs: rent/buy, enter, furnish, save layout, set spawn, invite, host.
- Progression: earn or purchase property tiers through transparent in-game economy rules.
- Furnishing must support placement validation, collision, persistence and ownership.
- Social: private invites and permissions; owners control guest access.

### Wardrobe / avatar
- Core verbs: customize appearance, outfits, emotes, poses and saved looks.
- Progression: earned collections and event cosmetics.
- Identity is a core loop, not a single setup screen.

## Civic and convenience services
- Bank/ATM: view balance, deposit/withdraw virtual city currency, transaction history.
- Clinic: recover from activity state effects; no real medical claims.
- Police/fire: civic roleplay and structured emergency events, not random griefing.
- Transit/parking: fast travel only where appropriate; transit stops should still be real navigable places.
- Grocery/pharmacy/phone shop/post office: small purchase, pickup, delivery or collection loops; avoid inert storefronts.

## System dependencies
- Wallet and transaction ledger.
- Player identity, outfits and emotes.
- Skills and reputation.
- Activity definitions, server-validated scoring and cooldowns.
- Vehicle ownership, garages and vehicle state.
- Property ownership, furnishing persistence and access permissions.
- Event scheduling, hosts/moderators and attendance.
- NPC navigation, schedules and service queues.
- Matchmaking/session handoff for DROP ZONE.
- Analytics and abuse detection.

## Delivery order
1. Hotel + one café + one complete timed activity + profile rewards.
2. Vehicle enter/exit + one short driving loop + garage persistence.
3. Boardwalk social space + emotes + group invite + scheduled event.
4. Bowling or batting-cage minigame with full scoring and multiplayer turn order.
5. Apartment suite customization and saved layout.
6. Expand to marina, nightclub, casino, mountain resort and additional districts.
