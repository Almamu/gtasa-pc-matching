# A call to a function another file has inline

Family: calls

**Symptom:** a one-line setter is called (`call _ZN4CPed12SetMoveStateE10eMoveState`) where `Ped.h` had it inline, so `cl` puts the
store in its place and the bytes differ. `CBmx::ProcessDrivingAnims` and 47 others call it (`5dec00`), and only `PhonePickUpCB` has the
store itself, though Android's source calls it there too.

**Try:** go with most of the binary and Android, which defines it in `Ped.cpp`: declare it in the header, and write the store out in the
odd one (`pCallBackPed->m_eMoveState = PEDMOVE_STILL`). A build shows what's the odd one out, as `try-func.py` on the one function can't.
