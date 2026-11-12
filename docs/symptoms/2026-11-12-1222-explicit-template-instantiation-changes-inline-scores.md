# An explicit template instantiation changes what its members inline

Family: calls

**Symptom:** a member of a class template refuses to inline small members of the same template (or an inline constructor)
that the original inlines, and the logging compiler scores them high (`early=51 weighted=393` for a one-call
`ComputeSeekPos`), though another file's copy of the same template code inlines them with every score `-1`
(`cost78=0`, `flags64=1848` where the refusing copy has `186a`). Seen in script9.cpp's
`CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateSubTask` (496270), whose members were brought
out by `template ... ::CreateFirstSubTask(CPed *);`-style explicit instantiations, against script10.cpp's
`CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>`, instantiated by a `new` in ProcessCommands1900To1999.

**Try:** remove the explicit instantiations and let the code that uses the template (here ProcessCommands1700To1799's
`new`, compiled as a draft outside `NONMATCHING`) instantiate it implicitly. `CreateSubTask` then inlines
`CTaskSimpleCarDriveTimed`'s constructor and `ComputeSeekPos` and matches, and `CreateNextSubTask` (496080) matches in
script10.cpp's form. A member the original calls out of line (`ComputeSeekPos`, 496dc0) then needs a compiled caller
that calls it, as `ControlSubTask` (a draft) does.
