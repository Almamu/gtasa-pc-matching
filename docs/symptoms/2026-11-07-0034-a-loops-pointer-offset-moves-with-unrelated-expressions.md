# A loop's pointer offset moves with expressions elsewhere in the function

Family: loops

**Symptom:** a strength-reduced loop pointer sits at another member's offset, so every displacement in the loop differs and
the register allocation with it, though the code is otherwise the same: `be 38000000` where the original has zone + `0x12`,
in `CTheZones::FindSmallestZoneForPosition`, or `+0xf` for `+2` in `FillZonesWithGangColours`. The offset isn't the first or
the last member the loop touches.

**Try:** look outside the loop. Writing the size before the loop through `pSmallestZone->x2` rather than
`NavigationZoneArray[0].x2` moved the loop's pointer from `y2` to `y1`, with the loop's own source unchanged. In
`FillZonesWithGangColours`, only reading some members through a pointer local and others through `ZoneInfoArray[I]` gave
`+2`: 14 of 126 mixes did (#619).
