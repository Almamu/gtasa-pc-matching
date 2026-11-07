# A clean draft can need another draft's code

Family: tools

**Symptom:** a function compares clean with `try-func.py ... --draft`, and with its own `#ifdef` gone `--accept` fails. There are three
ways this goes, as `--draft` compiles everything under `NONMATCHING` and `--accept` doesn't:

- it doesn't compile, as it uses a function only declared inside another `#ifdef` (`Process_FlyBy`, `FindSplinePathPositionFloat`);
- it differs by a few bytes around a call, as cl schedules differently when it can see the callee's body (`BoneNode_c::Limit`, `EulerToQuat`);
- it `isn't in` the file, as it's static or a template, and only a draft refers to it (`FreeWrapper` and `RwEngineInit`,
  `rwSetHierarchyRoot` and `_rwFramePurgeClone`, `CPool<CColModel>::Delete` and `CColModel::operator delete`).

**Try:** take the other function out of its `#ifdef` too and leave its row a draft, as in
[this one](2026-11-07-0418-a-draft-that-others-inline-stays-out-of-ifdef.md). It's compiled, but not linked in the matching build.
