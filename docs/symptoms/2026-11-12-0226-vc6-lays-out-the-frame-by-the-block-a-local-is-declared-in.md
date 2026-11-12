# VC6 lays out the frame by the block a local is declared in

Family: locals

**Symptom:** under VC6 a RenderWare draft has the original's code but two or more locals swap stack slots (or one gets a
slot of its own where the original shares one), and no declaration order inside the block moves them.
`_rxD3D9VertexShaderWorldSectorAllInOneNode` (75ea00) had meshHeader and flags in each other's slots (5 bytes);
`_rpGeometryNativeRead` (763a80) had version/numElements and vertices/n the other way round (12 bytes), while
`_rpWorldSectorNativeRead`, written the same way, matched.

**Try:** move the block-scope declarations to the function's top. 75ea00 matched with `desc` and `dispatch` declared at
the top instead of inside `if (!(flags & rpWORLDNATIVEINSTANCE))`; 763a80 matched with the version block's locals
(resEntryHeader ... n) declared at the top. Declarations in the innermost blocks (vertices, bytesRead) could stay where
they were. Hoisting every block's declarations didn't help 750ac0, 759640, 7c5ca0, 75d530 or 7fbd30, whose differences were
elsewhere.
