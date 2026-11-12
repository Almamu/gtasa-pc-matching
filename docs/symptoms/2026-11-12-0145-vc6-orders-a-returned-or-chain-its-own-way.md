# VC6 orders a returned chain of ORs its own way, and an assigned one in source order

Family: expressions

**Symptom:** a small function returns several masked and shifted bytes ORed together. Under VC6 `/O2 /G5 /Ob2` its loads
and ORs come in another order than the original's, and no order of the operands in the source changes it (six tried for
`D3D9ConvR8G8B8A8ToA8R3G3B2`, 800a10, including every bracketing). Seen in d3d9convrt.c's `D3D9ConvR8G8B8A8ToA4R4G4B4`
(8009d0), `D3D9ConvR8G8B8A8ToA8R3G3B2` (800a10) and `D3D9ConvR8G8B8A8ToR4G4B4` (800a40).

**Try:** assign the expression to a local and return the local:

```c
RwUInt32 pixOut;

pixOut = (rgbIn->alpha << 8) | (rgbIn->red & 0xe0) | ((rgbIn->green & 0xe0) >> 3) | (rgbIn->blue >> 6);
return pixOut;
```

VC6 then follows the source's order, and all three match. Casting each byte to `RwUInt32` before masking also matches
all three. The file's other converters, which already matched as a returned expression, match in either form too.
Tagged FAKEMATCH #1891, as nothing says which of the two the original had.
