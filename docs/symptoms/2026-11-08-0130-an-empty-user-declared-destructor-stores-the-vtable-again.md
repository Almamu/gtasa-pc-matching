# An empty user-declared destructor stores the vtable again

Family: classes

**Symptom:** a stack event is destroyed with `mov dword ptr [esp + N], offset <its vtable>` right before the base's
destructor call, where yours calls the base's destructor straight away (or the reverse). In
`CPedAcquaintanceScanner::AddAcquaintanceEvent` (`606ba0`) this also stopped the five cases sharing their tail, as the
original keeps each vtable in `esi` for that store.

**Try:** the class's destructor in Events.h decides it. `virtual ~CEventSeenCop() {}` gives the store; with no destructor
declared, cl's implicit one doesn't write the vtable before calling `CEventAcquaintancePed::~CEventAcquaintancePed`.
`CEventScanner::ScanForEvents` (`607e30`) has both: `CEventOnFire` stores its vtable (so it got `virtual ~CEventOnFire() {}`)
and `CEventEscalator` doesn't (left implicit), and it matched with that.
