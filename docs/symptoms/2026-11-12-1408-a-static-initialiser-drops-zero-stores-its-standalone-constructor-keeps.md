# A static's initialiser drops scalar zero stores its standalone constructor keeps

Family: classes

**Symptom:** a class's constructor copy has stores the inlined copy in a file static's dynamic initialiser doesn't, so the
initialiser looks like it was built from a shorter constructor. `CPPTriPlantBuffer`'s copy at 5db090 stores 0 to
`m_currentIndex` (+0) and `m_plantModelsSet` (+0xb84) and then NULLs the four `m_pPlantModelsTab` entries, while
PC_GrassRenderer.cpp's initialiser for `static CPPTriPlantBuffer PPTriPlantBuffer` (8508c0) has only the four table stores.
The header had been cut down to the loop to suit the initialiser, which left the copy unmatchable.

**Try:** write the full constructor, as Android has it (`m_currentIndex = 0; SetPlantModelsSet(0);` and the loop): cl 13
still leaves out the two scalar zero stores to the static when it inlines it into the initialiser, so both 8508c0 and the
copy at 5db090 match. Don't trim a constructor because the initialiser lacks stores the copy has.
