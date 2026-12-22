# Unreal foundation audit — 2026-12-21

## Scope and method

This audit inspected the Unreal project descriptor, module and target rules, all current C++ headers and source files, and the default engine/input configuration on the `ue5-foundation` branch. It also adds a GitHub Actions static-validation job.

**Important limitation:** this is repository/static validation only. No Unreal Engine installation or Editor process is available in this environment, so no UBT/UHT compile, editor launch, map load, PIE session, packaged build, Pixel Streaming session, or phone-input test has been run.

## Static checks added

- Valid JSON project descriptor and expected runtime module.
- Enhanced Input and Pixel Streaming plugin declarations.
- Module Build.cs and Game/Editor target declarations.
- Project-local quoted include resolution.
- Unreal generated-header include ordering.
- Default GameMode path.
- Legacy character input bindings and virtual joystick config.

The workflow runs on pushes and pull requests to `ue5-foundation`, plus manual dispatch.

## Findings

### Passes static inspection

- The project descriptor parses as JSON and declares the `JuiceJointCity` module.
- The module Build.cs includes Core, CoreUObject, Engine and InputCore, plus EnhancedInput and UMG.
- Both Game and Editor target files reference the expected module.
- The inspected project-local C++ include paths resolve.
- Reflected headers place their `.generated.h` include last.
- DefaultEngine.ini points at `AJJCityGameMode`.
- Character code binds movement, camera look, jump, sprint and interact through legacy input.
- DefaultInput.ini includes keyboard/gamepad axis mappings and the engine virtual joystick interface.

### Known blockers / risks

1. **No playable map:** no authored `.umap` exists under Content/Maps. There is no city or hotel to launch into yet.
2. **Touch controls are incomplete:** the default virtual joystick is configured, and movement/look axes have legacy bindings, but there are no custom on-screen jump, sprint or interact buttons. The exact touch behavior still needs an Unreal runtime test.
3. **Activity score is not cheat-resistant:** the client supplies a score. The server clamps it and checks elapsed time, but does not verify the activity challenge itself. Production scoring must be server-authoritative.
4. **No persistence:** wallet, reputation and skills are replicated runtime PlayerState values only; there is no durable account/database save.
5. **No actual Pixel Streaming deployment:** plugin declaration and deployment notes do not provide a packaged server build, signaling/web server, TURN/STUN configuration, GPU host, or playable browser endpoint.
6. **No compile claim:** static checks cannot validate Unreal Header Tool, compiler/linker compatibility, plugin availability in the installed engine, or runtime behavior.

## Result

The scaffold is structurally consistent under static repository checks, but it is **not yet a compiled or playable Unreal game**. The first real engine gate remains opening the project with the selected Unreal version, generating project files, compiling the Editor target, and creating/loading a first map.


## Validation workflow note

The static include checker intentionally validates module-owned headers only. Unreal Engine headers (for example `CoreMinimal.h`, `Engine/World.h` and `Net/UnrealNetwork.h`) are provided by the engine toolchain and are not present in a plain GitHub runner checkout. The check does not mistake those external engine headers for missing project files.

The Python checker syntax was corrected after the first Actions attempts; the latest branch commit should be treated as the current validation candidate.
