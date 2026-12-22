# JUICE JOINT CITY — Locked Production Charter

**Status:** Approved production direction  
**Applies to:** Unreal development on `ue5-foundation` and subsequent approved development branches  
**Not authorization to:** merge into `main`, change the live GitHub Pages site, publish a public build, incur paid hosting costs, or replace the current engine/project without explicit approval.

## 1. Product commitment

JUICE JOINT CITY is an original, premium coastal resort social multiplayer world. Its first public-facing test must be a complete, populated, playable experience—not an empty technical demo, static walkthrough, or collection of nonfunctional UI.

The first test slice is intentionally compact:
- Grand Juice Hotel arrival and forecourt.
- Boardwalk and social plaza.
- One working social venue/hub.
- At least one enterable, functional interior.
- Two or three complete, replayable activities.
- A short, polished exploration route with coastline/marina views.
- Clearly identified NPC residents and staff, ambient world activity, and a hosted event cadence.

DROP ZONE remains a separate competitive game environment reached through a gaming hall/activity entry point. It is not physically part of the main city.

## 2. Non-negotiable production rules

1. **Evidence over claims.** A plan, source file, static validator, or successful CI check is not proof of a compiled build, runtime behavior, multiplayer correctness, or device compatibility.
2. **No fake affordances.** A door, vehicle, button, activity, chat control, or feature that looks usable must work or be explicitly marked unavailable/scenery.
3. **Original identity.** Research reference products for quality and usability; do not copy their branding, assets, maps, or protected expression.
4. **Preserve approved direction.** Keep the premium, richly detailed coastal resort identity. Avoid generic placeholder art, emoji-like symbols, flat clip-art, and empty environments.
5. **Server authority.** Never trust client-submitted scores, wallet changes, identity, channel membership, or progression.
6. **Honest population.** Clearly distinguish human players from AI NPCs. NPCs enrich the world; they do not count as human concurrency.
7. **Mobile and accessibility are design requirements.** Touch, keyboard/mouse, and gamepad must be deliberately designed and tested—not assumed from input mappings.
8. **Performance is measured.** The long-term 250 regular / 800 peak ambition is not a capacity claim. Capacity must be measured across actual server/activity instances.
9. **Protect production.** Keep Unreal work isolated from `main` and the live GitHub Pages prototype. No merge, live-site change, or public release without explicit user approval.
10. **No background-work fiction.** Work proceeds in verifiable steps during available sessions. Do not imply continuous work when no execution is running.

## 3. Required work sequence and acceptance gates

### Gate 0 — Full repository and project audit
Inspect all branches relevant to the project, source files, project/plugin configuration, build scripts, tests, assets, references, documentation, and current prototype. Identify compile blockers, incomplete systems, duplicated/obsolete work, missing assets, engine compatibility risks, and external dependencies.

**Acceptance evidence:** inventory with file/commit references; build environment requirements; prioritized defect/gap register; no unverified assumptions represented as facts.

### Gate 1 — Deep research and side-by-side comparison
Compare relevant reference games and technical approaches for world design, district density, landmarks, contextual interactions, activity loops, NPC life, UI, accessibility, online architecture, browser delivery, and operating cost. Include current official engine/platform documentation and credible implementation evidence.

**Acceptance evidence:** dated source register; comparison matrix; annotated visual references/screenshots where legitimately available; explicit decisions, tradeoffs, and unresolved questions.

### Gate 2 — Original visual and technical standards
Translate the research into a JUICE JOINT CITY art direction, district plan, scale guide, lighting/material standards, character/animation direction, UI system, interaction rules, audio direction, performance budgets, and content rules.

**Acceptance evidence:** approved visual/technical bible and a representative visual target. Do not treat generated concept art as an implemented game asset or level.

### Gate 3 — First playable city district
Build and save a real Unreal map with the hotel arrival, boardwalk/plaza, social hub, working interior, and short exploration loop. Implement collision, navigation, lighting, wayfinding, interaction prompts, and working transitions. Every visible interactive element must have a real behavior.

**Acceptance evidence:** successful Unreal Editor compile/open; saved map; recorded in-editor and packaged runtime walkthrough; no critical placeholder affordances.

### Gate 4 — Complete player experience and gameplay loops
Finish movement/camera, interaction, onboarding, map/wayfinding, activity UI, at least two or three playable activities, results, rewards, progression, and persistence. Activity results and rewards must be computed/validated by trusted server logic.

**Acceptance evidence:** a new player can join, understand the controls, find and complete an activity, receive a verified result, retain progress after reconnect/relaunch, and find the next destination.

### Gate 5 — Living world
Implement performant NPC routines, greeters, venue/activity staff, pedestrians, ambient world motion, points of interest, and scheduled host-led events. NPCs must be visibly identified as AI and must not block player paths or gameplay.

**Acceptance evidence:** recorded low-population and busy-scene walkthroughs; NPC behavior and crowd/navigation checks; CPU, memory, frame-time, and network measurements.

### Gate 6 — Secure multiplayer and social systems
Implement authenticated identity, session lifecycle, server-authoritative state, persistence, reconnect, parties/presence, scoped text channels, moderation, mute/block/report, and voice only after its full bridge is proven. Nearby, Party, and Team communication must be correctly scoped and isolated.

**Acceptance evidence:** at least two independent clients/accounts; synchronized identity/movement/activity; disconnect/rejoin; verified persistence; text moderation checks; two-client voice tests with channel isolation and no cross-instance leakage. If voice is not proven, it remains disabled and is described honestly.

### Gate 7 — Delivery-path and device bake-off
Compare the current Unreal/Pixel Streaming route, a separate newer-engine browser experiment where supported, and packaged native-client options. Test desktop and target Android browser/device paths, touch, gamepad, permissions, reconnect, latency, visual quality, and cost. Match the Pixel Streaming Infrastructure branch to the engine version.

**Acceptance evidence:** reproducible build/deployment notes; device/browser test matrix; latency, frame-time, bandwidth, and stability results; hosting/cost estimate; documented delivery decision. Experimental web support must not be treated as production-ready without passing the same gates.

### Gate 8 — Security, load, and hosted test rehearsal
Run staged tests with 2 clients, then 4–8, then 12–20 invited human participants as stability allows. Exercise moderation, abuse reporting, server authority, reconnect, performance, and host-led event flow. Do not infer 250–800 capacity from these tests.

**Acceptance evidence:** test reports, crash/defect log, measured server/client metrics, resolved blocker list, rollback plan, staffed event runbook, participant feedback, and explicit go/no-go decision.

## 4. Delivery and review discipline

- Work in small, reviewable commits on the isolated Unreal branch or a clearly named experiment branch.
- Do not silently upgrade the current UE 5.6 project. Engine/version experiments happen on separate branches with matched plugins/infrastructure and a compile/runtime comparison.
- Never add an API integration based only on a documentation signature; verify exact engine/plugin version and compile it.
- Do not claim controls, voice, persistence, NPCs, streaming, or multiplayer work until exercised in a running build.
- Preserve the current live site and `main` branch unless the user explicitly authorizes a change.
- At each gate, report: what changed, exact branch/commit, what was actually run, evidence/results, known failures, and the next blocking dependency.
- If a task depends on Unreal Editor, a physical device, paid cloud service, credentials, or a human tester unavailable in the environment, state that dependency and prepare a reproducible test rather than fabricating a result.

## 5. Current baseline (must be re-audited)

The Unreal foundation is a UE 5.6 C++ scaffold with character/input, interaction, activity, player-state, and settings work. Existing static validation has passed, but no Unreal Editor compile/package or physical-device test has been established. The repository has no verified authored playable city map, production backend/persistence, deployed multiplayer service, complete NPC population, or proven browser voice-provider bridge.

The current project is therefore **not test-ready**. The first action under this charter is Gate 0, followed by Gate 1 and Gate 2; implementation should begin as soon as the audit establishes the safe, highest-value path.

## 6. First-test definition of done

A first invited test is only approved when:
- A packaged, reproducible build launches reliably.
- The authored first district is visually coherent and navigable.
- At least two independent human players can join the same session and interact.
- At least two complete activities work end-to-end with server-validated results.
- Progress survives disconnect/rejoin and the agreed persistence test.
- NPCs and ambient life make the district feel occupied without misrepresenting AI as humans.
- Controls pass the agreed desktop, mobile, and gamepad acceptance paths.
- Text safety/moderation works; voice is proven end-to-end or remains off.
- Performance, stability, and hosting behavior are measured at the tested concurrency.
- A human host can run the test event and gather feedback.
- Known limitations are disclosed and there are no unresolved critical blockers.

**A smaller, genuinely working city is preferable to a huge unfinished city.**
