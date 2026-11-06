# No long long in this compiler

Family: tools

**Symptom:** a header brought over from Android fails with `error C2632: 'long' followed by 'long' is illegal`, as Android's
`dma.h` did on its `Int64`, `UInt64` and `uint64` typedefs.

**Try:** `__int64` and `unsigned __int64`, which is what `src/Game/Core/dma.h` uses. The rest of that header compiled as it was.
