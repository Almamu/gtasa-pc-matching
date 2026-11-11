# The grass renderer's GenPointInTriangle

## Done

- `CGrassRenderer::GenPointInTriangle` (5dab00, labelled `calculatePlanLocation`, filed under #225) matches, in
  `PC_GrassRenderer.cpp` before `setMatColourAndTextureCB`. Android's header has it inline. PC calls it from
  `DrawTriPlants` (a draft), so `PC_GrassRenderer.h` declares it out of line, and it's Android's body.
- `setMatColourAndTextureCB` (5dac10) is already in the file. It's a static that only the `DrawTriPlants` draft
  uses, so it comes in when that draft matches.
