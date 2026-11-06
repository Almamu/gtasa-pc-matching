# Android's vtables can have more than this build

Family: classes

**Symptom:** the bytes match, but `try-func.py` reports `85f438: ?GetHeader@CAEStreamingDecoder@@UAEPAXXZ went to
ZN22CAETwinLoopSoundEntity16UpdateParametersEP8CAESounds`: an entry past the end of the class's vtable, running into the next
one. Android's `CAEStreamingDecoder` has a virtual `GetHeader` that this build doesn't.

**Try:** read the vtable in `asm/rdata`, `_ZTV19CAEStreamingDecoder` here, and declare what it has. Removing `GetHeader` gave its
8 entries, with six `__purecall`s, the deleting destructor in the seventh and one more `__purecall`.
