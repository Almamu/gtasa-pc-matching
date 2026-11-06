# A global without its class in its label

Family: tools

**Symptom:** the bytes match, but `try-func.py` reports `?MaxNumberOfPedsInUse@CPopulation@@2HA went to
MaxNumberOfPedsInUse`: the asm's label for a static member has no class in it, so the name check fails, though Android
declares it in `CPopulation`. `MaxNumberOfCarsInUse` (`CCarCtrl`) was the same, next to labels like
`_ZN8CCarCtrl20CarDensityMultiplierE` that do have it.

**Try:** rename the label to its Itanium name in every asm file that uses it (`grep -rlw <label> asm`, then `sed` with `\b`),
the data file's `public` line and label included, and run `build.py` again before comparing.
`_ZN11CPopulation20MaxNumberOfPedsInUseE` and `_ZN8CCarCtrl20MaxNumberOfCarsInUseE` matched, and the build still ended in
`matches`. Made-up names like `gta3ini_flt1` don't fail the check, but they can be renamed the same way.
