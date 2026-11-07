# A 16-byte-aligned global gives every function that uses it an ebp frame

Family: locals

**Symptom:** the function's code is right, but the original starts with `push ebp; mov ebp, esp` and addresses its
arguments and locals from `ebp`, where ours has an `esp` frame. `CopyCameraRasterScanlineToTexture` and
`JPegDecompressToRaster` (`jpeg.cpp`, #218) were like that, while their neighbours in the file weren't; what the two have
in common is `gJPegScanline`, at `bd0170`, which Android declares `__attribute__((aligned(16)))`.

**Try:** declare the global `__declspec(align(16))` (`static __declspec(align(16)) uint8 gJPegScanline[2560];`). Both
functions then got the `ebp` frame and matched, though nothing on their stack needs that alignment. A function in an
otherwise `esp`-framed file that has an `ebp` frame for no visible reason may be using an aligned global.
