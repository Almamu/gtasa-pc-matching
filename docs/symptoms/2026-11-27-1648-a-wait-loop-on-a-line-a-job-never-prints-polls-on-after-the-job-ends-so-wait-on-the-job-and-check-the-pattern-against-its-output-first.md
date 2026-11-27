# A wait loop on a line a job never prints polls on after the job ends, so wait on the job and check the pattern against its output first

Family: tools

**Symptom:** a background wait written as `until grep -q PATTERN job.out; do sleep 5; done` (or `until [ -e FILE ]`)
never returns, though the job it waits for has finished. bank's (2026-11-27, #3750's payment menu) ran from 13:50:43Z
until 14:14Z, when its agent stopped it by hand: its pricing batch had written its last line at
13:50:49Z, but the loop waited for `ControllerConfig.*Pad_B`, and the batch prints the lot first and the unit
second:

```text
Pad_B                        ControllerConfig model   40 measured -40  (failed 0; ...
```

`grep -c "ControllerConfig.*Pad_B"` on that output is 0, so the loop could never end by itself. It isn't
[11-27-1301](2026-11-27-1301-a-pgrep-f-wait-loop-never-ends-as-it-matches-its-own-shells-command-line-so-wait-on-a-captured-pid.md)'s
trap (there the pattern matches too much, here too little), and the cure is the same: a wait that ends when the
job ends. The same agent also started a second copy of its whole base chain (build, cwprobe `--full`, cwbase) on the
same worktree while the first ran, and had to kill it (13:34Z): a lost wait invites a re-run.

**Try:**
- Wait on the job, not on its output: `wait "$pid"` in the shell that started it, or the agent's own background-task
  notice, which comes when the command exits.
- If a line is really what you need, test the pattern against a line the job has already printed, or against the
  script's `print` format, before arming the loop, and give the loop an end: `until grep -q P out || ! kill -0 "$pid";
  do sleep 5; done`.
- Write a done-file as the job's last step (bank's `kit/base.sh` ends with `echo done > base-$H.done`) and wait on that
  name, spelt from the same variable the job uses.
- Don't start a job again because its wait went quiet: look for it first (`ps -eo pid,args | awk '/[c]wprobe/'`,
  unsandboxed where the job runs outside the sandbox, as doc64's file says).
