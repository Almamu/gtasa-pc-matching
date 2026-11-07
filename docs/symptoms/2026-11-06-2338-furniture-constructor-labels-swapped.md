# The furniture classes' constructor and destructor labels belong to other classes

Family: game

**Symptom:** the asm labelled `_ZN18FurnitureManager_cC2Ev` (`590e20`) builds a `ListItem_c` at 0 and a `List_c` at 0xc, and
`FurnitureManager_c_init` runs it 128 times with a stride of 0x1c over `g_subGroupStore`: it's `FurnitureSubGroup_c`'s.
`_ZN19FurnitureSubGroup_cC2Ev` (`591260`) runs vector constructors of 9 x 0xc and 512 x 0x10 and then a `List_c` at 0x206c,
which is `FurnitureManager_c`'s layout, and `sub_84f300` calls it once on `g_furnitureMan`. The destructors (`590e70`,
`5912e0`) are swapped the same way, as `g_furnitureMan` and `g_subGroupStore` were (`*furniture-labels-swapped*`).
`_ZN16FurnitureGroup_cC2Ev`/`D2Ev` (`590ec0`/`590ed0`) are what `sub_84f350` runs 256 times with a stride of 0x14 over
`g_furnitureStore`, so they're `Furniture_c`'s. `FurnitureGroup_c`'s and `FurnitureEntity_c`'s are the placeholders
`sub_590de0`/`j_nullsub_81` (a `List_c`, 9 x 0xc) and `sub_590e00`/`j_nullsub_19_1` (a `ListItem_c`, 512 x 0x10), filed
under `loadingscreen.cpp`.

**Try:** rename them across `asm/` to their classes' Itanium names (`_ZN19FurnitureSubGroup_cC2Ev` on `590e20`,
`_ZN18FurnitureManager_cC2Ev` on `591260`, `_ZN11Furniture_cC2Ev` on `590ec0`, `_ZN16FurnitureGroup_cC2Ev` on `590de0`,
`_ZN17FurnitureEntity_cC2Ev` on `590e00`, and the `D2Ev`s). Done in #188's PR. With the three globals defined, all ten
compiled from Android's classes with no code of their own and matched; they're left in asm only because the globals can't
be defined yet (`*a-defined-global-with-a-destructor-breaks-the-link*`).
