# A static const stored by an unrolled loop is loaded from .rdata

Family: data

**Symptom:** a short loop storing a float constant is unrolled into `mov ecx, 3f800000h` and four `mov [esi + n], ecx`
in the original, where ours has `mov ecx, dword ptr [__real@3f800000]`. Seen with Android's
`m_aWheelRatios[j] = BILLS_EXTENSION_LIMIT;` (`static const float BILLS_EXTENSION_LIMIT = 1.0f;` from Automobile.h) in
`CPhysical::ProcessCollision` (54dfb0). A direct store of the same constant elsewhere in the function folds to an
immediate either way.

**Try:** the literal, `m_aWheelRatios[j] = 1.0f;`. ProcessCollision matched with it (and with if/else chains where
Android has a switch on the vehicle type).
