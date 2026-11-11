# Parentheses round a copied float give fld/fstp

Family: floats

**Symptom:** a float member is copied into a local array through the SDK's coordinate macro, and the original loads it
with `fld dword ptr [edx + 14h]` before a `rep movsd` and stores it after with `fstp dword ptr [eax + ecx]`, where ours
loads it into `esi` after the `rep movsd` and stores it with `mov`. Seen in `_rpWorldSetupSectorBoundingBoxes`
(`74f020`), from Android's `GETCOORD(bboxStack[nStack].inf, plane->type) = plane->rightValue;`.

**Try:** the SDK's `SETCOORD(bboxStack[nStack].inf, plane->type, plane->rightValue)`, which matched. What does it is
the parentheses its definition puts round the value: `GETCOORD(...) = (plane->rightValue);` matched too, while
parentheses round the left side or round the whole assignment changed nothing (13 bytes differ in each).
