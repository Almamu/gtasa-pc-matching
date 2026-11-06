# A C file's unaccepted functions collide with their asm labels

Family: tools

**Symptom:** right after `--accept` of one function of a RenderWare C file, `build.py --link-only` fails with `multiple
definition of '_rwIm3DCreatePlatformRenderPipelines'`, in the asm's `0080a1a0_...obj` and in our object's `.unused`. Once one
function of a file is accepted its whole object is linked, and every other function compiled into it whose C name is its
asm label's (`__rwIm3DCreatePlatformRenderPipelines` here) is defined twice, as with globals. A function whose label is
Itanium-mangled (`_Z12_rxHeapResetP6RxHeap`) or a placeholder doesn't collide, nor does a draft, which only
`--nonmatching` compiles.

**Try:** accept all of a file's same-named functions in one go and link after the last: `im3dpipe.c` (four functions) and
`p2heap.c` (five) went through `matches` that way, with sane rows. Leave a function that won't match inside `#ifdef
NONMATCHING` so it isn't compiled into the matching object at all.
