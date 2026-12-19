NES Dual-Game HTML Demos
========================

turkey-bowl.html   - TURKEY BOWL: Jackson State Classic (playable browser demo)
world-forge.html   - WORLD FORGE: The Architect of Realms (playable browser demo)

Open either file in a modern browser (Chrome, Firefox, Edge, Safari).

Controls are shown on each page.

IMPORTANT
---------
These are HTML5 Canvas approximations of the NES games.
True .nes ROM binaries cannot be produced in this environment because:
  1. No NES assembler/compiler (llvm-mos or ca65) is available
  2. No CHR tile graphics or nametable binary data exist yet
     (only concept art JPG/PNG)

To obtain real .nes files you must:
  - Install llvm-mos or cc65/ca65
  - Create or import 8x8 / 8x16 CHR tiles
  - Compile the C skeletons in the main project with full rendering code
