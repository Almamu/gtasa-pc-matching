# 2026-11-30: #3751 (fpc) CTaskAllocator() and ~CVehicleCamTweak defined after their classes

**Asked (maintainer, #3751):** package B's leftovers after #4431, smallest tagged form where no backed one exists.

**Done:** the last copy out of order in taskallocator.obj and in Camera.obj, both a header inline whose copy the
original writes after other inlines of its header: each body moved out of its class, after it, still inline in its own
header (standing approval (1)):

| object | form | copies out |
|-|-|-|
| taskallocator | `CTaskAllocator()` after the class in taskallocator.h, so it comes after `~CTaskAllocator` and `ProcessGroup` (69bb60; FAKEMATCH #4441) | 1 → 0 |
| Camera | `CCamera::CVehicleCamTweak::~CVehicleCamTweak()` after CCamera's class in Camera.h, so it comes after `GetGaitSway` and `GetBlurType` (509800; FAKEMATCH #4442) | 1 → 0 |

Only taskallocator.obj and Camera.obj copy those two (seq2), so no other object's run changes.

## Measured

On main 4ee4a4d7e against this branch on it (seq2, `build.py --link-only --link7`, bssdump, count-windows against a
matching build):

| | main | this branch |
|-|-|-|
| build | `matches` | `matches` |
| seq2 copies out of order | 97 in 28 objects | **95** in 26 objects (2 fixed, 0 new) |
| own functions out of place | 0 | 0 |
| LINK 7 image, bytes differ (compact exe) | 6,495 | **6,437** (-58) |
| `.bss` (bssdump) | | 0 of 473 objects differ |

**Count windows** (`count-windows.py --shifts -2:2`, all 19 match at 0): CTaskAllocator()'s definition adds no symbol
(PedGroup.cpp, the one fragile unit reading taskallocator.h, keeps -4..+1 at -4:4). ~CVehicleCamTweak's adds one to
every unit reading Camera.h: Stats 55a780 -1..+0 (was -0..+1), PedGroup 5f8180 -2..+0 (was -2..+1), ControllerConfig
52fe10 -2..+2 (was -1..+2), carctrl 430050 -2..+1 (was -2..+2); AEPoliceScanner 4e6f60 -2..+0 as before, the rest
-2..+2. **Count room after this:** Stats and PedGroup have none upward.

## Learned

- **An out-of-class inline definition costs symbols by its parameters, not its declaration.** Defined after its class,
  a no-parameter constructor or destructor costs 0 or 1 symbol; pathfind.h's four CPathNode accessors (two with a
  parameter) cost 6 (the in-class declarations' parameter names make no difference), which broke Stats 55a780 and
  PedGroup 5f8180 (#4436, closed: PedGroup.cpp would have needed a 58-symbol invented payment).
- **Against a failing build, count-windows compares with that build** and says everything matches: copy
  deps/compact/gta_sa_compact.exe over build/gta_sa_original.exe first (decompiling.md says as much for try-func).

## Gates

On the final tree (main 4ee4a4d7e + this branch), each run on its own: build.py `matches`; gta_sa.exe and gta_sa_original.exe start 23343eaae1b8ec10, gta_sa_normal.exe equals config/gta_sa_normal.sha256; `try-func.py --all` 0 failed; `build.py --nonmatching --link-only` built; check-relocation.py 0 bytes differ with no pointer to explain them; `link7.py --nonmatching --check` exit 0; `gen-ide.py --check` and `check-build-tools.py` exit 0.

Kit: `~/.cache/gtasa-maintainer/fpc/`.
