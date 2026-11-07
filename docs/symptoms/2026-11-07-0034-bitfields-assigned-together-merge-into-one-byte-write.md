# Bitfields assigned together merge into one byte write

Family: classes

**Symptom:** `mov byte ptr [eax], 5` where the original reads the byte, masks it with `0xe5`, ors in 5 and later has a
separate `and byte ptr [eax], 0x1f`, in `CTheZones::InitZonesPopulationSettings`.

**Try:** the statements between the bitfield assignments keep them apart. Android sets all three of the byte's fields
first. The original sets `ZonePopulationType`, then the next byte's `ZonePopulationRace`, `DealerStrength` and the gang
strengths, and only then `RadarMode` and `bNoCops`. A counter of `UInt16` also counted down in `ecx` where `Int32` compares
the pointer against its end, as the original does. The inline clear of 10 bytes there is `memset`, not a loop.
