# 2026-11-13: FAKEMATCH workarounds read off the logging compiler (fml3)

**Done:** worked fmlogA.tsv from the bottom up, up to fml1's claims (sa_modern#625), skipping RenderWare/VC6 ones (sa_modern#459, sa_modern#523,
sa_modern#529: VC6's log has no block, commute or frame lines), sa_modern#438 (static helpers) and sa_modern#551 (the temporary's `lea` is the
front end's). Each workaround was logged with and without its change.
- sa_modern#583 (CSkidmarks::RegisterOne): the frame log shows each block's own reciprocal gets 3 references against SideX's 4,
  and the original needs both ahead of SideX (`frame-model.py whatif`). So the original had one variable for both
  blocks, and the shared `Recip` is its form. The tag is dropped, which closes sa_modern#583.
- sa_modern#454: IsEntityBlockingTarget matches with Android's DotProduct, a `const CVector &n` local and brackets round both
  products of the radius sum. Not taken, as the reference isn't Android's. LiesInsideBoundingBox's split members always
  number x above y.
- sa_modern#492: the health test's `return -1` after the first loop is never cross-jumped into the moved end block.
- sa_modern#613: the original tests a bool before returning. Android's flag followed by `if (!bValid) return false; return true;`
  matches too, so the current form's tag stays.

**Learned:** symptoms 2026-11-13-1214-*.

**Next:** sa_modern#454's LiesInsideBoundingBox needs a form that splits `vDiff` early, or one that frees numbers in another
order.
