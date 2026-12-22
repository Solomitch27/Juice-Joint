# JUICE JOINT CITY — First Test Launch Plan

## Non-negotiable outcome

The first invited test must feel like a small, active social resort town—not an empty technical demo. A player should arrive, understand where to go, encounter activity, meet other people, join something, and have a reason to return.

This is a launch acceptance plan, not a claim that these systems are already implemented. The current Unreal branch is a code foundation; it has no authored playable city map, compiled build, live backend, NPC population, or deployed multiplayer session yet.

## Launch shape: a deliberately small, busy slice

Do not open the entire imagined city as empty space. Open a compact, polished district with visible life and working loops:

1. **Arrival / Grand Juice Hotel forecourt** — clear spawn, welcome signage, orientation prompt, map/wayfinding, and a staffed-feeling reception interaction.
2. **Boardwalk and plaza** — pedestrians, ambient activity, seating, photo/viewpoint moments, storefronts that can be entered or interacted with.
3. **One social hub** — lounge/café-style gathering point with text chat, party formation, voice status, mute/report controls, and a visible activity board.
4. **Two or three genuinely playable activities** — select a small set that can be completed end-to-end, scored authoritatively, rewarded, and replayed. Prefer activities that naturally bring players together.
5. **A short exploration loop** — coastline, marina overlook, and one inland landmark; avoid opening large unfinished districts.

Every visible door, activity marker, vehicle, or interaction must either work or be clearly marked as scenery/coming later. No fake clickable affordances.

## Population: make the city feel occupied honestly

Use three distinct population layers and never misrepresent one as another:

- **Human testers:** the actual invited players. The test is not considered socially validated until multiple independent people can join the same session and interact.
- **NPC residents/staff:** clearly AI-controlled ambient characters with believable routines and useful interactions. They provide life when human concurrency is low; they are not counted as players.
- **Ambient world activity:** moving vehicles, marina activity, environmental animation, announcements, scheduled events, and changing points of interest. These create motion without pretending to be human participants.

NPC roles for the first slice:
- Hotel greeter / information host: welcomes arrivals and points to the activity board.
- Activity hosts: explain rules, start sessions, and direct players to available stations.
- Boardwalk pedestrians: walk between authored destinations, pause at viewpoints, avoid players, and do not crowd doorways.
- Venue staff: provide simple service/menu interactions where the venue is actually functional.
- Event host: announces the next scheduled group activity and gathers participants.

NPCs must have collision/avoidance rules, bounded spawn/despawn zones, server-authoritative state where relevant, and performance budgets. Avoid spawning dozens of expensive full-AI characters just to fill the screen; use distance-based update rates and simpler ambient agents at range.

## A first-session experience that does not leave players stranded

1. Player joins and lands at the hotel arrival point.
2. A short welcome explains movement, interaction, map, chat/voice privacy, and how to find people.
3. The activity board shows what is open now, where it is, estimated duration, and whether it needs a group.
4. A host/NPC guides the player to one simple activity; the player can also skip the guide.
5. Players can join a public group or invite nearby/party members.
6. Completion gives a server-validated result and a visible reward/progression update.
7. The player is directed toward the next social destination or scheduled event.
8. The session ends with a feedback prompt and a clear way to rejoin later.

Keep onboarding skippable after first visit. Do not trap returning testers in a tutorial.

## Live-feeling schedule for a small test window

Run a short, predictable event cadence during staffed test windows:
- At opening: welcome and orientation.
- Every 15–20 minutes: one scheduled group activity.
- Between events: open free-play activities and social gathering.
- At the midpoint: a host-led city tour or cooperative challenge.
- At closing: short feedback round and a clear announcement of the next test window.

A real human moderator/test host should be present during the first sessions. NPC hosts support the flow; they do not replace a moderator.

## Social systems required for the test

- Session/party join and leave flow that can recover from disconnects.
- Nearby player list and clear player identity.
- Text chat with rate limits, mute, block, report, and moderation workflow.
- Voice must be explicitly opt-in, with push-to-talk as default, mic mute, deafen, per-player mute, and channel scope visible. Do not advertise voice as working until the provider and Pixel Streaming microphone bridge are proven end-to-end.
- Party/team membership must be server-owned; no cross-instance chat or voice leakage.
- Basic presence: who is online in this test instance, who is in a party/activity, and whether a player is speaking (only if real voice telemetry supports it).

## Technical gates before inviting testers

### Gate A — playable build
- Unreal project compiles in the selected engine/toolchain.
- Authored and saved test map exists; no reliance on an unverified runtime-only blockout.
- Character movement, camera, interaction, settings, and touch/gamepad/keyboard paths are tested on target devices.
- No placeholder UI that looks functional but is inert.

### Gate B — multiplayer truth
- Two or more independent clients join the same server/session.
- Movement, identity, activity state, rewards, and disconnect/rejoin are verified across clients.
- Server validates activity outcomes; client-submitted scores are not trusted.
- Session capacity is measured, not assumed. The long-term 250–800 user ambition is not a first-test capacity claim.

### Gate C — populated world
- NPC routines and ambient systems run without blocking player movement or interactions.
- NPC count, CPU, frame time, memory, and network cost are measured at spawn, near venues, and during group activity.
- A low-population test still has a purposeful route and ambient life.
- A high-population test does not create crowding, navigation jams, or performance collapse.

### Gate D — social safety and communications
- Text moderation, report/block/mute, and moderator tools are tested.
- Voice is only enabled after browser microphone permissions, HTTPS, authenticated peer mapping, provider routing, and recipient playback all pass on desktop and Android.
- No recording of raw voice by default.
- Privacy and age-appropriate defaults are verified.

### Gate E — hosted browser access
- Pixel Streaming or the separately approved browser delivery path works over HTTPS.
- Test desktop and Android browsers, including Android Firefox.
- Test reconnect, tab background/foreground, network changes, audio permissions, touch controls, and controller input.
- Confirm the chosen Unreal and streaming-infrastructure versions are supported together.

## First cohort and test design

Start with a controlled cohort, not a public open door:
- Internal smoke test: 2 clients.
- Small social test: 4–8 human testers.
- Expanded session: 12–20 only after stability and moderation are proven.

These are proposed test stages, not current capacity guarantees. Recruit actual people in advance and assign a host/moderator. If only one human is online, the environment still has NPCs and activities, but the session must be labeled a solo/low-population test rather than a multiplayer success.

Test roles should include: new arrival, returning player, activity-focused player, social/chat-focused player, mobile player, and controller player.

## What to measure

- Join success rate and time-to-spawn.
- Time from spawn to first meaningful interaction.
- Percentage who find and complete an activity without staff rescue.
- Activity completion, repeat participation, and reward correctness.
- Party formation, chat delivery, voice connection (only if enabled), mute/block/report success.
- Disconnect and rejoin success.
- Human concurrency and NPC count reported separately.
- Frame time, memory, server CPU, bandwidth, stream latency, and crash rate.
- Short post-session feedback: what felt alive, what felt empty, what was confusing, and what they wanted to do next.

## Go / no-go rule

Do not call it a successful first test launch just because the map loads. It is a **GO** only when:
- the authored slice is playable,
- at least two independent human clients can meet and interact,
- the world has a measured ambient/NPC population,
- at least two complete activity loops work,
- moderation and basic social controls work,
- the host can guide a session without manually rescuing every player,
- and performance is acceptable on the agreed test devices.

If any of these fail, run a private technical test and do not describe it as the public/social test launch.

## Current status

This document defines the acceptance target. As of its creation, the repository still needs an authored map, compiled/tested Unreal build, NPC implementation, real multiplayer backend/session deployment, activity scoring hardening, moderation implementation, voice provider and Pixel Streaming mic bridge, and hosted browser deployment. None of those should be reported as complete until verified.
