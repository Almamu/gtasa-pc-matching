# VC6 schedules a loop of stores apart from the same stores written out

Family: loops

**Symptom:** a RenderWare function built with VC6 clears a small static array and then updates another global; the
original stores the zeros first (one `xor eax, eax` and four `mov [array + n], eax`) and only then loads, increments and
tests the global, resetting it with an immediate 0. With the four stores written out, VC6 loads and increments the
global ahead of them and resets it with the 0 it keeps in eax (`_rwD3D9DynamicVertexBufferManagerForceDiscard`, 7f5800,
16 bytes off; the cl 13 draft's note blamed the compiler).

**Try:** write the clear as a loop, `for (n = 0; n < MAX_DYNAMIC_VERTEX_BUFFER_MANAGER; n++) array[n] = 0;` (a `memset`
gives the same): VC6 unrolls it into the same four stores, but keeps them ahead of the global's update, and the function
matched. Pre-increment in the test or a separate `++` made no difference.
