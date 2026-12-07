# 2026-12-07: the win32_handles test no longer depends on the runner's timing (flkA, #4427)

**Done.** CI's "linux / build (i386, Ubuntu's packages)" job failed twice today in ctest, on PRs that don't touch the
port's Win32 layer (#5509's first run, 47828287629; #5511's, 47830291117), and passed both times on a re-run. Both
failures were the same check, `port/linux/tests/win32_handles.cpp:111: ran == 66`, after the test's full 1-second wait
(the test took 1.20 s; it passes in about 0.2 s).

**Cause: the test, not the emulation.** `CheckThreads` starts two threads that run at the same time, `early` (made
suspended, resumed, its handle closed while it runs) and `late` (waited on), both on `ShortThread`, which sleeps 1 ms
and then counts itself with `*(volatile int *)parameter += 1`. On i386 that's one unlocked `incl (%esi)`: when both
threads' 1 ms sleeps end together (their timers can expire in the same tick, and the two run on two CPUs at once), both
read 64 and both write 65. The count then never reaches 66, and the wait runs out. The port's thread code
(`port/linux/platform/win32.cpp`: `CreateThread`, `ResumeThread`, `CloseHandle`, `WaitForSingleObject`) was read for
a lost wake-up or a thread that never runs and has none: the suspend count and the `ended` flag are both under the
thread's lock, waited on in `while` loops, and the object is freed only when both the handle and the thread let go.

**Reproduced** (i386, the nix shell's clang, `build/flka`, a 32-thread machine with 32 busy loops and 64 copies of the
test at a time): 1 failure in 19,968 runs, at line 111, the same check as CI's; 0 in 10,000 runs without the busy
loops.

**Fixed** (`port/linux/tests/win32_handles.cpp` only): `ShortThread` counts with `__sync_fetch_and_add` (a `lock incl`).
The wait for both threads is 10 seconds instead of 1, long for a loaded runner, and a thread that never ends still fails
it. The stack check's fixed 50 ms for 64 ended threads to go is a poll of up to 10 seconds until the mapped size is under
its bound: a stack that's kept never goes, so the longer wait hides no leak, and on an idle machine it ends at once.

**Measured after:** RESULTS_AFTER

**Learned.** A test's own data race looks like a timing flake: the 1 s bound was only where the lost count showed. A
count shared by two threads in a test wants an atomic even when it's "only a test".

**#5512** (lifeB, open as this was written) makes `WaitForSingleObject` keep a thread wait's time limit and adds a
check of it to this test. It doesn't touch `ShortThread` or the `early`/`late` pair, so it neither causes nor fixes this
flake: the reproducer above, linked with #5512's `win32.cpp`, loses the count as often (RESULTS_5512). This branch is
built on #5512's.
