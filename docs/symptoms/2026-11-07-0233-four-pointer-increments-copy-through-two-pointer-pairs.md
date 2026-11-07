# Four pointer increments copy through two pointer pairs

Family: loops

**Symptom:** a row copy inside a loop reads and writes its first eight bytes through one pair of pointers and the rest
through a second pair 0x10 further on (`lea ecx, [eax + 10h]` / `lea edx, [esi + 10h]`, then `[ecx - 8]` to `[ecx + 0ch]`),
advancing both pairs by the strides, where yours copies all 32 bytes through one pair. The loop needs seven registers, so
the outer loop's counter and destination go to the stack. Seen in the roadsign `drawPlateTextEE` (#293).

**Try:** write the copy as `*_dst64++ = *_src64++;` four times on `uint64` pointers. Android's indexed `_dst64[0] =
_src64[0]` ... `[3]`, a `for (k < 4)` loop over either form, `uint32` or byte loops, `memcpy` and struct copies all gave one
pointer pair or a real loop. An 8-byte struct of two `uint32` with the same four increments also matched. The car plates' byte copy (#292)
likewise only matched through cursor locals.
