# A block's CVector copy declared at the function's top keeps its stores together

Family: order

**Symptom:** a `CVector v = member;` copy inside an `if`/`else` block is stored z first, then a pointer is loaded and tested,
then x and y are stored, where the original stores x, y and z one after the other before the load.

**Try:** declare the vector with the function's other locals (`CVector v;` at the top) and assign it in the block
(`v = member;`). That matched `CTheScripts::RenderAllSearchLights` (493e30), whose copy is followed by
`Multiply3x3(pLightSource->GetMatrix(), v)`; building it from three floats, assigning it on its own line inside the block,
a `CMatrix &` local and the bracket searches had not moved it.
