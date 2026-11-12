# VC6 inlines baimage's copy helpers where the original does

Family: calls

**Symptom:** a RenderWare draft written for cl 13 says the original inlines a helper "here but calls it there" and keeps
it external or bends the caller to get one of the two. In baimage.c the original inlines `ImageStraightCopy` and
`ImageConvertDepth` into `RwImageCopy`, and `RwImageApplyMask` inlines `RwImageCopy` twice, the first copy still calling
both helpers out of line; `RwImageCreate`, `RwImageDestroy` and `RwImageFreePixels` are inlined there too.

**Try:** the SDK's plain forms, built with VC6 (#1832): both helpers `static` (as Android and the SDK's object have
them), and nothing else. VC6 makes the same choices as the original, the helpers still get their own addresses from
`RwImageApplyMask`'s calls, and all four functions matched. One PC difference showed up only once the helper was out
of line: `RwImageApplyMask` tests `ImageStraightCopy`'s result too (`call 803790` falls into the same `test eax, eax`
as `ImageConvertDepth`'s), so PC's `RwImageCopy` is
`if (!ImageStraightCopy(destImage, sourceImage)) destImage = NULL;` where Android drops the test. Inlined into
`RwImageCopy` itself the test is folded away, which is why its own bytes don't show it.
