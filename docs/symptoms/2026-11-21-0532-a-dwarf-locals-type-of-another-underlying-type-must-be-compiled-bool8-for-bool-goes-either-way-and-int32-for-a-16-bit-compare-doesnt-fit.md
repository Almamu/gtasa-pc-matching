# A DWARF local's type of another underlying type must be compiled: bool8 for bool goes either way, int32 for a 16-bit compare doesn't fit

Family: locals

**Symptom:** libGTASA's DWARF gives a local or parameter a type that isn't ours under another spelling but another
type (`bool8`, which is `unsigned char` here, for our `bool`; `int32` for our `int16`), so unlike a typedef respelling
([11-21-0401](2026-11-21-0401-libgtasas-dwarf-keeps-typedef-names-so-a-plain-int-there-backs-int-over-int32.md)) it
can move cl's bytes.

**Try:** compile each one; typ's sweep (#3670, ~7,400 functions with both DWARFs) found both outcomes:

- `bool` to `bool8` gave the same bytes for two locals set and tested in the function, which took the DWARF's type:
  `CObject::ObjectDamage`'s `hasExploded` (5a0d90, `xor bl, bl; mov bl, 1`) and `CPed::PreRenderAfterTest`'s
  `shadowAllowed` (5e65a0):

  ```cpp
  bool8 hasExploded = false;
  ```

  For a local that is returned it didn't: `RpGeometryReplaceOldMaterialWithNewMaterial`'s `retval` (734de0, DWARF
  bool8 at 1008) is 19 bytes off as `bool8` (the registers differ from the `numMeshes` load on), so it stays `bool`
  under FAKEMATCH #3324.
- `int16` to `int32` where PC compares the 16-bit value wasn't neutral: `CVisibilityPlugins::GetModelInfo`'s
  `index` (732260, DWARF int32 at 651) is 13 bytes off as `int32` (cl sign-extends the load, where PC reads and
  compares the word, `mov ax`/`cmp`), so it stays `int16`, tagged #3324:

  ```cpp
      // FAKEMATCH (#3324): libGTASA's DWARF declares index int32 (line 651); as an int32 the function is 13 bytes off
      // (cl sign-extends the load, where PC reads and compares the 16-bit word)
      int16 index = ATOMICPLG(pAtomic, m_modelId);
      if (index == -1)
          return NULL;
  ```

typ also listed 75 qualifier differences (a `const` or pointer shape, such as `float` against `const float` 23 times)
as leads, untouched (typ's `fm/typ/qual-leads.txt`).
