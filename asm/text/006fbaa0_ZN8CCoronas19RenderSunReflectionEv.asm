.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferIndicesStored:byte
extern TempBufferRenderIndexList:byte
extern TempBufferVerticesStored:byte
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z18FadeVectorLocation7CVectorf:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN10CTimeCycle13m_VectorToSunE:byte
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather4WindE:byte
extern _ZN8CWeather9FoggynessE:byte
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern unk_85862c:byte
extern unk_858a10:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b8c:byte
extern unk_858c24:byte
extern unk_858c54:byte
extern unk_858c84:byte
extern unk_858ca4:byte
extern unk_85901c:byte
extern unk_87252c:byte
extern unk_872530:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c4d0:byte
extern unk_b7c4d2:byte
extern unk_b7c4d4:byte
extern unk_b7c4d6:byte
extern unk_b7c4d8:byte
extern unk_b7c4da:byte
extern unk_b7ca58:byte
extern unk_c3e010:byte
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
extern unk_c4d9c4:byte
extern unk_c4d9c8:byte
extern unk_c4d9cc:byte
extern unk_c4d9dc:byte
extern unk_c4d9e0:byte
extern unk_c4d9e4:byte
extern unk_c4d9e8:byte
extern unk_c81304:byte
public _ZN8CCoronas19RenderSunReflectionEv
public loc_6fbae4
public loc_6fbd37
public loc_6fbd3c
public loc_6fbf14
public loc_6fbf4a
public loc_6fc115
public loc_6fc16e
.text segment byte public use32 'CODE'
_ZN8CCoronas19RenderSunReflectionEv:
mov eax, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
sub esp, 060h
push ebx
push ebp
push esi
lea esi, [eax + eax*2]
shl esi, 2
fld dword ptr [esi + unk_b7ca58]
push edi
fcomp dword ptr ds:[unk_85901c]
fnstsw ax
test ah, 041h
jne near ptr loc_6fc16e
fld dword ptr [esi + unk_b7ca58]
fsub dword ptr ds:[unk_858c84]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6fbae4
fchs
loc_6fbae4:
fsubr dword ptr ds:[unk_858c24]
fmul dword ptr ds:[unk_872530]
fld dword ptr ds:[fOne]
fsub dword ptr ds:[unk_c81304]
fmulp st(1), st(0)
fld dword ptr ds:[fOne]
fsub dword ptr ds:[_ZN8CWeather9FoggynessE]
fmulp st(1), st(0)
fld dword ptr ds:[fOne]
fsub dword ptr ds:[_ZN8CWeather4WindE]
fmulp st(1), st(0)
fst dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6fc16e
push 0437A0000h
sub esp, 0Ch
mov dword ptr [esp + 038h], 04418C000h
mov ecx, dword ptr [esp + 038h]
mov eax, esp
mov dword ptr [eax], ecx
mov dword ptr [esp + 03Ch], 0445AC000h
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], 0
mov ecx, dword ptr [esp + 040h]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 050h], 0C4684000h
mov dword ptr [esp + 054h], 04513C000h
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 0C4814000h
mov dword ptr [esp + 060h], 045250000h
mov dword ptr [esp + 064h], 0
mov dword ptr [esp + 068h], 045144000h
mov dword ptr [esp + 06Ch], 0C4E7C000h
mov dword ptr [esp + 070h], 0
mov dword ptr [esp + 074h], 0C4CC2000h
mov dword ptr [esp + 078h], 042D40000h
mov dword ptr [esp + 07Ch], 0
mov dword ptr [eax + 8], ecx
call near ptr _Z18FadeVectorLocation7CVectorf
fmul dword ptr [esp + 034h]
mov eax, dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 054h]
add esp, 010h
push 0437A0000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 058h]
fstp dword ptr [esp + 034h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _Z18FadeVectorLocation7CVectorf
fmul dword ptr [esp + 034h]
mov edx, dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 060h]
add esp, 010h
push 0437A0000h
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 034h]
mov dword ptr [ecx + 8], edx
call near ptr _Z18FadeVectorLocation7CVectorf
fmul dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 068h]
mov edx, dword ptr [esp + 06Ch]
add esp, 010h
push 043AF0000h
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 070h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 034h]
mov dword ptr [eax + 8], ecx
call near ptr _Z18FadeVectorLocation7CVectorf
fmul dword ptr [esp + 034h]
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
add esp, 010h
push 0437A0000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 07Ch]
fstp dword ptr [esp + 034h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _Z18FadeVectorLocation7CVectorf
fmul dword ptr [esp + 034h]
movzx edx, word ptr ds:[unk_b7c4d6]
movzx ecx, word ptr ds:[unk_b7c4d0]
add ecx, edx
mov dword ptr [esp + 034h], ecx
add esp, 010h
fmul dword ptr ds:[unk_858c84]
fild dword ptr [esp + 024h]
fmul st(0), st(1)
call near ptr __ftol2
movzx ecx, word ptr ds:[unk_b7c4d8]
mov bl, al
movzx eax, word ptr ds:[unk_b7c4d2]
add eax, ecx
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul st(0), st(1)
call near ptr __ftol2
movzx edx, word ptr ds:[unk_b7c4d4]
mov byte ptr [esp + 012h], al
movzx eax, word ptr ds:[unk_b7c4da]
add edx, eax
mov dword ptr [esp + 024h], edx
fild dword ptr [esp + 024h]
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
mov byte ptr [esp + 013h], al
lea eax, [esi + _ZN10CTimeCycle13m_VectorToSunE]
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 028h]
mov edx, dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858a10]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
mov dword ptr [esp + 02Ch], edx
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858a10]
je short loc_6fbd37
add ecx, 030h
jmp short loc_6fbd3c
loc_6fbd37:
mov ecx, offset unk_b6f02c
loc_6fbd3c:
mov edx, dword ptr [eax]
fxch st(1)
fadd dword ptr [ecx]
fstp dword ptr [esp + 028h]
fadd dword ptr [ecx + 4]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov edx, dword ptr [eax + 8]
fstp dword ptr [esp + 02Ch]
mov dword ptr [esp + 038h], ecx
fld dword ptr ds:[_ZN8CWeather4WindE]
mov dword ptr [esp + 03Ch], edx
fmul dword ptr ds:[unk_858b8c]
lea ecx, [esp + 034h]
mov dword ptr [esp + 03Ch], 0
fadd dword ptr ds:[unk_858b1c]
fstp dword ptr [esp + 030h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 038h]
mov edx, dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858ca4]
mov eax, 2
fld dword ptr [esp + 028h]
movzx ebp, bl
or ebp, 0FFFFFF00h
fadd st(0), st(1)
mov word ptr ds:[TempBufferRenderIndexList], ax
mov word ptr ds:[unk_c4b95e], ax
movzx eax, byte ptr [esp + 012h]
fstp dword ptr ds:[TempVertexBuffer]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858ca4]
mov ecx, 1
fld dword ptr [esp + 02Ch]
shl ebp, 8
mov word ptr ds:[unk_c4b95a], cx
fsub st(0), st(1)
mov word ptr ds:[unk_c4b962], cx
movzx ecx, byte ptr [esp + 013h]
fstp dword ptr ds:[unk_c4d95c]
fld dword ptr [esp + 028h]
or ebp, eax
fsub st(0), st(2)
shl ebp, 8
or ebp, ecx
mov eax, edx
fstp dword ptr ds:[unk_c4d97c]
mov ecx, edx
fld dword ptr [esp + 02Ch]
mov word ptr ds:[unk_c4b95c], 0
fadd st(0), st(1)
mov word ptr ds:[unk_c4b960], 3
mov dword ptr ds:[unk_c4d970], ebp
mov dword ptr ds:[unk_c4d960], edx
fstp dword ptr ds:[unk_c4d980]
mov dword ptr ds:[unk_c4d994], ebp
fld dword ptr [esp + 034h]
mov dword ptr ds:[unk_c4d984], eax
fmul dword ptr ds:[unk_858b34]
mov dword ptr ds:[unk_c4d9b8], ebp
mov dword ptr ds:[unk_c4d9a8], ecx
mov dword ptr ds:[unk_c4d9dc], ebp
fld st(0)
fadd st(0), st(3)
fadd dword ptr [esp + 028h]
fstp dword ptr ds:[unk_c4d9a0]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b34]
fst dword ptr [esp + 018h]
fadd dword ptr [esp + 02Ch]
fsub st(0), st(2)
fstp dword ptr ds:[unk_c4d9a4]
fadd dword ptr [esp + 028h]
fsub st(0), st(2)
fstp dword ptr ds:[unk_c4d9c4]
fld dword ptr [esp + 018h]
fadd st(0), st(1)
fadd dword ptr [esp + 02Ch]
fstp dword ptr ds:[unk_c4d9c8]
fstp st(0)
fstp st(0)
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
xor ebx, ebx
mov dword ptr ds:[unk_c4d9cc], edx
mov dword ptr ds:[unk_c4d974], 0
mov dword ptr ds:[unk_c4d978], 03F800000h
mov dword ptr ds:[unk_c4d998], 03F800000h
mov dword ptr ds:[unk_c4d99c], 03F800000h
mov dword ptr ds:[unk_c4d9bc], 0
mov dword ptr ds:[unk_c4d9c0], 03F000000h
mov dword ptr ds:[unk_c4d9e0], 03F800000h
mov dword ptr ds:[unk_c4d9e4], 03F000000h
mov esi, 6
mov edi, 4
mov dword ptr [esp + 018h], ebx
mov ecx, offset unk_c4d9e8
mov dword ptr [esp + 014h], eax
loc_6fbf14:
mov eax, 066666667h
imul ebx
sar edx, 3
mov eax, edx
shr eax, 01Fh
lea edx, [edx + eax*1 + 03Ch]
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 024h], edx
and eax, 07FFh
test eax, eax
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
jge short loc_6fbf4a
fadd dword ptr ds:[unk_858c54]
loc_6fbf4a:
fmul dword ptr ds:[unk_87252c]
mov eax, 066666667h
imul dword ptr [esp + 018h]
sar edx, 3
fsin
mov eax, edx
shr eax, 01Fh
lea edx, [edx + eax*1 + 01Eh]
mov dword ptr [esp + 024h], edx
mov dword ptr [ecx + 018h], ebp
mov word ptr [esi*2 + TempBufferRenderIndexList], di
lea eax, [edi - 1]
mov word ptr [esi*2 + unk_c4b95a], ax
lea edx, [edi - 2]
mov word ptr [esi*2 + unk_c4b95c], dx
mov word ptr [esi*2 + unk_c4b95e], di
lea edx, [edi + 1]
mov word ptr [esi*2 + unk_c4b960], dx
mov word ptr [esi*2 + unk_c4b962], ax
mov eax, dword ptr [esp + 030h]
mov edx, eax
add ebx, 05A0h
add esi, 6
add edi, 2
add ecx, 048h
fmul dword ptr ds:[unk_85862c]
fild dword ptr [esp + 024h]
faddp st(1), st(0)
fld st(1)
fmul dword ptr [esp + 034h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fst dword ptr [esp + 020h]
fadd dword ptr [esp + 01Ch]
fadd dword ptr [esp + 028h]
fstp dword ptr [ecx - 048h]
fxch st(1)
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 024h]
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 02Ch]
fsub st(0), st(1)
fstp dword ptr [ecx - 044h]
mov dword ptr [ecx - 040h], eax
fld dword ptr [esp + 01Ch]
mov dword ptr [ecx - 0Ch], ebp
fadd dword ptr [esp + 028h]
mov eax, 03F000000h
fsub dword ptr [esp + 020h]
fstp dword ptr [ecx - 024h]
fadd dword ptr [esp + 024h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [ecx - 020h]
mov dword ptr [ecx - 01Ch], edx
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx - 02Ch], 0
mov dword ptr [ecx - 028h], eax
mov dword ptr [ecx - 8], 03F800000h
mov dword ptr [ecx - 4], eax
mov eax, dword ptr [esp + 014h]
add eax, 0384h
add edx, 03CAh
cmp ebx, 07080h
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], edx
jl near ptr loc_6fbf14
mov eax, dword ptr ds:[_RwEngineInstance]
mov dword ptr ds:[TempBufferIndicesStored], esi
xor esi, esi
push esi
push 8
mov dword ptr ds:[TempBufferVerticesStored], edi
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push esi
push 0Eh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 010h
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Ah
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 0Ch
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[unk_c3e010]
mov edx, dword ptr [ecx]
mov eax, dword ptr ds:[_RwEngineInstance]
push edx
push 1
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[TempBufferVerticesStored]
add esp, 040h
push 1
push esi
push ecx
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_6fc115
mov edx, dword ptr ds:[TempBufferIndicesStored]
push edx
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_6fc115:
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push esi
push 0Eh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push esi
push 0Ch
call dword ptr [edx + 020h]
add esp, 030h
mov dword ptr ds:[TempBufferIndicesStored], esi
mov dword ptr ds:[TempBufferVerticesStored], esi
loc_6fc16e:
pop edi
pop esi
pop ebp
pop ebx
add esp, 060h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
