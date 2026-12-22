# JJ City Blockout Generator

A first-pass **graybox layout generator** for the JUICE JOINT CITY Unreal project. It creates simple landmark volumes at runtime so the team can test relative scale, district spacing and sightlines before investing in final art.

> This is a layout/prototyping tool, not final city art and not a replacement for an authored level. It has not yet been compiled in Unreal Editor.

## Placement
1. Compile the project in the matching Unreal Engine version.
2. Create/open a test level and add an instance of `AJJCityBlockoutGenerator`.
3. Play in Editor. The generator creates the graybox layout at the actor's location.
4. Use the generated locations as references when replacing volumes with authored modular assets.

The generator uses engine basic cube meshes and simple colored materials. It intentionally avoids runtime downloads or external assets.
