# Masking a byte's top bit off with `~0x80`

Family: flow

**Symptom:** a switch on a byte's low bits, after a test of its top bit, reads `mov al, [x]` / `test al, al` / `jns` /
`movzx eax, al` / `and eax, 0FFFFFF7Fh`, where yours zero-extends first (`xor eax, eax` / `mov al, [x]`) and masks with
`and eax, 7Fh`.

**Try:** write the mask as `& ~0x80`, not Android's `& 0x7f`: the promoted int keeps all its other bits, so `cl` neither
narrows the `and` nor moves the extension before the test (`CTheScripts::ProcessAllSearchLights`, 4939f0, #70).
