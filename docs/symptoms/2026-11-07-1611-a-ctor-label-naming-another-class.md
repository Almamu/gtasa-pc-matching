# A `__ctor` label naming another class passes the name check

Family: tools

**Symptom:** `CTaskComplexHitByGunResponse::CreateFirstSubTask` (`631e50`) matched with its `case 0` calling
`CTaskSimpleHitByGunFromFront::CTaskSimpleHitByGunFromFront()`, which went to `62ee70`
`CTaskSimpleHitByGunFromRear__ctor` without a name failure. That function stores `__vt__CTaskSimpleHitByGunFromFront`
and pushes `"HitByGunFromFront"`: the label is wrong, and `CTask_86DC4C__constructor` (`62ef20`) is the `FromRear` one
(`CTask_86DC88__constructor`, `62efd0`, is `FromLeft`). The `Clone`/`GetTaskType` labels of `CTaskComplexHitResponse`
(`__clone`, `__getId`) did fail it, and needed renaming to Itanium names.

**Try:** for a call to a constructor, check the vtable and strings the target stores (or the jump table's case order)
rather than trusting a `Class__ctor` label; the listing's `->` line is the only place the mismatch shows.
