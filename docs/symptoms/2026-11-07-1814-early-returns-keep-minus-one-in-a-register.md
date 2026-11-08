# Early returns keep -1 in a register

Family: flow

**Symptom:** a function with a destructed local (a `CAESound`) compares a 16-bit sound ID with -1 through a register the
original loads with `or ebx, 0FFFFFFFFh` (`cmp ax, bx`), and stores the end-of-scope state from it too (`mov [esp + n],
ebx`), with the state store copied into the arms, where yours has `cmp ax, 0FFFFh`, `cmp di, -1` and one shared `mov [esp
+ n], 0FFFFFFFFh` before the destructor. Seen in `CAEVehicleAudioEntity`'s `PlaySkidSound`, `PlayRoadNoiseSound`,
`PlayFlatTyreSound`, `PlayReverseSound` and `PlayTrainBrakeSound` (`4f8360` to `4fa630`, #137), written in Android with an
`if (m_ID == ID) { if (ID != -1) ...update... } else { ...; if (ID != -1) { ...play... } }`.

**Try:** early returns instead of nesting, testing the member in the first arm: `if (m_ID == ID) { if (m_ID == -1) return;
if (!m_Ptr) return; ...update...; return; }`, then the second arm unnested with `if (ID == -1) return;` before the play
code. All five matched that way (`PlaySkidSound` keeps its `if (ID != -1) { ... }` at the end). Each `return` gets its own
state store, and those are what make cl keep -1 in a register.
