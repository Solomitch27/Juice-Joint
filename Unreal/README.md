# Unreal foundation — project title pending owner direction

This is a separate Unreal Engine C++ project foundation preserved on the `ue5-foundation` branch. Its source files retain the legacy technical identifier `JuiceJointCity`; do not infer the current approved product title from the `.uproject` filename or historical documentation.

It does not replace the browser prototype in the repository root and is not the casino runtime. Its relationship to Vista Rush has not been established; do not treat the projects as the same or transfer files between them without an explicit owner decision.

## Open
1. Install Unreal Engine 5.6 and the matching C++ toolchain (Visual Studio 2022 with the game development workload on Windows).
2. Open `JuiceJointCity.uproject` in the Unreal Editor and allow project files/modules to generate.
3. Build the Editor target before opening the project if prompted.
4. Create the first Open World level and save it under `Content/Maps`.
5. Set that level as the Editor Startup Map and Game Default Map.

## Included foundation
- Character movement and third-person camera with keyboard/controller input mappings.
- Server-validated line-trace interaction interface.
- Data-asset activity definitions and reusable activity stations.
- Activity start/finish RPC flow, minimum-duration validation, server-calculated cash/reputation/skill rewards, and UI-facing delegates.
- Replicated player wallet, city reputation and starter skill values.
- Replicated city-wide event state.
- GameMode, GameState and PlayerState wiring.

## Not included yet
- No authored meshes/materials/animations, no hotel or city level, no NPC AI, no vehicle physics, no UMG challenge widgets, no login/backend, no persistence service, no matchmaking, no dedicated-server deployment and no Pixel Streaming deployment.
- Activity score is currently submitted by the client and range/duration checked by the server. Production activities must move score-critical challenge logic to server-verifiable rules or signed challenge results; do not treat the current score input as anti-cheat complete.
- Mobile touch controls and accessibility UI are a required next implementation task.

The C++ scaffold has been committed but cannot be called compiled or editor-tested until an Unreal 5.6 toolchain is available.

## Unreal MCP tooling
- Read [GenOrca Unreal MCP setup](./Tools/UNREAL-MCP.md) before configuring the optional local MCP server.
- The pinned submodule lives at `Unreal/Tools/unreal-mcp` and is not part of the browser prototype runtime.
