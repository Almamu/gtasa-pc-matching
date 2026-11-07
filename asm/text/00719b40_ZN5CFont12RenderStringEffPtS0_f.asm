.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN5CFont10ParseTokenEPcR5CRGBAhPc:near
extern _ZN5CFont16RenderFontBufferEv:near
extern _ZN5CFont9PS2SymbolE:byte
extern fZero:byte
extern _ZN5CFont7DetailsE:byte
extern unk_859520:byte
extern unk_859524:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c716a8:byte
extern unk_c7187c:byte
extern unk_c71a61:byte
extern unk_c71a62:byte
extern unk_c71a63:byte
extern unk_c71a64:byte
extern unk_c71a68:byte
extern unk_c71a6c:byte
extern unk_c71a70:byte
extern unk_c71a74:byte
extern unk_c71a7d:byte
extern unk_c71a7e:byte
extern unk_c71a94:byte
extern unk_c71a95:byte
extern unk_c71a96:byte
extern unk_c71a97:byte
extern unk_c71a98:byte
extern unk_c71a99:byte
extern unk_c71a9a:byte
extern unk_c71a9b:byte
extern unk_c71a9c:byte
extern unk_c71ac8:byte
extern unk_c71acc:byte
public _ZN5CFont12RenderStringEffPtS0_f
public loc_719b77
public loc_719c3d
public loc_719ca3
public loc_719d5d
public loc_719f1b
public loc_719f30
public loc_719f4e
public loc_719ff3
public loc_71a060
public loc_71a071
public loc_71a07d
public loc_71a081
public loc_71a087
public loc_71a08f
public loc_71a0a0
public loc_71a0ac
public loc_71a0d8
.text segment byte public use32 'CODE'
_ZN5CFont12RenderStringEffPtS0_f:
sub esp, 8
movzx eax, byte ptr ds:[unk_c71a94]
cmp word ptr ds:[unk_c71acc], ax
mov edx, dword ptr ds:[_ZN5CFont7DetailsE]
db 089h,054h,024h,00h ; mov dword ptr [esp], edx
je short loc_719b77
call near ptr _ZN5CFont16RenderFontBufferEv
movzx cx, byte ptr ds:[unk_c71a94]
mov edx, dword ptr ds:[_ZN5CFont7DetailsE]
mov word ptr ds:[unk_c71acc], cx
loc_719b77:
mov cl, byte ptr ds:[unk_c71a96]
movsx eax, cl
mov dword ptr [esp + 4], eax
push ebx
push ebp
fild dword ptr [esp + 0Ch]
mov ebp, dword ptr [esp + 020h]
push esi
mov esi, dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
push edi
fnstsw ax
test ah, 044h
jnp near ptr loc_719ca3
fld dword ptr ds:[unk_c71a6c]
mov al, byte ptr ds:[unk_c71a99]
fcomp dword ptr ds:[fZero]
movsx bx, cl
mov cl, byte ptr ds:[unk_c71a97]
mov byte ptr ds:[unk_c71a62], al
mov dword ptr [esp + 028h], edx
mov dl, byte ptr ds:[unk_c71a98]
fnstsw ax
test ah, 044h
mov byte ptr ds:[_ZN5CFont7DetailsE], cl
mov cl, byte ptr ds:[unk_c71a9a]
mov byte ptr ds:[unk_c71a7e], 1
mov byte ptr ds:[unk_c71a61], dl
mov byte ptr ds:[unk_c71a63], cl
mov byte ptr ds:[unk_c71a96], 0
jnp short loc_719c3d
movsx edx, bx
mov dword ptr [esp + 024h], edx
fild dword ptr [esp + 024h]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul st(0), st(1)
fadd dword ptr ds:[unk_c71a70]
fstp dword ptr ds:[unk_c71a70]
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_859524]
fmul st(0), st(1)
fadd dword ptr ds:[unk_c71a74]
fstp dword ptr ds:[unk_c71a74]
fstp st(0)
loc_719c3d:
mov ecx, dword ptr [esp + 02Ch]
movsx eax, bx
mov dword ptr [esp + 024h], eax
push ecx
fild dword ptr [esp + 028h]
push ebp
fild dword ptr ds:[unk_c17048]
push esi
sub esp, 8
fmul dword ptr ds:[unk_859524]
fmul st(0), st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 4]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul st(0), st(1)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp]
fstp st(0)
call near ptr _ZN5CFont12RenderStringEffPtS0_f
mov eax, dword ptr [esp + 03Ch]
mov byte ptr ds:[_ZN5CFont7DetailsE], al
mov byte ptr ds:[unk_c71a61], ah
mov ax, word ptr [esp + 03Eh]
mov byte ptr ds:[unk_c71a96], bl
jmp near ptr loc_719f1b
loc_719ca3:
mov cl, byte ptr ds:[unk_c71a9b]
movsx eax, cl
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_719f30
fld dword ptr ds:[unk_c71a6c]
mov al, byte ptr ds:[unk_c71a99]
fcomp dword ptr ds:[fZero]
movsx bx, cl
mov cl, byte ptr ds:[unk_c71a97]
mov byte ptr ds:[unk_c71a62], al
mov dword ptr [esp + 024h], edx
mov dl, byte ptr ds:[unk_c71a98]
fnstsw ax
test ah, 044h
mov byte ptr ds:[_ZN5CFont7DetailsE], cl
mov cl, byte ptr ds:[unk_c71a9a]
mov byte ptr ds:[unk_c71a7e], 1
mov byte ptr ds:[unk_c71a61], dl
mov byte ptr ds:[unk_c71a63], cl
mov byte ptr ds:[unk_c71a9b], 0
jnp short loc_719d5d
movsx edx, bx
mov dword ptr [esp + 028h], edx
fild dword ptr [esp + 028h]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul st(0), st(1)
fadd dword ptr ds:[unk_c71a70]
fstp dword ptr ds:[unk_c71a70]
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_859524]
fmul st(0), st(1)
fadd dword ptr ds:[unk_c71a74]
fstp dword ptr ds:[unk_c71a74]
fstp st(0)
loc_719d5d:
mov edi, dword ptr [esp + 02Ch]
movsx eax, bx
mov dword ptr [esp + 028h], eax
push edi
fild dword ptr [esp + 02Ch]
push ebp
push esi
sub esp, 8
fstp dword ptr [esp + 03Ch]
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_859524]
fmul dword ptr [esp + 03Ch]
fsubr dword ptr [esp + 034h]
fstp dword ptr [esp + 4]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp]
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17048]
add esp, 014h
push edi
push ebp
fmul dword ptr ds:[unk_859524]
push esi
sub esp, 8
fmul dword ptr [esp + 03Ch]
fsubr dword ptr [esp + 034h]
fstp dword ptr [esp + 4]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul dword ptr [esp + 03Ch]
fsubr dword ptr [esp + 030h]
fstp dword ptr [esp]
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17048]
add esp, 014h
push edi
push ebp
fmul dword ptr ds:[unk_859524]
push esi
sub esp, 8
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 4]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp]
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17048]
add esp, 014h
push edi
push ebp
fmul dword ptr ds:[unk_859524]
push esi
sub esp, 8
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 4]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_859520]
fmul dword ptr [esp + 03Ch]
fsubr dword ptr [esp + 030h]
fstp dword ptr [esp]
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17044]
mov ecx, dword ptr [esp + 034h]
add esp, 014h
push edi
fmul dword ptr ds:[unk_859520]
push ebp
push esi
push ecx
fmul dword ptr [esp + 038h]
push ecx
fadd dword ptr [esp + 030h]
fstp dword ptr [esp]
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17044]
mov edx, dword ptr [esp + 034h]
add esp, 014h
push edi
fmul dword ptr ds:[unk_859520]
push ebp
push esi
push edx
fmul dword ptr [esp + 038h]
push ecx
fsubr dword ptr [esp + 030h]
fstp dword ptr [esp]
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17048]
mov eax, dword ptr [esp + 030h]
add esp, 014h
push edi
fmul dword ptr ds:[unk_859524]
push ebp
push esi
push ecx
fmul dword ptr [esp + 038h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp]
push eax
call near ptr _ZN5CFont12RenderStringEffPtS0_f
fild dword ptr ds:[unk_c17048]
add esp, 014h
push edi
fmul dword ptr ds:[unk_859524]
push ebp
push esi
push ecx
mov ecx, dword ptr [esp + 02Ch]
fmul dword ptr [esp + 038h]
fsubr dword ptr [esp + 030h]
fstp dword ptr [esp]
push ecx
call near ptr _ZN5CFont12RenderStringEffPtS0_f
mov eax, dword ptr [esp + 038h]
mov byte ptr ds:[_ZN5CFont7DetailsE], al
mov byte ptr ds:[unk_c71a61], ah
mov ax, word ptr [esp + 03Ah]
mov byte ptr ds:[unk_c71a9b], bl
loc_719f1b:
add esp, 014h
mov byte ptr ds:[unk_c71a62], al
mov byte ptr ds:[unk_c71a63], ah
mov byte ptr ds:[unk_c71a7e], 0
loc_719f30:
mov ecx, dword ptr ds:[unk_c716a8]
mov edx, offset unk_c7187c
sub edx, ebp
add edx, esi
cmp ecx, edx
jb short loc_719f4e
call near ptr _ZN5CFont16RenderFontBufferEv
mov ecx, dword ptr ds:[unk_c716a8]
loc_719f4e:
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov eax, dword ptr ds:[unk_c71a64]
mov dword ptr [ecx + 0Ch], eax
mov edx, dword ptr ds:[unk_c71a68]
mov dword ptr [ecx + 010h], edx
mov al, byte ptr ds:[_ZN5CFont7DetailsE]
mov byte ptr [ecx + 014h], al
mov dl, byte ptr ds:[unk_c71a61]
mov byte ptr [ecx + 015h], dl
mov al, byte ptr ds:[unk_c71a62]
mov byte ptr [ecx + 016h], al
mov dl, byte ptr ds:[unk_c71a63]
mov eax, dword ptr [esp + 02Ch]
mov byte ptr [ecx + 017h], dl
mov dword ptr [ecx + 018h], eax
mov edx, dword ptr ds:[unk_c71a6c]
mov dword ptr [ecx + 01Ch], edx
mov eax, dword ptr ds:[unk_c71a70]
mov bl, byte ptr [esp + 013h]
mov dword ptr [ecx + 020h], eax
mov edx, dword ptr ds:[unk_c71a74]
mov dword ptr [ecx + 024h], edx
mov al, byte ptr ds:[unk_c71a95]
mov byte ptr [ecx + 029h], al
mov dl, byte ptr ds:[unk_c71a7d]
mov byte ptr [ecx + 02Ah], dl
movzx ax, byte ptr ds:[unk_c71a94]
mov word ptr [ecx + 02Ch], ax
mov dl, byte ptr ds:[unk_c71a7e]
mov byte ptr [ecx + 028h], dl
mov al, byte ptr ds:[unk_c71a9c]
mov byte ptr [ecx + 02Eh], al
add ecx, 030h
cmp esi, ebp
mov dword ptr ds:[unk_c716a8], ecx
jae near ptr loc_71a08f
loc_719ff3:
mov al, byte ptr [esi]
cmp al, 07Eh
jne near ptr loc_71a07d
mov ecx, dword ptr ds:[_ZN5CFont7DetailsE]
xor edx, edx
mov dl, byte ptr ds:[unk_c71ac8]
push 0
lea eax, [esp + 020h]
mov dword ptr [esp + 020h], ecx
push edx
push eax
push esi
call near ptr _ZN5CFont10ParseTokenEPcR5CRGBAhPc
mov edi, eax
mov al, byte ptr ds:[unk_c71a7e]
add esp, 010h
test al, al
jne short loc_71a060
mov al, byte ptr ds:[_ZN5CFont9PS2SymbolE]
test al, al
jne short loc_71a060
mov ecx, dword ptr [esp + 01Ch]
mov dl, byte ptr [esp + 01Eh]
mov bl, byte ptr ds:[unk_c71a63]
mov byte ptr ds:[_ZN5CFont7DetailsE], cl
mov byte ptr ds:[unk_c71a61], ch
mov byte ptr ds:[unk_c71a62], dl
mov byte ptr [esp + 010h], cl
mov byte ptr [esp + 011h], ch
mov byte ptr [esp + 012h], dl
loc_71a060:
cmp esi, edi
mov ecx, dword ptr ds:[unk_c716a8]
mov byte ptr ds:[_ZN5CFont9PS2SymbolE], 0
je short loc_71a087
loc_71a071:
mov dl, byte ptr [esi]
mov byte ptr [ecx], dl
inc ecx
inc esi
cmp esi, edi
jne short loc_71a071
jmp short loc_71a081
loc_71a07d:
mov byte ptr [ecx], al
inc ecx
inc esi
loc_71a081:
mov dword ptr ds:[unk_c716a8], ecx
loc_71a087:
cmp esi, ebp
jb near ptr loc_719ff3
loc_71a08f:
mov byte ptr [ecx], 0
inc ecx
test cl, 3
mov dword ptr ds:[unk_c716a8], ecx
je short loc_71a0ac
mov edi, edi
loc_71a0a0:
inc ecx
test cl, 3
jne short loc_71a0a0
mov dword ptr ds:[unk_c716a8], ecx
loc_71a0ac:
mov al, byte ptr ds:[unk_c71a7e]
test al, al
jne short loc_71a0d8
mov al, byte ptr [esp + 010h]
mov cl, byte ptr [esp + 011h]
mov dl, byte ptr [esp + 012h]
mov byte ptr ds:[_ZN5CFont7DetailsE], al
mov byte ptr ds:[unk_c71a61], cl
mov byte ptr ds:[unk_c71a62], dl
mov byte ptr ds:[unk_c71a63], bl
loc_71a0d8:
pop edi
pop esi
pop ebp
pop ebx
add esp, 8
ret
.text ends
end
