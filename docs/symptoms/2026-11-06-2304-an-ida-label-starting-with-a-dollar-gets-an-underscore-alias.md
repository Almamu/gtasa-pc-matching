# An IDA label starting with `$` gets an alias with an underscore in front

Family: tools

**Symptom:** after `--accept`ing `CPtrNodeSingleLink::operator new` (`552380`), which jumps to `CPool::New` at `552240`, the
next `build.py --link-only` fails with ``undefined symbol `_$CPool_CPtrNodeSingle__allocate' referenced in expression``. The
asm's label is `$CPool_CPtrNodeSingle__allocate`, an IDA name with no leading underscore, and the accept wrote
`?New@?$CPool@VCPtrNodeSingleLink@@V1@@@QAEPAVCPtrNodeSingleLink@@XZ,_$CPool_CPtrNodeSingle__allocate` to
`config/aliases/Game/Core/PtrList.csv`, while `config/labels/` has it right, as `$CPool_CPtrNodeSingle__allocate`.

**Try:** when the callee is compiled in the same build, delete the alias row: `CPool::New` was accepted from the same file,
and the build matched without it (#165). Otherwise write the label as the asm has it, with no underscore added.
