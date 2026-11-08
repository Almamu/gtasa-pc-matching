# PC's collision tests aren't always Android's

Family: game

**Symptom:** Android's `Collision.cpp` doesn't compile to the asm at all for some functions. `CCollision::TestSphereTriangle` (4165b0) on PC decompresses the three vertices, projects the sphere's centre onto the triangle's plane and counts the edges it's inside, the algorithm of Android's `ProcessSphereTriangle`, where Android's has a different, cross-product based test. `TestLineBox_DW` (412c70, labelled `TestLineBox` before #17) builds its outcodes by shifting each difference's sign bit down one at a time, masking out the bits already placed (`p[0] & 0xBFFFFFFF | p[3] >> 1`, then `>> 1 | p[4] & 0x9FFFFFFF` and so on, `>> 26` at the end), where Android shifts each sign bit into place separately. `TestLineSphere` (417470) keeps a copy of the line's start in three slots for its squared magnitude, and `ProcessLineSphere` (412aa0) negates the dot product (`b = -DotProduct(...)`, `(-b - sqrt(d))`).

**Try:** read the asm first and take Android's names and shape only where the asm agrees. `ProcessSphereTriangle` without its colpoint is the right start for PC's `TestSphereTriangle` (a draft, the decompression and one push scheduled differently), and the shift chain above matched `TestLineBox_DW` byte for byte.
