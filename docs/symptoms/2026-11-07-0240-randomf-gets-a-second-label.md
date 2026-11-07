# randomf fails the name check, and takes a second label

Family: tools

**Symptom:** the bytes match, but `try-func.py` reports `?GetRandomNumberInRange@CGeneral@@SAMMM@Z went to randomf` (the
float overload, `41bd90`), though `*a-global-label-that-isnt-androids*` found made-up names passing. Seen in
`CBirds::Update` (#301), the first accepted function to call it out of line.

**Try:** a second label at the same address with Android's name, as `random` (`407180`) already has for the `int`
overload: `public _ZN8CGeneral22GetRandomNumberInRangeEff` and the label under `randomf:` in
`asm/text/0041bd90_randomf.asm`, then `build.py`. The 37 asm files that call `randomf` are unchanged, and the build matches.
