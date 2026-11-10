# A derived constructor that calls its base's is another file's inline copy

Family: classes

**Symptom:** a derived task's constructor or `Clone`, defined out of line in the file that also defines its base class,
compiles with the base constructor inlined and an exception frame (`CTaskComplexDiveFromAttachedEntityAndGetUp`'s at
492e20: 0x7b bytes against 0x50), while the original calls the base constructor and has no frame. The original sits with
the class's `Clone`, `GetTaskType`, `??_G` and destructor in a run of inline copies outside the file's own functions.

**Try:** define them in the class, as Android's header does, and accept them from a compiled file that constructs the
class without seeing the base's bodies: EventHandler.cpp emitted all five byte for byte (#69). Accept the vtable's
entries first. If the defining file's object then stops emitting a copy already recorded from it (the `??_G` here), move
its `config/matched/` and `config/labels/` rows to the new file.
