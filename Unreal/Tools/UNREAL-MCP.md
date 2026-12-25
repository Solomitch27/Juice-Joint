# GenOrca Unreal MCP

This is an optional Git submodule pinned to upstream `GenOrca/unreal-mcp`. It supports the recovered Unreal foundation in this repository; it is not a runtime dependency of the separate browser prototype. The old `JuiceJointCity` technical identifier is retained only for source compatibility. The current approved project title remains subject to the owner's direction.

- Upstream: https://github.com/GenOrca/unreal-mcp
- Upstream license: Apache-2.0
- Upstream requirements: Unreal Engine 5.6+, Python 3.11+, and `uv`.
- The upstream repository includes the Unreal Editor plugin, MCP server, sample project, and setup instructions.

## Clone / update

Clone this repository with submodules:

```bash
git clone --recurse-submodules https://github.com/Solomitch27/Juice-Joint.git
```

For an existing clone:

```bash
git submodule update --init --recursive
```

Update upstream only when intentionally upgrading the toolchain:

```bash
git submodule update --remote Unreal/Tools/unreal-mcp
git add .gitmodules Unreal/Tools/unreal-mcp
git commit -m "chore: update GenOrca Unreal MCP"
```

## Project boundary

This repository preserves a separate browser prototype and a recovered Unreal foundation on the `ue5-foundation` branch. The submodule is a pinned tool source for that Unreal workstream. Follow the upstream README and install the precompiled `UnrealMCPython` plugin matching the engine version pinned by the `.uproject`. Do not copy Unreal plugin files into the browser prototype runtime.

The upstream README documents the MCP client configuration using `uv` and the absolute path to this submodule's `mcp-server` directory. Configure that path in the Unreal project's workspace once the editor and local toolchain are installed.
