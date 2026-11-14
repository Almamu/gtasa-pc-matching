# An implicit conversion's temporary is pushed with `lea`; `T(args)` pushes the constructor's eax

Family: classes

**Symptom:** a call takes a class temporary by `const &` (`pObj->SetMatrix(CMatrix(&m, false))`), and the original
pushes the temporary's address again after the constructor (`call ??0CMatrix; lea edx, [esp + 0bch]; push edx`) where cl
pushes the constructor's return (`push eax`), and the destructor still runs right after the call, so it isn't a named
local. Two such cases' tails then fail to cross-jump (their argument registers differ), which moves which copy every
later `return 0` merges into. `CRunningScript::ProcessCommands1900To1999` (46b460), 1988 and 1990.

**Try:** an implicit conversion: give the constructor's last parameter a default (`CMatrix(RwMatrix *, bool = false)`)
and pass the pointer itself (`pObj->SetMatrix(&temp_matrix);`). cl pushes an implicit conversion's temporary with `lea`
and keeps each one in its own slot, as the original does. Explicit forms all push eax (a cast to `const T &`, a base
class, a virtual destructor, `explicit`, a constructor defined in the same file, a non-const reference parameter); a
named local in a block gives `lea` but shares one slot between sibling blocks. 46b460 went from 3921 bytes and 0x60 too
long to the original's size; CCutsceneObject::ProcessControl matches written `*m_pMat = RwFrameGetLTM(m_pFrame);` the
same way, without the block its named local needed.
