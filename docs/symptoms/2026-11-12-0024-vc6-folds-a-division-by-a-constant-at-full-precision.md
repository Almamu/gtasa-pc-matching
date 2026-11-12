# VC6 folds a division by a constant into its reciprocal at full precision

Family: data

**Symptom:** a float constant read from `.rdata` is one unit in the last place off: the data check says `data at 884634
differs: e02e6542 against e12e6542` (`RwMatrixQueryRotate`, 7f2720), where the source multiplies by
`((RwReal)180) / rwPI`, which VC6 folds to 0x42652ee0 like cl 13.

**Try:** divide by the inverse instead, `nRadians / (rwPI / ((RwReal)180))`: VC6 turns the division into a multiply by
the reciprocal, folded at full precision, which is the original's 0x42652ee1. Writing pi as a double
(`(RwReal)(180.0 / 3.1415926535)`) gives the same constant.
