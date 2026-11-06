.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN7CVector9NormaliseEv:near
extern unk_858b8c:byte
extern unk_858ce8:byte
extern unk_c1a318:byte
extern unk_c1a31c:byte
extern unk_c1a43c:byte
public _sub_69A770
public loc_69a844
public loc_69a850
public loc_69a853
public loc_69a8eb
public loc_69a91b
public loc_69a927
public loc_69a92a
public loc_69a9c9
public loc_69a9f9
public loc_69aa05
public loc_69aa08
public loc_69aaa7
public loc_69aad7
public loc_69aae3
public loc_69aae6
public loc_69ab7e
public loc_69abae
public loc_69abce
public loc_69abf0
public loc_69abfc
public loc_69abff
public loc_69ac97
public loc_69acc7
public loc_69acda
public loc_69ad0a
public loc_69ad16
public loc_69ad19
public loc_69adb1
public loc_69ade1
public loc_69aded
public loc_69adf0
public loc_69ae8f
public loc_69aebf
public loc_69aecb
public loc_69aece
public loc_69af6d
public loc_69af9d
public loc_69afa9
public loc_69afac
public loc_69b044
public loc_69b074
public loc_69b090
public loc_69b0b0
public loc_69b0bc
public loc_69b0bf
public loc_69b157
public loc_69b187
public loc_69b19a
.text segment byte public use32 'CODE'
_sub_69A770:
sub esp, 04Ch
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 060h]
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 014h]
push edi
fld dword ptr [eax + 0Ch]
fadd dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 010h]
fsub dword ptr [eax + 4]
mov eax, dword ptr [esi + 014h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 038h], edx
mov ecx, dword ptr [eax + 4]
fstp dword ptr [esp + 064h]
mov dword ptr [esp + 03Ch], ecx
mov edx, dword ptr [eax + 8]
lea ecx, [esp + 038h]
mov dword ptr [esp + 040h], edx
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
xor eax, eax
xor ebp, ebp
mov dword ptr ds:[unk_c1a318], ebp
mov ecx, 6
mov edi, offset unk_c1a43c
rep stosd
mov ecx, dword ptr [esp + 060h]
mov ecx, dword ptr [ecx]
mov edi, dword ptr ds:[unk_c1a318]
mov eax, ecx
cdq
sub eax, edx
sar eax, 1
sub ecx, eax
cmp eax, 4
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 060h], ebp
jl near ptr loc_69abce
fld dword ptr [esp + 038h]
mov ebx, 3
fmul dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], ebx
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 010h]
loc_69a844:
mov edx, dword ptr [esi + 014h]
test edx, edx
je short loc_69a850
add edx, 030h
jmp short loc_69a853
loc_69a850:
lea edx, [esi + 4]
loc_69a853:
test eax, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 020h], ecx
fld dword ptr [esp + 020h]
mov ecx, dword ptr [edx + 4]
fsub st(0), st(3)
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69a8eb
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 018h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69a8eb:
cmp edi, 018h
jge short loc_69a91b
lea ecx, [edi + edi*2]
lea edx, [ecx*4 + unk_c1a31c]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 8], ecx
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69a91b:
mov edx, dword ptr [esi + 014h]
test edx, edx
je short loc_69a927
add edx, 030h
jmp short loc_69a92a
loc_69a927:
lea edx, [esi + 4]
loc_69a92a:
test eax, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 020h], ecx
fld dword ptr [esp + 020h]
mov ecx, dword ptr [edx + 4]
fsub st(0), st(3)
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69a9c9
fld dword ptr [esp + 02Ch]
lea ecx, [ebx - 2]
fmul dword ptr [esp + 064h]
mov dword ptr [esp + 060h], ecx
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 018h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69a9c9:
cmp edi, 018h
jge short loc_69a9f9
lea edx, [edi + edi*2]
lea ecx, [edx*4 + unk_c1a31c]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69a9f9:
mov edx, dword ptr [esi + 014h]
test edx, edx
je short loc_69aa05
add edx, 030h
jmp short loc_69aa08
loc_69aa05:
lea edx, [esi + 4]
loc_69aa08:
test eax, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 020h], ecx
fld dword ptr [esp + 020h]
mov ecx, dword ptr [edx + 4]
fsub st(0), st(3)
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69aaa7
fld dword ptr [esp + 02Ch]
lea ecx, [ebx - 1]
fmul dword ptr [esp + 064h]
mov dword ptr [esp + 060h], ecx
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 018h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69aaa7:
cmp edi, 018h
jge short loc_69aad7
lea edx, [edi + edi*2]
lea ecx, [edx*4 + unk_c1a31c]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69aad7:
mov edx, dword ptr [esi + 014h]
test edx, edx
je short loc_69aae3
add edx, 030h
jmp short loc_69aae6
loc_69aae3:
lea edx, [esi + 4]
loc_69aae6:
test eax, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 020h], ecx
fld dword ptr [esp + 020h]
mov ecx, dword ptr [edx + 4]
fsub st(0), st(3)
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69ab7e
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
fild dword ptr [esp + 01Ch]
fidiv dword ptr [esp + 018h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69ab7e:
cmp edi, 018h
jge short loc_69abae
lea ecx, [edi + edi*2]
lea edx, [ecx*4 + unk_c1a31c]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 8], ecx
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69abae:
add ebx, 4
add ebp, 4
cmp ebx, eax
mov dword ptr [esp + 060h], ebp
mov dword ptr [esp + 01Ch], ebx
jl near ptr loc_69a844
mov ecx, dword ptr [esp + 014h]
fstp st(0)
fstp st(0)
fstp st(0)
loc_69abce:
cmp ebp, eax
jge near ptr loc_69acda
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 010h]
mov edi, edi
loc_69abf0:
mov edx, dword ptr [esi + 014h]
test edx, edx
je short loc_69abfc
add edx, 030h
jmp short loc_69abff
loc_69abfc:
lea edx, [esi + 4]
loc_69abff:
test eax, eax
mov ebx, dword ptr [edx]
mov dword ptr [esp + 020h], ebx
fld dword ptr [esp + 020h]
mov ebx, dword ptr [edx + 4]
fsub st(0), st(3)
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], ebx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69ac97
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 018h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69ac97:
cmp edi, 018h
jge short loc_69acc7
lea edx, [edi + edi*2]
mov edi, dword ptr [esp + 020h]
lea edx, [edx*4 + unk_c1a31c]
mov dword ptr [edx], edi
mov edi, dword ptr [esp + 024h]
mov dword ptr [edx + 4], edi
mov edi, dword ptr [esp + 028h]
mov dword ptr [edx + 8], edi
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69acc7:
inc ebp
cmp ebp, eax
mov dword ptr [esp + 060h], ebp
jl near ptr loc_69abf0
fstp st(0)
fstp st(0)
fstp st(0)
loc_69acda:
xor ebx, ebx
cmp ecx, 4
mov dword ptr [esp + 060h], ebx
jl near ptr loc_69b090
fld dword ptr [esp + 038h]
mov edx, 3
fmul dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], edx
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 010h]
loc_69ad0a:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_69ad16
add eax, 030h
jmp short loc_69ad19
loc_69ad16:
lea eax, [esi + 4]
loc_69ad19:
test ecx, ecx
fld st(2)
mov ebp, dword ptr [eax]
mov dword ptr [esp + 020h], ebp
fadd dword ptr [esp + 020h]
mov ebp, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], ebp
fld st(1)
mov dword ptr [esp + 028h], eax
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69adb1
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 058h]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 014h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 044h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69adb1:
cmp edi, 018h
jge short loc_69ade1
lea eax, [edi + edi*2]
mov edi, dword ptr [esp + 020h]
lea eax, [eax*4 + unk_c1a31c]
mov dword ptr [eax], edi
mov edi, dword ptr [esp + 024h]
mov dword ptr [eax + 4], edi
mov edi, dword ptr [esp + 028h]
mov dword ptr [eax + 8], edi
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69ade1:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_69aded
add eax, 030h
jmp short loc_69adf0
loc_69aded:
lea eax, [esi + 4]
loc_69adf0:
test ecx, ecx
fld st(2)
mov ebp, dword ptr [eax]
mov dword ptr [esp + 020h], ebp
fadd dword ptr [esp + 020h]
mov ebp, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], ebp
fld st(1)
mov dword ptr [esp + 028h], eax
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69ae8f
fld dword ptr [esp + 02Ch]
lea eax, [edx - 2]
fmul dword ptr [esp + 064h]
mov dword ptr [esp + 060h], eax
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 058h]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 014h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 044h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69ae8f:
cmp edi, 018h
jge short loc_69aebf
lea eax, [edi + edi*2]
mov edi, dword ptr [esp + 020h]
lea eax, [eax*4 + unk_c1a31c]
mov dword ptr [eax], edi
mov edi, dword ptr [esp + 024h]
mov dword ptr [eax + 4], edi
mov edi, dword ptr [esp + 028h]
mov dword ptr [eax + 8], edi
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69aebf:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_69aecb
add eax, 030h
jmp short loc_69aece
loc_69aecb:
lea eax, [esi + 4]
loc_69aece:
test ecx, ecx
fld st(2)
mov ebp, dword ptr [eax]
mov dword ptr [esp + 020h], ebp
fadd dword ptr [esp + 020h]
mov ebp, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], ebp
fld st(1)
mov dword ptr [esp + 028h], eax
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69af6d
fld dword ptr [esp + 02Ch]
lea eax, [edx - 1]
fmul dword ptr [esp + 064h]
mov dword ptr [esp + 060h], eax
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 058h]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 014h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 044h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69af6d:
cmp edi, 018h
jge short loc_69af9d
lea eax, [edi + edi*2]
mov edi, dword ptr [esp + 020h]
lea eax, [eax*4 + unk_c1a31c]
mov dword ptr [eax], edi
mov edi, dword ptr [esp + 024h]
mov dword ptr [eax + 4], edi
mov edi, dword ptr [esp + 028h]
mov dword ptr [eax + 8], edi
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69af9d:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_69afa9
add eax, 030h
jmp short loc_69afac
loc_69afa9:
lea eax, [esi + 4]
loc_69afac:
test ecx, ecx
fld st(2)
mov ebp, dword ptr [eax]
mov dword ptr [esp + 020h], ebp
fadd dword ptr [esp + 020h]
mov ebp, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], ebp
fld st(1)
mov dword ptr [esp + 028h], eax
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69b044
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 058h]
fild dword ptr [esp + 01Ch]
fidiv dword ptr [esp + 014h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 044h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69b044:
cmp edi, 018h
jge short loc_69b074
lea eax, [edi + edi*2]
mov edi, dword ptr [esp + 020h]
lea eax, [eax*4 + unk_c1a31c]
mov dword ptr [eax], edi
mov edi, dword ptr [esp + 024h]
mov dword ptr [eax + 4], edi
mov edi, dword ptr [esp + 028h]
mov dword ptr [eax + 8], edi
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69b074:
add edx, 4
add ebx, 4
cmp edx, ecx
mov dword ptr [esp + 060h], ebx
mov dword ptr [esp + 01Ch], edx
jl near ptr loc_69ad0a
fstp st(0)
fstp st(0)
fstp st(0)
loc_69b090:
cmp ebx, ecx
jge near ptr loc_69b19a
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 010h]
loc_69b0b0:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_69b0bc
add eax, 030h
jmp short loc_69b0bf
loc_69b0bc:
lea eax, [esi + 4]
loc_69b0bf:
test ecx, ecx
fld st(2)
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
fadd dword ptr [esp + 020h]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], edx
fld st(1)
mov dword ptr [esp + 028h], eax
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 028h]
je short loc_69b157
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 058h]
fild dword ptr [esp + 060h]
fidiv dword ptr [esp + 014h]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [esp + 060h]
fstp dword ptr [esp + 044h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
loc_69b157:
cmp edi, 018h
jge short loc_69b187
lea edx, [edi + edi*2]
lea eax, [edx*4 + unk_c1a31c]
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [eax + 8], edx
mov edi, dword ptr ds:[unk_c1a318]
inc edi
mov dword ptr ds:[unk_c1a318], edi
loc_69b187:
inc ebx
cmp ebx, ecx
mov dword ptr [esp + 060h], ebx
jl near ptr loc_69b0b0
fstp st(0)
fstp st(0)
fstp st(0)
loc_69b19a:
pop edi
pop esi
pop ebp
pop ebx
add esp, 04Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
