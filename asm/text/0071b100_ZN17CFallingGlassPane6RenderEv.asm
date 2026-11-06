.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferRenderIndexList:byte
extern TempVertexBuffer:byte
extern _ZN6CGlass18RenderHiLightPolysEv:near
extern _ZN6CGlass19CalcAlphaWithNormalEP7CVector:near
extern _ZN6CGlass20RenderShatteredPolysEv:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern fOne:byte
extern unk_858b1c:byte
extern unk_858b90:byte
extern unk_858ca4:byte
extern unk_858f44:byte
extern unk_865374:byte
extern unk_8d5cd8:byte
extern unk_8d5cdc:byte
extern unk_8d5ce0:byte
extern unk_8d5ce4:byte
extern unk_8d5ce8:byte
extern unk_8d5cec:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
extern unk_c4b95e:byte
extern unk_c4b960:byte
extern unk_c4b962:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d974:byte
extern unk_c4d978:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
extern unk_c4d998:byte
extern unk_c4d99c:byte
extern unk_c4d9a0:byte
extern unk_c4d9a4:byte
extern unk_c4d9a8:byte
extern unk_c4d9b8:byte
extern unk_c4d9bc:byte
extern unk_c4d9c0:byte
extern unk_c71b20:byte
extern unk_c71b24:byte
extern unk_c71b28:byte
extern unk_c71b2c:byte
extern unk_c71b30:byte
extern unk_c71b34:byte
public _ZN17CFallingGlassPane6RenderEv
public loc_71b127
public loc_71b12c
public loc_71b1a4
public loc_71b1b2
public loc_71b1e8
public loc_71b1f3
public loc_71b201
public loc_71b43f
public loc_71b450
public loc_71b486
public loc_71b60e
.text segment byte public use32 'CODE'
_ZN17CFallingGlassPane6RenderEv:
sub esp, 050h
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
push ebx
push esi
mov esi, ecx
fld dword ptr [esi + 030h]
push edi
fld dword ptr [esi + 034h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esi + 038h]
fstp dword ptr [esp + 040h]
je short loc_71b127
add eax, 030h
jmp short loc_71b12c
loc_71b127:
mov eax, offset unk_b6f02c
loc_71b12c:
fsubr dword ptr [eax]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 03Ch]
fld dword ptr [eax + 8]
lea eax, [esi + 010h]
fsub dword ptr [esp + 040h]
mov ecx, dword ptr [eax]
fld st(0)
mov edx, dword ptr [eax + 4]
fmul st(0), st(1)
mov eax, dword ptr [eax + 8]
fld st(2)
mov dword ptr [esp + 038h], ecx
fmul st(0), st(3)
lea ecx, [esp + 038h]
faddp st(1), st(0)
mov dword ptr [esp + 03Ch], edx
fld st(3)
mov dword ptr [esp + 040h], eax
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 038h]
push ecx
call near ptr _ZN6CGlass19CalcAlphaWithNormalEP7CVector
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edx, dword ptr [esi + 060h]
add esp, 4
sub ecx, edx
js short loc_71b1a4
cmp ecx, 01F4h
jle short loc_71b1a4
mov dword ptr [esp + 0Ch], 01F4h
jmp short loc_71b1b2
loc_71b1a4:
xor edx, edx
test ecx, ecx
setl dl
dec edx
and edx, ecx
mov dword ptr [esp + 0Ch], edx
loc_71b1b2:
fild dword ptr [esp + 0Ch]
movzx eax, al
mov dword ptr [esp + 0Ch], eax
fmul dword ptr ds:[unk_858f44]
fimul dword ptr [esp + 0Ch]
call near ptr __ftol2
mov bl, al
cmp dword ptr ds:[unk_c71b2c], 07F9h
jge short loc_71b1e8
mov edx, dword ptr ds:[unk_c71b28]
cmp edx, 03FCh
jl short loc_71b1f3
loc_71b1e8:
call near ptr _ZN6CGlass18RenderHiLightPolysEv
mov edx, dword ptr ds:[unk_c71b28]
loc_71b1f3:
mov al, byte ptr [esi + 06Fh]
test al, al
je short loc_71b201
cmp bl, 040h
jae short loc_71b201
mov bl, 040h
loc_71b201:
movzx eax, bl
mov ecx, eax
shl ecx, 8
or ecx, eax
shl ecx, 8
or ecx, eax
shl ecx, 8
or ecx, eax
lea eax, [edx + edx*8]
shl eax, 2
mov dword ptr [eax + unk_c4d970], ecx
mov dword ptr [eax + unk_c4d994], ecx
mov dword ptr [eax + unk_c4d9b8], ecx
mov ecx, 03F000000h
mov dword ptr [eax + unk_c4d974], ecx
mov dword ptr [eax + unk_c4d978], ecx
mov dword ptr [eax + unk_c4d998], ecx
mov ecx, 03F19999Ah
mov dword ptr [eax + unk_c4d99c], ecx
mov dword ptr [eax + unk_c4d9bc], ecx
mov dword ptr [eax + unk_c4d9c0], ecx
movzx eax, byte ptr [esi + 06Ch]
lea ecx, [eax + eax*2]
shl ecx, 3
lea edx, [esp + 044h]
mov dword ptr [esp + 030h], 0
fld dword ptr [ecx + unk_8d5cd8]
fsub dword ptr [eax*8 + unk_c71b30]
fstp dword ptr [esp + 02Ch]
fld dword ptr [ecx + unk_8d5cdc]
lea ecx, [esp + 02Ch]
fsub dword ptr [eax*8 + unk_c71b34]
push ecx
push esi
push edx
fstp dword ptr [esp + 040h]
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
movzx eax, byte ptr [esi + 06Ch]
mov dword ptr [esp + 020h], ecx
lea ecx, [eax + eax*2]
shl ecx, 3
mov dword ptr [esp + 024h], edx
lea edx, [esp + 050h]
fld dword ptr [ecx + unk_8d5ce0]
mov dword ptr [esp + 03Ch], 0
fsub dword ptr [eax*8 + unk_c71b30]
fstp dword ptr [esp + 038h]
fld dword ptr [ecx + unk_8d5ce4]
lea ecx, [esp + 038h]
fsub dword ptr [eax*8 + unk_c71b34]
push ecx
push esi
push edx
fstp dword ptr [esp + 04Ch]
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 040h], eax
movzx eax, byte ptr [esi + 06Ch]
mov dword ptr [esp + 038h], ecx
lea ecx, [eax + eax*2]
shl ecx, 3
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 060h], 0
fld dword ptr [ecx + unk_8d5ce8]
fsub dword ptr [eax*8 + unk_c71b30]
fstp dword ptr [esp + 05Ch]
fld dword ptr [ecx + unk_8d5cec]
lea ecx, [esp + 05Ch]
fsub dword ptr [eax*8 + unk_c71b34]
push ecx
push esi
fstp dword ptr [esp + 06Ch]
lea edx, [esp + 070h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], edx
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 058h], eax
mov dword ptr [esp + 050h], ecx
mov ecx, dword ptr ds:[unk_c71b28]
lea eax, [ecx + ecx*8]
shl eax, 2
mov dword ptr [eax + TempVertexBuffer], edx
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [eax + unk_c4d95c], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [eax + unk_c4d960], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [eax + unk_c4d97c], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [eax + unk_c4d980], edx
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax + unk_c4d984], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [eax + unk_c4d9a0], edx
mov edx, dword ptr [esp + 054h]
mov dword ptr [eax + unk_c4d9a4], edx
mov edx, dword ptr [esp + 058h]
mov dword ptr [eax + unk_c4d9a8], edx
mov eax, dword ptr ds:[unk_c71b2c]
mov word ptr [eax*2 + TempBufferRenderIndexList], cx
lea edx, [ecx + 1]
mov word ptr [eax*2 + unk_c4b95a], dx
lea edi, [ecx + 2]
mov word ptr [eax*2 + unk_c4b95c], di
mov word ptr [eax*2 + unk_c4b95e], cx
mov word ptr [eax*2 + unk_c4b960], di
mov word ptr [eax*2 + unk_c4b962], dx
add eax, 6
add ecx, 3
mov dword ptr ds:[unk_c71b2c], eax
mov dword ptr ds:[unk_c71b28], ecx
mov al, byte ptr [esi + 06Eh]
add esp, 024h
test al, al
je near ptr loc_71b60e
mov edi, dword ptr ds:[unk_c71b24]
cmp edi, 0BF9h
jge short loc_71b43f
mov ebx, dword ptr ds:[unk_c71b20]
cmp ebx, 05FCh
jl short loc_71b450
loc_71b43f:
call near ptr _ZN6CGlass20RenderShatteredPolysEv
mov edi, dword ptr ds:[unk_c71b24]
mov ebx, dword ptr ds:[unk_c71b20]
loc_71b450:
fld dword ptr [esp + 010h]
mov cl, 08Ch
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 041h
jne short loc_71b486
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858ca4]
fmul dword ptr ds:[unk_858b1c]
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_865374]
call near ptr __ftol2
mov cl, al
loc_71b486:
movzx eax, cl
mov ecx, eax
shl ecx, 8
or ecx, eax
shl ecx, 8
or ecx, eax
shl ecx, 8
or ecx, eax
lea eax, [ebx + ebx*8]
shl eax, 2
mov dword ptr [eax + unk_c4d970], ecx
mov dword ptr [eax + unk_c4d994], ecx
mov dword ptr [eax + unk_c4d9b8], ecx
movzx ecx, byte ptr [esi + 06Ch]
lea ecx, [ecx + ecx*2]
fld dword ptr [ecx*8 + unk_8d5cd8]
fmul dword ptr [esi + 068h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [eax + unk_c4d974]
movzx ecx, byte ptr [esi + 06Ch]
lea edx, [ecx + ecx*2]
fld dword ptr [edx*8 + unk_8d5cdc]
fmul dword ptr [esi + 068h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [eax + unk_c4d978]
movzx ecx, byte ptr [esi + 06Ch]
lea ecx, [ecx + ecx*2]
fld dword ptr [ecx*8 + unk_8d5ce0]
fmul dword ptr [esi + 068h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [eax + unk_c4d998]
movzx ecx, byte ptr [esi + 06Ch]
lea edx, [ecx + ecx*2]
fld dword ptr [edx*8 + unk_8d5ce4]
fmul dword ptr [esi + 068h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [eax + unk_c4d99c]
movzx ecx, byte ptr [esi + 06Ch]
lea ecx, [ecx + ecx*2]
fld dword ptr [ecx*8 + unk_8d5ce8]
fmul dword ptr [esi + 068h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [eax + unk_c4d9bc]
movzx ecx, byte ptr [esi + 06Ch]
lea edx, [ecx + ecx*2]
mov ecx, dword ptr [esp + 014h]
fld dword ptr [edx*8 + unk_8d5cec]
mov edx, dword ptr [esp + 018h]
fmul dword ptr [esi + 068h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [eax + unk_c4d9c0]
mov dword ptr [eax + TempVertexBuffer], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + unk_c4d95c], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + unk_c4d960], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + unk_c4d97c], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [eax + unk_c4d980], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + unk_c4d984], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [eax + unk_c4d9a0], ecx
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + unk_c4d9a4], edx
mov dword ptr [eax + unk_c4d9a8], ecx
lea eax, [ebx - 0400h]
mov word ptr [edi*2 + TempBufferRenderIndexList], ax
lea ecx, [ebx - 03FFh]
mov word ptr [edi*2 + unk_c4b95a], cx
lea edx, [ebx - 03FEh]
mov word ptr [edi*2 + unk_c4b95c], dx
mov word ptr [edi*2 + unk_c4b95e], ax
mov word ptr [edi*2 + unk_c4b960], dx
mov word ptr [edi*2 + unk_c4b962], cx
add edi, 6
add ebx, 3
mov dword ptr ds:[unk_c71b24], edi
mov dword ptr ds:[unk_c71b20], ebx
loc_71b60e:
pop edi
pop esi
pop ebx
add esp, 050h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
