# A switch's case groups, read from its index table

Family: flow

**Symptom:** a switch over a dense enum compiles to a byte index table and a short table of targets
(`movzx ecx, byte ptr [eax + table]; jmp dword ptr [ecx*4 + targets]`), and the case bodies come out in a different order
and number from Android's, which repeats identical bodies under separate case lists. Seen in
`CAEPedAudioEntity::HandlePedSwing` (`4e1a40`): Android has the "fist" body five times, PC has it once, last.

**Try:** read the index table in the asm (one byte per case value, from the lowest), group the cases by the target they
share, and write one case list per target in the order the targets' code appears. The value that goes to the code after the
switch is the default. Inside each body, the order of the stores shows the order of the statements. `HandlePedSwing`
matched with six groups (#124).
