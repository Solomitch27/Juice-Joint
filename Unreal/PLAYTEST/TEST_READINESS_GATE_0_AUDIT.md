# JUICE JOINT CITY — Test Readiness Gate 0 Audit

**Audit date:** 2026-12-22  
**Branch inspected:** `ue5-foundation`  
**Inspected HEAD:** `cc22db30d1c2ab6e4b0a38afae8a358f839d2906`  
**Decision:** **NOT READY for player testing.** This is a source scaffold plus an Editor-side graybox map generator, not a compiled or launchable test build.

This report records the actual repository inventory and the evidence required to move the project into an invited test. It does not treat documentation, source presence, or static CI as runtime proof.

## 1. What exists in the repository

- Unreal project descriptor targets **Unreal Engine 5.6**.
- One C++ runtime module with character, player controller, player state, game state, interaction, activity station/component, settings widget/save-game, and a procedural blockout actor.
- Legacy input mappings for keyboard and gamepad plus the engine virtual joystick interface.
- An Editor Python script at `Unreal/Tools/create_walkaround_map.py` that is intended to create and save `/Game/JuiceJoint/Maps/L_JuiceJoint_Walkaround` after the C++ module compiles.
- The blockout generator creates primitive geometry for water, sand, boardwalk, promenade, hotel massing, plaza, entertainment hall, market, low-rise residential blocks and a mountain backdrop.
- A static Python validator and GitHub Actions workflow.
- Design, architecture, voice, controls and playtest specifications.

## 2. Important correction: map bootstrap exists, but the map does not

The earlier repository note that the project had no map-generation path was incomplete. The current branch contains an Editor Python bootstrap script and a C++ runtime blockout generator. However:

- There is no committed `.umap` file.
- There is no `Unreal/Content` directory or authored art/content asset inventory in this branch.
- The map script cannot run until the project C++ module is compiled and loaded in Unreal Editor.
- The generated district is a graybox made from engine cube meshes, not the approved final city art.
- The map has no authored interiors, functioning activity stations, vehicles, NPCs, or event scripting.

So there is a route to create a local walkaround map, but there is not yet a verified playable map artifact.

## 3. Critical blockers before even a local walkaround test

1. **Unreal compile not verified.** No Unreal Editor, UHT/UBT build, or Editor target compile has been run. Static checks cannot establish C++ compilation or plugin availability.
2. **Map generation not executed.** The Editor Python script has not been run; no saved level has been opened in the Editor or PIE.
3. **No art-ready environment.** Current generator is primitive blockout geometry. It is useful for scale/navigation checks only.
4. **No tested touch/gamepad behavior.** Source/config contain intended mappings and touch UI, but there is no device test evidence.
5. **No real multiplayer deployment.** No dedicated-server build, session allocation, matchmaking, hosted endpoint, or two-client test exists.
6. **No durable player profile.** Wallet/reputation/skills are session PlayerState values; no backend account persistence or economy ledger is connected.
7. **Activity rewards are not secure.** The client submits the final score. The server checks proximity and minimum elapsed time, then uses the client score to calculate rewards. A modified client can submit an inflated score. Do not enable valuable rewards or treat this as production-safe.
8. **No voice/chat service.** Communication types and local preferences exist, but there is no provider connection, authenticated channel membership, or verified browser microphone bridge.
9. **No NPC population or hosted event loop.** The intended living-city test population has not been implemented.

## 4. What static CI actually proves

The existing GitHub Actions validator can check project JSON, module/target declarations, project-local includes, generated-header ordering, input/config declarations, and selected source invariants.

A passing result means only those static checks passed. It does **not** prove:
- Unreal Header Tool or C++ compilation;
- plugin compatibility with the installed engine;
- map generation, map loading, or Play-in-Editor;
- packaged client/server output;
- networking, persistence, anti-cheat, browser streaming, or real-device controls.

## 5. Required test path

### Gate A — local engine build
- Use Unreal Engine 5.6 to match the current project descriptor for the first compile attempt.
- Open `Unreal/JuiceJointCity.uproject` on a Windows development machine with the required C++ toolchain.
- Resolve UHT/UBT and plugin errors; capture the exact engine version and build log.
- Run `Unreal/Tools/create_walkaround_map.py` inside the Editor.
- Open the generated map and run PIE.
- Verify spawn, collision, ground contact, movement, camera, jump, sprint, settings, and Output Log.
- Save the generated map and a reproducible content/build manifest.

### Gate B — first invited graybox test
Only after Gate A passes:
- Add actual station actors with server-validated challenge logic; do not trust client-submitted scores.
- Keep rewards disabled or non-economic until the activity result is derived and validated by the server.
- Add a small authored hotel arrival/lobby and boardwalk/plaza route; replace cube placeholders before calling it visually representative.
- Add a minimal host/tester flow and clear test build/version labeling.
- Run two independent clients on a dedicated server and test movement, interaction, disconnect/reconnect and duplicate completion.

### Gate C — living vertical slice
Before inviting a broader group:
- Hotel forecourt/lobby, boardwalk/plaza and one social hub are traversable and visually authored.
- At least two genuinely playable activity loops work end-to-end.
- Clearly identified NPC greeter/hosts/staff provide ambient life and guide testers.
- Identity/profile persistence, server-authoritative outcomes and idempotent rewards are operational.
- Moderation/reporting and a safe text/voice policy are in place; voice remains explicitly unavailable if its provider/bridge is not proven.
- Host can run and recover a test session.
- Desktop and agreed mobile/browser targets pass real-device checks.

## 6. Delivery-path decision

Do not call the current Pixel Streaming declaration a deployment. The project is still associated with UE 5.6, while the current infrastructure compatibility research flags 5.6 as end-of-life. Keep engine migration and browser streaming as a separate proof-of-concept gate. Do not change the engine association in place or promise mobile/browser access until the matching engine/infrastructure pair is compiled and tested.

## 7. Branch and release safety

- Continue all Unreal work on `ue5-foundation`.
- Keep `main` and the live GitHub Pages prototype unchanged.
- Keep PR #1 in draft until a compiled, playable vertical slice has evidence.
- Do not describe the project as public-test-ready until the Gate C acceptance evidence exists.

## 8. Immediate next engineering action

The highest-value next step is **Gate A on a machine with Unreal Engine 5.6 and Visual Studio 2022**. This repository currently has no verified engine build environment. Once the Editor build log is available, compiler issues can be fixed against real diagnostics rather than guessed at from source inspection.
