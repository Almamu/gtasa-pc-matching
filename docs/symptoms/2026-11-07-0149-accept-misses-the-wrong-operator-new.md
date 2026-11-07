# --accept misses the wrong operator new

Family: tools

**Symptom:** `CObject` had no `operator new` declared, so `new CObject(...)` in `CPools::MakeSureSlotInObjectPoolIsEmpty`
(`550080`) compiled to `??2@YAPAXI@Z`, the global one. `try-func.py` said `0 failed` and accepted it, as `??2@YAPAXI@Z` is one
name used once in that function and the original's call goes to `_ZN7CObjectnwEj`, with no other call to contradict it. Only
`build.py` caught it, as 3 bytes differing inside a `call`.

**Try:** read where `??2@YAPAXI@Z` went in the listing whenever a class has a pool. Declare the class's `operator new`, and add
`??2CObject@@SAPAXI@Z,_ZN7CObjectnwEj` to the source's `config/aliases/` file by hand if the link asks for it.
