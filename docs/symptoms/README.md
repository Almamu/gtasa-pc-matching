# New symptoms

Findings for the symptom tables in [decompiling.md](../decompiling.md#symptoms) that haven't been folded into them yet: one
file per finding, so that pull requests don't all append to the same table.

- Anything new goes here, not in `decompiling.md`: compiler behaviour, techniques, facts about the game or the tools. Only
  write what you saw happen, with the function or code that shows it.
- Check the tables and this folder first. If a finding is already here, extend its file. If one in the tables turns out to
  be wrong, add a file saying so.
- Name the file after the time and the symptom, taking the time from `date -u +%Y-%m-%d-%H%M`, never one you work out, so
  the folder sorts by date: `2026-11-06-0912-swapped-float-operands.md`.
- Write it as a `Family:` line and two short paragraphs:

  ```markdown
  # Swapped float operands

  Family: floats

  **Symptom:** what the difference looks like.

  **Try:** what fixed it, with the function where it did.
  ```

  For a fact or a technique, the symptom is what you'd see when you need it and the try is what to do about it.

  `Family` is required, and names the table the finding belongs to: `flow` (conditions, switches and branch layout),
  `order` (statement and expression order), `calls` (calls and inlining), `loops`, `floats`, `locals` (registers, locals and
  the stack frame), `classes` (classes, vtables and exception handling), `data` (globals and constants), `game` (what the
  code does), or `tools` (the build, the tools and the toolchain).
- A maintainer runs `tools/foldsymptoms.py` now and then (past ~20 staged files, say) as one pull request: it appends each
  file as a row at the end of its family's table, oldest first, lists it below and deletes it (`--dry-run` shows what it
  would do).

Search both: `grep -ri <word> docs/decompiling.md docs/symptoms`.

## Folded by hand

The findings of 2026-11-13 and 2026-11-14 were folded into the sections of `decompiling.md` they belong to by hand,
as prose rather than table rows, and their files were kept: each has a `Folded into docs/decompiling.md#<section>` line
(or `Superseded by ...`) under its title. Files without that line weren't folded, as they're open, unconfirmed or one
function's (the list is in [the journal](../journal/2026-11-14-0918-solo42-fold-symptoms.md)). `foldsymptoms.py` doesn't
look for the line yet, so it would append the folded files as rows as well: skip them before running it.

## Folded files

Each of these is now a row of the table named beside it:

| File | Section |
|---|---|
| `2026-11-06-1124-functions-are-padded-to-16-bytes.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1211-android-char-is-unsigned-and-ours-is-signed.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1211-no-long-long-in-this-compiler.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1328-androids-source-can-be-shaped-by-its-compiler.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1340-androids-vtables-can-have-more-than-this-build.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-1353-a-load-ahead-of-the-branch-that-needs-it.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1353-unreferenced-getters-between-files.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1407-placeholders-follow-androids-file-order.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1407-static-callees-still-in-asm.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1408-overloaded-virtuals-go-in-reverse.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-1409-stubs-keep-androids-file-order.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1417-a-label-can-sit-before-the-array-it-names.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-1420-memorymgr-takes-an-extra-argument.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1421-collision-vertices-are-compressed-here.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1421-functions-with-no-references-at-all.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1426-a-float-comparison-loads-its-left-operand-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-1426-a-global-without-its-class-in-its-label.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1426-hud-colours-differ-from-android.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1426-inline-empty-constructor-gives-vector-iterator.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-1428-used-inlines-are-emitted-before-the-file-that-uses-them.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1431-accepting-a-caller-after-its-callees-writes-self-aliases.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1431-division-by-a-constant-becomes-a-multiply.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-1431-pc-pipeline-plugin-only-reads.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1431-static-functions-cant-be-placed.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1431-static-globals-break-the-link-with-rw-headers.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1431-the-comparison-constant-shows-the-operator.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1436-early-returns-come-out-as-an-if-around-the-body.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1437-a-global-label-that-isnt-androids-fails-the-name-check.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-1437-collision-vectors-are-compressed-here.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1444-new-char-array-calls-plain-operator-new.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1445-inline-copies-open-their-object.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-1445-test-of-xor-from-shifted-fields.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1449-a-returned-bool-comparison-goes-through-cl.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1449-array-new-of-a-struct-calls-operator-new.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1449-new-array-of-pod-calls-scalar-new.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1449-stores-follow-source-order.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-1451-if-else-blocks-come-in-source-order.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1451-initialisation-order-shows-in-the-prologue.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-1451-zero-held-in-a-register.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1509-a-9044-stamped-renderware-object-can-match.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1509-c-names-are-not-checked-against-labels.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1514-renderwares-compiler-inlines-one-level-of-recursion.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1519-androids-renderware-platform-code-is-opengl.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1523-inline-functions-are-only-emitted-where-theyre-used.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-1549-a-c-global-cant-share-its-asm-labels-name.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1549-registers-saved-after-an-early-return.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1549-renderwares-compiler-saves-registers-and-returns-differently.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1552-cl-13-inlines-a-call-only-in-a-loop.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1552-the-sdks-rwcore-lib-has-the-games-renderware-bytes.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1554-one-return-for-both-arms-keeps-the-push-in-the-prologue.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1554-renderwares-compiler-inlines-what-cl-wont.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1554-rwerror-isnt-in-the-sdk-headers.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1601-a-c-definition-with-the-labels-own-name.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1601-a-draft-can-fail-try-func-all.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1601-a-member-loaded-and-multiplied-by-the-variable.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-1601-an-expression-argument-stops-auto-inlining.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1601-length-le-0-and-not-length-gt-0.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-1628-pcs-renderware-isnt-androids.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1628-renderwares-compiler-keeps-locals-in-argument-slots.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1629-a-chained-assignment-stores-right-to-left.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-1629-a-result-local-set-before-the-test.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1629-accepting-after-a-failed-link-writes-offset-aliases.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1629-check-relocation-loses-track-in-a-run-of-compiled-functions.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1642-a-byte-of-a-shifted-word-loaded-with-xor-and-mov-cl.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1642-a-float-argument-stored-after-a-load-goes-through-an-integer-register.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-1642-renderwares-compiler-copies-st0-before-storing-it.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-1644-a-stack-read-with-no-write-is-an-uninitialised-local.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1652-an-unsigned-count-greater-than-zero-is-jbe.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1654-cl-keeps-a-local-in-an-argument-slot-only-after-an-expression.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1707-a-sum-written-into-both-arms-of-a-ternary.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-1707-an-inlined-helpers-shape-decides-its-rwerror-slots.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1737-a-constant-ternary-argument-is-branchless.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1737-a-local-for-a-size-used-twice.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1737-cl-unrolls-a-two-iteration-loop.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-06-1737-pcs-native-stream-functions-are-in-native-obj.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-1740-a-c-functions-siblings-collide-until-accepted.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1740-a-draft-can-fail-the-functions-that-match.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1740-a-failure-return-at-the-end.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1740-an-inlined-helper-indexes-again-instead-of-a-local.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-1747-a-file-wide-draft-run-demotes-accepted-functions.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1747-cl-reverses-two-struct-copies-in-a-row.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-1747-inline-a-function-whose-own-copy-cant-match.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1803-an-unsigned-byte-greater-than-zero-gives-jbe.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1803-centity-is-0x38-bytes-with-32-bits-of-flags.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-1803-funclets-of-a-file-with-rw-headers-break-the-link.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1805-a-drafts-wrong-targets-fail-other-files.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1805-comparing-a-whole-sdk-object-with-the-game.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1805-renderwares-compiler-doesnt-merge-identical-tails.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-1808-a-function-label-spelt-unlike-androids-source.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-1819-renderwares-compiler-inlines-strlen-as-repne-scasb.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-1819-storing-the-tested-value-gives-cmp-eax-edi.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2004-limits-the-tools-no-longer-have.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2039-a-returned-bool-can-be-a-flag-that-starts-false.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2039-an-inlined-dot-products-terms-come-out-in-another-order.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2039-building-natively-on-windows.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2056-cl-gives-a-static-function-registers-for-arguments.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2056-one-functions-csv-row-can-hold-two-functions.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2056-renderwares-180-over-pi-is-one-ulp-higher.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2101-a-switch-gives-sub-and-je.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2101-accept-writes-offset-aliases-for-compiled-callees.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2101-renderwares-compiler-hoists-a-load-common-to-both-arms.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2101-the-frustum-closest-flags-take-the-sign-bit.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2116-a-fresh-wineserver-per-tool-costs-seconds.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2117-a-switch-on-a-tag-can-go-through-a-version-first.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2117-an-alias-to-a-compiled-functions-label-gets-an-offset.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2118-cphysical-is-0x138-bytes-and-cobject-0x17c.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2135-cheat-enum-this-build.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2137-a-header-inline-checked-with-a-throwaway-caller.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2147-a-sign-bit-test-held-in-a-register.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2147-two-nested-ifs-and-not-one-and.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2148-a-call-before-branches-may-be-hoisted-from-them.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2148-a-constant-is-only-folded-into-a-division-on-its-right.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2149-a-global-made-static-after-accepting-needs-its-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2149-an-integer-comparison-loads-its-left-operand-first.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2149-an-unfolded-constant-expression-is-a-const-global.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2149-pcs-world-objects-keep-a-frame-count-of-their-own.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2149-renderwares-compiler-adds-a-plugin-offset-once.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2150-a-float-left-on-the-stack-past-its-last-use.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2154-android-constants-that-are-data-here.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2155-max-0-is-cmaths-max.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2155-three-floats-going-up-the-stack-are-a-cvector.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2201-a-float-temporary-changes-when-the-load-happens.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2202-a-drafts-static-helper-left-uninlined-breaks-the-nonmatching-link.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2202-a-test-before-a-loop-that-tests-again.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2202-cl-wont-inline-a-small-static-with-a-pointer-difference.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2205-a-label-ld-reads-as-a-hex-number.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2213-a-local-copy-of-a-parameter-loads-before-the-loop-test.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2213-an-int-test-with-jl-then-je-is-less-or-equal.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2216-a-global-array-with-a-constructor-can-overflow-bss.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2216-a-switch-with-no-default-leaves-its-local-in-an-argument-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2216-a-tested-bit-that-shifts-a-byte-is-a-bit-field-through-a-bool.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2229-pcs-save-slots-are-eight-byte-strings.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2231-renderwares-inlining-limit-looks-higher.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2237-a-static-function-only-a-draft-calls-isnt-compiled.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2237-accepting-a-call-to-an-accepted-c-function-writes-an-offset-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2237-the-sdk-objects-name-the-sub-functions-between-their-members.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2240-objects-copied-from-another-checkout-hide-a-renamed-label.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2245-a-clamp-as-min-then-max.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2246-a-block-puts-an-out-local-in-a-dead-parameters-home.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-a-destructors-members-count-down-its-states.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2246-a-jump-tables-blocks-follow-the-source.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-a-local-only-shifts-registers-if-it-survives.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-a-result-local-before-a-switch-loads-ahead-of-the-table.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-a-second-integer-zero-goes-through-a-register.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2246-a-store-between-test-and-jump.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2246-a-table-can-keep-cases-that-go-to-the-default.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-accumulators-get-registers-in-update-order.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-an-inlined-calls-arguments-load-before-its-object.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2246-an-unsigned-to-float-conversion-tests-the-sign.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2246-arms-that-differ-in-a-constant.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-big-frames-sort-slots-by-more-than-size.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-dead-locals-flip-a-commutative-float-operand.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2246-disjoint-block-scopes-share-a-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-eh-states-number-objects-as-they-are-built.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2246-fabs-and-sqrt-make-a-float-expression-double.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2246-float-comparisons-by-flag-test.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2246-how-a-first-empty-case-ends-decides-the-table.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-one-shared-case-body-is-a-range-compare.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-or-return-moves-the-block-to-the-end.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-scratch-registers-rotate-through-a-function.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-slot-references-are-counted-before-merging.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-slots-ignore-declaration-order.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2246-small-exits-are-copied-into-each-jump.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-stdvector-erase-keeps-the-store-ahead-of-the-pops.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2246-the-block-falling-into-a-join-keeps-the-tail.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-the-case-laid-out-last-keeps-the-tail.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2246-the-last-definition-decides-which-static-keeps-the-stack.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2246-the-nesting-of-a-call-decides-its-inlining.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2246-two-divides-by-one-value-share-a-reciprocal.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2246-vtable-loads-alternate-eax-and-edx.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2246-what-a-call-pushes-sets-its-inlining-cost.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2252-a-byte-return-gives-mov-al-and-a-bool-mov-eax.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2252-a-static-function-only-drafts-call-cant-be-accepted.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2252-an-androids-bool-compared-with-true-is-a-plain-test.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2252-cl-folds-a-test-that-stores-null-when-null.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2252-cl-inlines-a-recursive-call-inside-a-loop.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2252-float-not-greater-continue.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2252-functions-filed-under-baim3d-are-baframes.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2255-a-returned-pointer-or-null-is-branchless.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2255-cl-inlines-a-big-function-the-sdk-calls.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2255-movsx-char-table.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2257-a-static-only-drafts-call-is-dropped.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2259-a-pointer-local-for-a-block-takes-a-stack-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2259-cl-doesnt-reload-a-static-whose-address-isnt-taken.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2259-pool-delete-lea-operands.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2304-a-flush-loop-copies-the-node-before-stepping.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2304-a-ternary-in-an-argument-against-two-calls-that-merged.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2304-always-true-if-stops-an-inline.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2304-an-ida-label-starting-with-a-dollar-gets-an-underscore-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2304-animblendsequence-flags-are-read-as-bitfields-and-set-as-a-word.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2304-furniture-labels-swapped.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2310-defined-object-array-grows-bss.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2312-a-switch-over-consecutive-cases-becomes-a-range-check.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2313-a-new-with-no-exception-handling.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2313-rtaniminterpolatorinfo-has-a-field-the-rw36-header-doesnt.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2314-constant-index-aliases-to-the-wrong-label.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2314-two-negated-conditions-for-either-pair.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2315-a-byte-mask-is-and-where-a-cast-is-mov-al.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2315-a-countdown-copy-loop-is-while-i-minus-minus.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-06-2319-a-switch-weighs-a-call-more-than-an-if-chain.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2320-crt-xcu-moves-bss.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2320-one-loop-filling-two-arrays-gives-two-rep-stosd.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-06-2320-pcs-cfont-text-is-8-bit-and-setscale-takes-two-floats.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2323-a-sum-in-two-statements-keeps-its-order.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2323-a-written-out-level-of-recursion-inlines-twice.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2323-cl-unrolls-an-eight-iteration-loop-without-calls.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-06-2323-copying-an-argument-frees-its-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2323-rpuvanim-lib-is-four-objects.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2323-the-sdks-rtanim-h-lacks-anim-key-frame-size.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2325-a-defined-global-with-a-destructor-breaks-the-link.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2326-androids-switch-is-an-if-chain.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2326-vector-deleting-destructor-needs-new-header.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2329-a-static-android-optimised-away.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2330-rounding-up-with-shifts-folds-and-with-division-doesnt.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2331-long-je-in-reach-of-a-short-one.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2331-uninitialised-local-loads-an-argument-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2334-a-helper-taking-arguments-in-ebx-and-edi-is-a-static.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2335-bool-return-of-an-int-gives-test-setne.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2336-a-loop-that-steps-at-its-end-steps-before-the-branch-too.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-06-2336-a-temporary-passes-the-constructors-eax.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2338-a-byte-compared-with-minus-one-is-kept.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2338-furniture-constructor-labels-swapped.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2338-greater-than-minus-one-and-not-ge-zero.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2348-a-call-in-an-argument-is-made-after-the-other-pushes.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-06-2348-a-zeroing-inline-constructor-on-a-bss-global-has-no-initialiser.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2348-delete-array-needs-new-in-the-file.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2348-identical-arms-on-a-constant-index-stay-separate.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2348-inline-copies-come-out-in-declaration-order.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-06-2348-pcs-building-renderer-skips-the-prelit-flag-test.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2348-pcs-key-tables-are-androids-codes-cut-to-a-byte.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-06-2348-pool-flag-reads-have-two-register-orders.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2348-vector-iterator-needs-a-destructor.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-06-2349-a-float-or-chain-puts-its-else-first.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2355-a-second-name-for-one-member-stops-cse.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-06-2357-a-clamp-that-tests-twice-is-min-of-max.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2357-a-float-off-by-one-bit-is-a-folded-product.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-06-2357-a-small-arm-parked-after-the-next-jmp.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-06-2357-rdata-floats-twice-are-file-static-consts.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-06-2358-some-of-the-original-isnt-what-cl-emits.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-06-2359-the-skin-plugins-d3d9-code-is-two-sdk-objects.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0000-a-null-test-of-getweapon-that-android-doesnt-have.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0001-cmp-ax-two-encodings.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0002-a-load-before-a-jump-into-merged-call-copies.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0002-dead-lea-from-an-inline-getter.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0002-min-as-a-macro-keeps-one-copy-of-its-expression.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0006-an-if-around-a-float-against-a-ternary.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0009-a-label-naming-another-function-needs-the-callee-accepted.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0011-a-vtable-entry-with-a-name-of-another-class.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0012-an-inline-getter-moves-a-constant-after-the-next-factor.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0015-an-aligned-global-gives-its-users-an-ebp-frame.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0015-libjpegs-d3dx-labels-are-cdecl.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0017-pool-getindex-adds-and-its-flags-address-turns-round.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0017-vehicle-sizes-from-operator-new.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0019-a-pool-getat-has-no-negative-test-here.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0023-a-reference-to-a-draft-gets-no-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0024-a-call-to-another-files-draft-gets-no-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0024-a-file-static-divisor-becomes-one-reciprocal.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0024-a-loop-test-true-on-entry-is-a-break-at-the-top.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0024-a-static-const-float-is-a-load.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0024-try-func-compares-against-the-last-build.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0029-an-inlined-bool-call-puts-the-failure-first.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0031-a-base-classs-inline-virtuals-come-out-with-the-first-vtable.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0031-a-draft-an-accepted-function-inlines-stays-out-of-ifdef.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0031-cpool-isvalidptr-is-an-if.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0033-a-macro-min-with-a-global-next-doesnt-copy-propagate.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0034-a-dead-pointer-for-a-fourth-byte-is-a-self-assignment.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0034-a-local-keeps-the-fld-fstp-of-a-max.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0034-a-loops-pointer-offset-moves-with-unrelated-expressions.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0034-bitfields-assigned-together-merge-into-one-byte-write.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0034-if-return-true-keeps-an-index-out-of-the-multiply.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0036-global-objects-with-constructors-link-now.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0036-killing-a-build-leaves-its-assemblers-running.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0037-a-global-only-a-draft-uses-grows-bss.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0037-a-zero-default-before-an-if-is-stored-first.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0037-equals-true-is-mov-eax-1-and-cmp.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0041-a-complementary-else-if-merges-identical-tails.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0041-a-constant-times-an-inlines-division-folds-from-either-side.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0041-a-local-used-in-both-branches-keeps-temporaries-out-of-its-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0041-n-minus-one-times-ten-plus-one.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0043-a-low-bits-test-is-and-not-a-signed-remainder.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0043-a-subtracted-size-kept-as-its-own-value.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0043-an-or-of-two-flag-tests-is-two-byte-tests.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0045-a-drafts-address-gets-no-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0045-a-function-label-android-gave-the-wrong-neighbour.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0045-a-locals-signedness-swaps-base-and-index-elsewhere.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0045-a-short-against-minus-one-in-ax-is-66-3d.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0045-ecx-stays-live-across-a-call-to-an-earlier-function-in-the-file.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0046-delete-without-its-own-null-test.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0049-androids-num2deffects-gives-the-originals-registers.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0049-clumpmodelinfos-inlines-are-filed-under-basemodelinfo.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0049-parentheses-keep-a-float-sums-order.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0050-cmaths-pow-and-log10-keep-a-call-out-of-the-schedule.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0051-an-unused-class-local-fixed-a-float-expression.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0051-functions-csv-puts-cutscenecamera-in-cutsceneobject.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0051-junk-after-a-ret-goes-with-short-loop-padding.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0051-n-times-ten-plus-one-is-not-n-times-ten-minus-nine.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0053-a-static-called-with-registers-pins-its-callers-file.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0054-a-divide-then-multiply-by-constants-folds-into-one.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0054-an-early-null-return-is-xor-where-an-if-block-falls-through.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0057-a-getters-byte-shift-can-be-shift-not-mask.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0057-swapping-a-sums-operands-keeps-the-other-float-on-the-stack.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0105-a-global-in-data-means-a-static-local.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0105-a-statement-break-stops-constants-folding.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0105-return-shape-moves-the-pushes.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0108-setcc-al-with-no-xor-is-a-byte-return.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0109-a-callee-earlier-in-the-file-changes-what-survives-a-call.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0109-a-float-in-st0-across-a-branch-is-a-second-local.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0109-a-switchs-case-order-can-be-read-from-the-table.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0113-renderware-unknown-is-rpanisot-and-baclump.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0118-a-null-test-of-a-helper-that-cant-fail.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0118-a-recursive-static-inlines-one-level-on-its-own.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0118-an-sdk-object-can-be-another-version-of-the-file.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0119-a-caller-needs-its-callee-in-the-file.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0119-a-division-keeps-a-float-constant-apart.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0119-a-ternary-reuses-the-argument-register.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0130-try-func-wont-compare-against-a-build-that-doesnt-match.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0134-a-done-flag-loop-is-a-do-while-on-both-tests.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0134-deleting-destructors-with-no-callers-come-from-new-and-delete.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0136-a-long-push-of-a-small-constant-isnt-cl.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0136-a-near-jump-that-would-fit-short.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0136-a-store-in-both-arms-moves-a-register-save.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0136-indexing-the-array-again-orders-the-address.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0136-or-of-two-returns-keeps-the-branches.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0136-zero-then-if-set-keeps-the-branch.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0140-an-unreferenced-inline-can-come-from-the-next-file.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0140-this-build-has-no-pump-while-loading-animations.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0142-a-preset-result-and-break-gives-the-early-mov-eax.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0142-a-repeated-assignment-moves-a-store.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0142-a-static-function-can-take-an-argument-in-eax.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0142-accessors-on-a-bitfield-read-a-byte.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0142-an-if-around-a-do-keeps-a-callee-out-of-line.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0142-an-inline-copy-calls-what-its-inlined-form-inlines.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0142-ida-plugin-callback-labels-fail-the-name-check.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0146-a-case-the-default-covers-makes-a-jump-table.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0146-a-row-copy-indexed-on-both-sides-is-two-cursors.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0146-bytes-packed-with-shifts-are-an-explicit-uint32.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0149-a-cast-pointer-local-moves-a-reload-to-eax.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0149-a-result-local-with-break-tests-the-count-after-zeroing.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0149-accept-misses-the-wrong-operator-new.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0149-eventgroups-used-inlines-sit-before-its-constructor.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0149-flag-declaration-order-decides-the-zero-register.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0149-pool-flush-and-deleting-destructor-come-with-delete.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0149-the-same-assignment-in-both-arms-moves-a-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0206-a-function-calling-one-defined-later-is-emitted-after-it.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0206-a-label-of-the-wrong-function.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0206-a-static-array-written-at-several-offsets-fails-the-data-check.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0206-float-constants-folded-across-a-scale.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0206-labels-that-disagree-with-the-source.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0227-an-int-and-an-unsigned-converted-apart-before-adding.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0227-cl-emits-esp-plus-0-with-a-displacement-byte.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0233-a-call-in-each-branch-merges-the-stack-adjustment.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0233-a-one-character-initialiser-zero-fills-from-the-second-byte.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0233-a-partial-initialiser-zeroes-the-rest-from-another-register.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0233-four-pointer-increments-copy-through-two-pointer-pairs.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0236-accepting-a-call-to-another-files-draft-writes-no-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0236-cl-shares-a-volatile-locals-slot-with-a-later-local.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0236-the-chunk-after-rtbmp-is-five-sdk-objects.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0240-a-constant-times-an-inline-division-is-folded.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0240-a-sum-of-squares-loads-in-member-order.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0240-an-else-arm-laid-out-after-a-later-switch.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0240-fxch-fstp-against-fstp-st1-for-a-dead-value.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0240-randomf-gets-a-second-label.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0250-a-float-initialised-at-its-declaration-is-loaded-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0250-assignment-order-decides-which-float-stays-on-the-x87-stack.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0254-a-compound-multiply-loads-its-target-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0254-a-negated-inline-bool-returned-gives-sete.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0254-a-nested-min-into-a-global-needs-a-local.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0254-both-dot-products-swap-together.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0254-three-early-returns-save-ebx-after-them.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0254-xor-between-two-bools-is-a-caret.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0259-a-byte-table-slot-for-cases-that-equal-the-default.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0302-a-constant-times-the-scaled-screen-stays-two-multiplications.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0303-memset-or-loop-moves-the-inliners-weight.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0303-new-header-removes-the-eh-frame-of-member-destructors.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0310-a-draft-outside-nonmatching-keeps-its-inlines-emitted.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0310-a-loop-counted-by-a-short-gets-a-down-counter.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0310-a-second-copy-of-a-float-constant-is-a-const-float.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0310-epilogue-copied-into-a-break.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0310-min-and-abs-have-labels-from-android-too.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0311-cls-listing-order-tells-identical-functions-apart.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0314-a-flag-set-before-a-loop-stays-on-the-stack.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0315-a-sum-of-members-ignores-the-order-in-the-source.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0316-an-ftol-in-each-arm-means-the-statement-is-in-each-arm.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0317-a-constant-times-a-bracketed-division-keeps-both-multiplications.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0317-a-flag-androids-code-tests-once-scopes-its-locals.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0317-a-real-constant-first-used-in-a-file-sits-with-its-data.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0317-a-reference-to-an-array-element-changes-the-registers.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0317-an-inline-getter-reads-its-global-before-a-call.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0317-declaring-then-assigning-a-vector-gives-a-temporary.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0322-a-call-to-a-function-defined-earlier-keeps-ecx.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0322-a-dead-load-before-a-constant-is-an-if-with-equal-arms.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0322-try-func-compares-against-the-last-build.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0323-a-callee-with-another-label-needs-a-build.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0323-an-unset-local-can-share-a-switchs-result.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0325-without-new-header-new-array-calls-plain-new.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0326-an-or-of-conditions-spilled-a-flag-that-nested-ifs-kept-in-a-register.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0340-a-16-bit-loop-counter-stops-unrolling.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0340-static-key-state-read-through-getpad-calls-it-each-time.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0343-placeholder-vtable-labels-fail-the-name-check.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0346-a-product-of-two-locals-and-a-member-takes-the-locals-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0346-an-array-of-a-class-emits-its-implicit-constructor.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0346-pc-calls-an-out-of-line-transformintoworldspace.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0346-pc-has-one-coronas-lights-mult.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0348-one-load-through-a-copy-rw-compiler.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0351-a-copy-loop-padded-to-16-that-the-original-isnt.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0351-a-zero-displacement-byte-on-esp.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0354-local-structs-constructors-are-emitted-out-of-line.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0359-a-class-with-a-constructor-reaches-a-register-by-assignment.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0359-six-nops-as-loop-padding.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0359-testing-a-flag-apart-moves-a-call-up-a-level.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0400-an-inlined-switch-keeps-its-eh-states.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0401-a-const-static-read-from-memory-is-defined-later.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0403-an-unset-local-reads-a-stack-slot.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0405-an-android-label-can-sit-on-the-wrong-function.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0405-clouds-tables-are-writable-data.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0405-entryexits-swaps-and-padding.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0405-renderonexlusprite-takes-thirteen-arguments.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0405-two-forms-of-the-integer-random-range.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0407-a-callee-defined-above-changes-the-caller.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0407-one-value-in-two-stack-slots-is-two-variables.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0407-parentheses-keep-a-reciprocal-product-together.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0407-the-original-has-a-float-constant-twice.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0413-a-count-in-an-argument-slot-from-a-local-element.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0413-a-refcount-sunk-past-an-inlined-function.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0418-a-draft-that-others-inline-stays-out-of-ifdef.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0418-getters-can-pass-and-still-fail-the-build.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0418-the-neg-of-an-int-before-a-float-add-goes-away.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0419-a-named-local-for-one-table-read-moves-the-others.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0420-self-assignment-of-a-member-is-dropped.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0424-cl-divides-before-multiplying-a-constant-unless-parenthesised.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0427-a-constant-kept-in-a-register-across-two-tests.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0427-an-implicit-destructor-jumps-with-no-vtable-store.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0427-bit-fields-of-char-are-signed-and-show-in-how-they-are-read.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0427-pool-getslot-with-base-and-index-swapped.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0432-a-plugin-offset-added-once-needs-it-external.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0433-a-pointer-defined-after-its-index-is-the-base.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0433-the-protected-code-was-rewritten-and-it-shows.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0434-went-to-a-label-clears-after-the-callee-is-built.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0435-a-case-that-repeats-the-default-keeps-its-table-entry.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0435-a-const-int-compared-with-a-short-is-a-16-bit-compare.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0435-a-one-case-switch-is-dec-and-jne.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0435-a-running-min-from-a-preset-value-stores-it-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0435-a-vector-copied-through-one-slot-is-an-assignment.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0437-a-float-local-stops-constants-folding.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0437-the-order-of-an-or-keeps-a-float-on-the-stack.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0444-a-constant-at-a-second-address-fails-other-functions.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0445-an-unlinked-function-can-decide-an-inlining.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0446-a-byte-loaded-ahead-of-a-branch-from-two-terms.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0446-mov-dec-jne-is-a-one-case-switch.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0451-a-constant-moves-to-the-end-of-a-product.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0451-a-drafts-static-local-needs-an-alias.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0451-an-if-return-inline-stores-each-arm.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0451-zeroing-a-vectors-components-leaves-no-temporary.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0455-a-float-in-rdata-that-isnt-a-constant.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0459-a-failure-flag-set-by-its-own-if-lays-the-failure-first.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0459-a-loops-break-arm-as-else-falls-into-the-code-after.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0459-swapped-global-labels-pass-the-name-check.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0459-two-ifs-where-android-nests-moved-a-far-register.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0500-a-magnitude-the-original-computes-twice.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0500-a-second-dot-product-summed-y-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0500-case-blocks-and-loops-that-return-from-inside.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0501-a-physical-with-no-constructor-inlines-the-entry-list.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0501-model-index-labels-with-the-binarys-names.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0502-a-new-vector-member-moves-a-header-sensitive-function.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0503-a-clamp-that-compares-with-255-twice.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0503-cl-gives-a-file-static-its-own-calling-convention.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0510-a-global-address-and-a-constant-share-a-64-slot-order.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0510-memset-zero-comes-after-the-comparison.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0512-a-bool-assigned-only-constants-is-threaded-away.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0512-a-shifted-size-folds-its-constant.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0512-fsub-of-two-constants-is-a-const-float.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0512-renderwares-compiler-converts-to-int-in-line.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0513-a-byte-loop-counter-gives-a-countdown.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0513-a-divide-then-multiply-split-over-two-statements.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0513-a-pad-inline-that-tests-after-getpad.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0513-an-extra-default-case-grows-the-frame.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0513-shared-case-blocks-show-the-case-order.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0513-two-if-chains-threaded-into-one.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0519-a-clean-draft-can-need-another-drafts-code.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0520-a-macro-missing-from-the-sdk-headers-compiles-to-a-call.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0520-a-test-with-no-jump-is-two-equal-arms.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0520-eh-states-count-inlined-news.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0520-jump-sense-of-a-float-compare.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0520-renderwares-compiler-threads-a-flag-set-in-branches.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0520-the-pc-sdks-rphanim-isnt-androids.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0527-a-dot-product-of-itself-from-a-v3d-goes-z-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0527-a-postdecrement-loop-indexes-with-minus-one.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0530-a-call-to-a-function-another-file-inlines.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0536-a-char-array-cleared-as-one-byte-and-the-rest.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0536-a-field-cl-reloads-in-a-loop.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0536-not-and-test-is-a-complement-and.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0536-p2altmdl-is-five-renderware-objects.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0536-pcs-renderware-checks-an-index-it-loops-over.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0536-pcs-renderware-returns-null-once.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0536-renderwares-compiler-inlines-a-callback-passed-to-an-inlined-function.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0536-renderwares-compiler-orders-error-blocks-backwards.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0538-two-constant-multiplies-stay-apart-with-the-first-on-the-left.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0546-weapon-flags-read-through-a-bool-inline.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0547-a-callers-registers-can-need-a-drafts-body.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0547-a-second-label-for-a-call-to-max-0.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0547-parentheses-keep-a-half-length-common.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0547-reading-a-global-in-both-arms-puts-the-else-last.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0548-a-counter-reset-in-every-branch-is-zeroed-once.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0548-a-local-const-android-inlined-is-a-global-here.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0548-increment-order-in-a-copy-loop.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0550-a-float-constant-folds-through-an-inline-unless-it-goes-through-a-local.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0550-an-inline-flag-test-keeps-the-shift.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0555-a-callees-definition-changes-its-callers.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0555-a-flag-joining-two-paths-lowers-a-calls-weight.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0555-a-string-global-from-another-file-fails-the-name-check.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0555-dinput-is-in-the-platform-sdks-prerelease-folder.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0555-enumerators-in-a-common-header-move-a-global.md` | [Globals and constants](../decompiling.md#globals-and-constants-data) |
| `2026-11-07-0557-a-local-vectors-fields-are-reused-as-its-results.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0608-population-distances-differ-from-android.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0609-an-unaliased-c-global-overlaps-text-ha.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0609-pcs-rpmatfx-isnt-androids.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0613-a-bit-and-a-bool-compared-with-xor.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0614-a-compare-ahead-of-a-sum-is-a-hoisted-common-arm.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0621-a-result-read-back-from-the-stack.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0621-acos-times-a-float-constant.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0621-movzx-on-chars-and-j.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0622-i-plus-one-lets-cl-step-a-pointer.md` | [Loops](../decompiling.md#loops-loops) |
| `2026-11-07-0622-pcs-tristripper-isnt-androids.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0622-renderwares-compiler-tests-a-loops-first-iteration-again.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0622-the-chunk-under-bamesh-is-three-sdk-objects.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0624-an-uninitialised-return-local-lives-in-an-argument-slot.md` | [What the code does](../decompiling.md#what-the-code-does-game) |
| `2026-11-07-0638-a-wrong-label-can-get-a-second-one.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0639-a-test-the-inlined-flush-jumps-past.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0641-two-bit-tests-of-one-word-load-it-once.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0645-cl-keeps-a-value-in-edx-across-a-call-into-its-own-file.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0645-inline-asm-gets-a-frame-only-with-labels.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0645-self-tail-recursion-becomes-a-loop.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0645-testing-bit-31-is-a-shift.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0649-a-comparison-with-the-constant-loaded-first-is-max-with-it-first.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0650-fcom-fzero-then-fchs-is-the-abs-macro.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0651-a-zero-stays-in-a-register-only-as-far-as-the-original-uses-it.md` | [Registers, locals and the stack frame](../decompiling.md#registers-locals-and-the-stack-frame-locals) |
| `2026-11-07-0654-model-flags-16-bit-tests.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0655-object-type-tests-are-if-chains.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0656-a-clamp-spilled-to-the-stack-is-cmaths-not-the-macro.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0656-a-compound-multiply-reorders-where-the-written-out-product-doesnt.md` | [Floats](../decompiling.md#floats-floats) |
| `2026-11-07-0656-simple-transform-zeroes-itself.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0700-zero-fills-of-a-member-as-rep-stosd-is-a-memset-constructor.md` | [Classes, vtables and exception handling](../decompiling.md#classes-vtables-and-exception-handling-classes) |
| `2026-11-07-0701-an-unreferenced-register-call-is-a-static-that-inlined.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0701-chained-assignment-stores-right-to-left.md` | [Statement and expression order](../decompiling.md#statement-and-expression-order-order) |
| `2026-11-07-0702-identical-adjacent-cases-stay-separate.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0702-return-true-after-each-test-lays-it-before-the-body.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0702-sete-al-then-test-al-is-a-bool-set-by-the-first-test.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0710-setne-without-xor-needs-bool8.md` | [Calls and inlining](../decompiling.md#calls-and-inlining-calls) |
| `2026-11-07-0711-jump-table-with-equal-entries.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0715-a-switch-whose-misses-share-one-exit.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
| `2026-11-07-0716-short-loop-padding-in-script4.md` | [The build, the tools and the toolchain](../decompiling.md#the-build-the-tools-and-the-toolchain-tools) |
| `2026-11-07-0830-if-return-true-return-false-has-no-xor.md` | [Conditions, switches and branch layout](../decompiling.md#conditions-switches-and-branch-layout-flow) |
