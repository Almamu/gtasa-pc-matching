# libjpeg's labels that name D3DX are the game's cdecl copy

Family: tools

**Symptom:** the game's code calls libjpeg functions whose asm labels are D3DX's `__stdcall` names
(`?jpeg_CreateCompress@D3DX@@YGXPAUjpeg_compress_struct@1@HI@Z`, `?jpeg_set_defaults@D3DX@@...`), but the caller pops
their arguments itself (`JPegCompressScreen` pops five calls' worth with one `add esp, 20h`) and the functions end in a
plain `ret`. `jpeg_read_scanlines` at `5c8690` is labelled `?jpeg_start_output@D3DX@@YGHPAUjpeg_decompress_struct@1@H@Z`.

**Try:** declare them as libjpeg's ordinary C++ (cdecl) functions, with libjpeg's names: the name check leaves out
`Libraries/` addresses, so the labels don't have to agree, and `--accept` writes aliases to them as they are. libjpeg's
`boolean` is an `unsigned char` here (`mov al, 1`, `test al, al`).
