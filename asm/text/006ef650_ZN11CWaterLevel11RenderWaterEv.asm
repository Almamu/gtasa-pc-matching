.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN8CWeather8WavynessE:byte
extern TempBufferIndicesStored:byte
extern TempBufferRenderIndexList:byte
extern TempBufferVerticesStored:byte
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _Z10LittleTestv:near
extern _Z12DefinedStatev:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN11CWaterLevel11m_aVerticesE:byte
extern _ZN11CWaterLevel12m_aTrianglesE:byte
extern _ZN11CWaterLevel14SetCameraRangeEv:near
extern _ZN11CWaterLevel18m_nNumOfWaterQuadsE:byte
extern _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_:near
extern _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_:near
extern _ZN11CWaterLevel22m_nNumOfWaterTrianglesE:byte
extern _ZN11CWaterLevel15RenderBoatWakesEv:near
extern _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldXE:byte
extern _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldYE:byte
extern _ZN11CWaterLevel35m_NumBlocksOutsideWorldToBeRenderedE:byte
extern _ZN5CGame23CanSeeWaterFromCurrAreaEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern __ftol2:near
extern _rand:near
extern fOne:byte
extern gpSeaBedTex:byte
extern sniperZoomValue:byte
extern sub_6e6870:near
extern sub_6e6a10:near
extern unk_858620:byte
extern unk_858b58:byte
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_858cec:byte
extern unk_859018:byte
extern unk_859a94:byte
extern unk_87216c:byte
extern unk_872170:byte
extern unk_872174:byte
extern unk_8d3808:byte
extern unk_8d380c:byte
extern unk_8d3824:byte
extern unk_8d3828:byte
extern unk_8d382c:byte
extern unk_8d3830:byte
extern unk_8d3834:byte
extern unk_8d3928:byte
extern unk_8d392c:byte
extern unk_8d3930:byte
extern unk_8d3934:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c508:byte
extern unk_b7c50c:byte
extern unk_b7c510:byte
extern unk_b7c514:byte
extern unk_c21168:byte
extern unk_c2116c:byte
extern unk_c2116d:byte
extern unk_c2116e:byte
extern unk_c2116f:byte
extern unk_c21170:byte
extern unk_c21174:byte
extern unk_c21178:byte
extern unk_c2117c:byte
extern unk_c21180:byte
extern unk_c21184:byte
extern unk_c21c94:byte
extern unk_c22856:byte
extern unk_c22858:byte
extern unk_c2285a:byte
extern unk_c22890:byte
extern unk_c22894:byte
extern unk_c228a8:byte
extern unk_c228dc:byte
extern unk_c22912:byte
extern unk_c22914:byte
public _ZN11CWaterLevel11RenderWaterEv
public loc_6ef6e0
public loc_6ef736
public loc_6ef73b
public loc_6ef76a
public loc_6ef7b4
public loc_6ef7c9
public loc_6ef7cb
public loc_6ef7d9
public loc_6ef7ee
public loc_6ef7f3
public loc_6ef7f7
public loc_6ef816
public loc_6ef827
public loc_6ef82a
public loc_6ef84f
public loc_6ef866
public loc_6ef869
public loc_6ef877
public loc_6ef8b9
public loc_6ef956
public loc_6ef97b
public loc_6ef9c6
public loc_6ef9eb
public loc_6efa0a
public loc_6efa5d
public loc_6efb72
public loc_6efbd0
public loc_6efcad
public loc_6efcbb
public loc_6efcd3
public loc_6efd83
public loc_6efe5e
public loc_6efe73
public loc_6efe82
public loc_6efeac
public loc_6f0056
public loc_6f0064
public loc_6f00a6
public loc_6f00c3
.text segment byte public use32 'CODE'
_ZN11CWaterLevel11RenderWaterEv:
sub esp, 05Ch
push ebx
push ebp
push esi
push edi
call near ptr _ZN5CGame23CanSeeWaterFromCurrAreaEv
test al, al
je near ptr loc_6f00c3
call near ptr _ZN11CWaterLevel14SetCameraRangeEv
call near ptr _Z12DefinedStatev
mov eax, dword ptr ds:[gpSeaBedTex]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
xor ebx, ebx
push 1
mov dword ptr ds:[TempBufferIndicesStored], ebx
mov dword ptr ds:[TempBufferVerticesStored], ebx
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Eh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push ebx
push 01Eh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 0Ch
call dword ptr [eax + 020h]
mov eax, dword ptr ds:[_ZN11CWaterLevel35m_NumBlocksOutsideWorldToBeRenderedE]
add esp, 030h
xor ebp, ebp
cmp eax, ebx
jle near ptr loc_6ef877
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_6ef6e0:
movsx esi, word ptr [ebp*2 + _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldXE]
movsx edi, word ptr [ebp*2 + _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldYE]
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
mov dword ptr [esp + 024h], esi
mov dword ptr [esp + 028h], edi
fild dword ptr [esp + 024h]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr ds:[unk_858b58]
fsub dword ptr ds:[unk_859a94]
fild dword ptr [esp + 028h]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr ds:[unk_858b58]
fsub dword ptr ds:[unk_859a94]
fstp dword ptr [esp + 030h]
je short loc_6ef736
add eax, 030h
jmp short loc_6ef73b
loc_6ef736:
mov eax, offset unk_b6f02c
loc_6ef73b:
fsubr dword ptr [eax]
mov byte ptr [esp + 013h], 1
fld dword ptr [eax + 4]
fsub dword ptr [esp + 030h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_8d3934]
fnstsw ax
test ah, 5
jnp short loc_6ef76a
mov byte ptr [esp + 013h], bl
loc_6ef76a:
cmp esi, ebx
mov byte ptr [esp + 012h], bl
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 014h], 03F800000h
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 018h], 03F800000h
jl short loc_6ef7f7
cmp edi, ebx
jl short loc_6ef7f7
cmp esi, 0Ch
jge short loc_6ef7f7
cmp edi, 0Ch
jge short loc_6ef7f7
xor al, al
cmp esi, ebx
mov byte ptr [esp + 012h], bl
jne short loc_6ef7b4
mov dword ptr [esp + 014h], 03D23D70Ah
jmp short loc_6ef7c9
loc_6ef7b4:
cmp esi, 0Bh
jne short loc_6ef7cb
mov dword ptr [esp + 01Ch], 03F75C28Fh
mov dword ptr [esp + 014h], 03F800000h
loc_6ef7c9:
mov al, 1
loc_6ef7cb:
cmp edi, ebx
jne short loc_6ef7d9
mov dword ptr [esp + 018h], 03D23D70Ah
jmp short loc_6ef7ee
loc_6ef7d9:
cmp edi, 0Bh
jne short loc_6ef7f3
mov dword ptr [esp + 020h], 03F75C28Fh
mov dword ptr [esp + 018h], 03F800000h
loc_6ef7ee:
mov byte ptr [esp + 012h], 1
loc_6ef7f3:
db 03Ah,0C3h ; cmp al, bl
je short loc_6ef82a
loc_6ef7f7:
cmp byte ptr [esp + 013h], bl
push 03F800000h
push ebx
je short loc_6ef816
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 024h]
push ecx
push edx
push edi
push esi
call near ptr sub_6e6a10
jmp short loc_6ef827
loc_6ef816:
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 024h]
push eax
push ecx
push edi
push esi
call near ptr sub_6e6870
loc_6ef827:
add esp, 018h
loc_6ef82a:
cmp byte ptr [esp + 012h], bl
je short loc_6ef869
cmp byte ptr [esp + 013h], bl
je short loc_6ef84f
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 020h]
push edx
push eax
push 03F800000h
push ebx
push edi
push esi
call near ptr sub_6e6a10
jmp short loc_6ef866
loc_6ef84f:
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 020h]
push ecx
push edx
push 03F800000h
push ebx
push edi
push esi
call near ptr sub_6e6870
loc_6ef866:
add esp, 018h
loc_6ef869:
mov eax, dword ptr ds:[_ZN11CWaterLevel35m_NumBlocksOutsideWorldToBeRenderedE]
inc ebp
cmp ebp, eax
jl near ptr loc_6ef6e0
loc_6ef877:
cmp dword ptr ds:[TempBufferVerticesStored], ebx
je short loc_6ef8b9
call near ptr _Z10LittleTestv
mov eax, dword ptr ds:[TempBufferVerticesStored]
push 1
push ebx
push eax
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_6ef8b9
mov ecx, dword ptr ds:[TempBufferIndicesStored]
push ecx
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_6ef8b9:
mov edx, dword ptr ds:[_RwEngineInstance]
push ebx
push 8
mov dword ptr ds:[TempBufferVerticesStored], ebx
mov dword ptr ds:[TempBufferIndicesStored], ebx
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[unk_8d3930]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 2
call dword ptr [ecx + 020h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_c22890]
add esp, 010h
fmul dword ptr ds:[unk_8d392c]
fld dword ptr ds:[unk_859018]
fmul st(0), st(1)
fadd dword ptr ds:[unk_8d3824]
fstp dword ptr ds:[unk_8d3824]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_c22894]
fmul dword ptr ds:[unk_8d392c]
fld dword ptr ds:[unk_859018]
fmul st(0), st(1)
fadd dword ptr ds:[unk_8d3828]
fstp dword ptr ds:[unk_8d3828]
fld dword ptr ds:[unk_8d3824]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6ef956
fld dword ptr ds:[unk_8d3824]
fsub dword ptr ds:[fOne]
fstp dword ptr ds:[unk_8d3824]
loc_6ef956:
fld dword ptr ds:[unk_8d3828]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6ef97b
fld dword ptr ds:[unk_8d3828]
fsub dword ptr ds:[fOne]
fstp dword ptr ds:[unk_8d3828]
loc_6ef97b:
fxch st(1)
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_8d382c]
fstp dword ptr ds:[unk_8d382c]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_8d3830]
fstp dword ptr ds:[unk_8d3830]
fld dword ptr ds:[unk_8d382c]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6ef9c6
fld dword ptr ds:[unk_8d382c]
fsub dword ptr ds:[fOne]
fstp dword ptr ds:[unk_8d382c]
loc_6ef9c6:
fld dword ptr ds:[unk_8d3830]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6ef9eb
fld dword ptr ds:[unk_8d3830]
fsub dword ptr ds:[fOne]
fstp dword ptr ds:[unk_8d3830]
loc_6ef9eb:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edx, eax
and edx, 0FFFh
test edx, edx
mov dword ptr [esp + 028h], edx
fild dword ptr [esp + 028h]
jge short loc_6efa0a
fadd dword ptr ds:[unk_858c54]
loc_6efa0a:
fmul dword ptr ds:[unk_872174]
and eax, 01FFFh
test eax, eax
mov dword ptr [esp + 028h], eax
fld st(0)
fsin
fmul dword ptr ds:[_ZN8CWeather8WavynessE]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_8d3824]
fstp dword ptr ds:[unk_c21184]
fcos
fmul dword ptr ds:[_ZN8CWeather8WavynessE]
fmul dword ptr ds:[unk_859018]
fadd dword ptr ds:[unk_8d3828]
fstp dword ptr ds:[unk_c21180]
fild dword ptr [esp + 028h]
jge short loc_6efa5d
fadd dword ptr ds:[unk_858c54]
loc_6efa5d:
fmul dword ptr ds:[unk_872170]
mov eax, dword ptr ds:[unk_8d382c]
mov ecx, dword ptr ds:[unk_8d3928]
mov dword ptr ds:[unk_c2117c], eax
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 024h], ecx
fld dword ptr [esp + 020h]
fcos
fst dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_87216c]
fadd dword ptr ds:[unk_8d3830]
fstp dword ptr ds:[unk_c21178]
call near ptr _rand
mov edx, dword ptr ds:[unk_8d3928]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr [esp + 024h]
mov dword ptr [esp + 024h], edx
fstp dword ptr ds:[unk_c21174]
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 020h]
fsin
fmul dword ptr ds:[unk_8d3834]
fadd dword ptr ds:[unk_c21174]
fstp dword ptr ds:[unk_c21174]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_8d3834]
faddp st(1), st(0)
fstp dword ptr ds:[unk_c21170]
fld dword ptr ds:[unk_b7c508]
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
mov byte ptr ds:[unk_c2116c], al
call near ptr __ftol2
fld dword ptr ds:[unk_b7c510]
mov byte ptr ds:[unk_c2116d], al
call near ptr __ftol2
fld dword ptr ds:[unk_b7c514]
fmul dword ptr ds:[unk_858b8c]
mov byte ptr ds:[unk_c2116e], al
mov eax, dword ptr ds:[unk_c2116c]
mov dword ptr ds:[unk_c21168], eax
call near ptr __ftol2
mov dword ptr ds:[unk_8d380c], eax
mov ecx, 0100h
sub ecx, eax
shl eax, 8
cdq
idiv ecx
mov dword ptr ds:[unk_8d3808], 0FFh
cmp eax, 0FFh
jg short loc_6efb72
mov dword ptr ds:[unk_8d3808], eax
loc_6efb72:
mov edx, dword ptr ds:[unk_c228a8]
mov eax, dword ptr ds:[_RwEngineInstance]
push edx
push 1
mov dword ptr ds:[TempBufferIndicesStored], ebx
mov dword ptr ds:[TempBufferVerticesStored], ebx
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Eh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [eax + 020h]
mov eax, dword ptr ds:[_ZN11CWaterLevel22m_nNumOfWaterTrianglesE]
add esp, 020h
xor esi, esi
cmp eax, ebx
jle near ptr loc_6efcbb
jmp short loc_6efbd0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_6efbd0:
test byte ptr [esi*8 + unk_c2285a], 1
je near ptr loc_6efcad
movsx eax, word ptr [esi*8 + unk_c22858]
movsx ecx, word ptr [esi*8 + unk_c22856]
lea eax, [eax + eax*4]
shl eax, 2
lea edi, [eax + unk_c22914]
mov ebp, dword ptr [edi]
sub esp, 010h
mov ebx, esp
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [edi + 8]
mov edi, dword ptr [edi + 0Ch]
mov dword ptr [ebx + 8], ebp
mov dword ptr [ebx + 0Ch], edi
movsx edi, word ptr [eax + unk_c22912]
movsx eax, word ptr [eax + _ZN11CWaterLevel11m_aVerticesE]
movsx edx, word ptr [esi*8 + _ZN11CWaterLevel12m_aTrianglesE]
push edi
push eax
lea ecx, [ecx + ecx*4]
shl ecx, 2
lea eax, [ecx + unk_c22914]
mov ebx, dword ptr [eax]
sub esp, 010h
mov edi, esp
mov dword ptr [edi], ebx
mov ebx, dword ptr [eax + 4]
mov dword ptr [edi + 4], ebx
mov ebx, dword ptr [eax + 8]
mov eax, dword ptr [eax + 0Ch]
mov dword ptr [edi + 8], ebx
mov dword ptr [edi + 0Ch], eax
movsx eax, word ptr [ecx + unk_c22912]
movsx ecx, word ptr [ecx + _ZN11CWaterLevel11m_aVerticesE]
push eax
push ecx
lea edx, [edx + edx*4]
shl edx, 2
lea eax, [edx + unk_c22914]
mov edi, dword ptr [eax]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edi
mov edi, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edi
mov edi, dword ptr [eax + 8]
mov eax, dword ptr [eax + 0Ch]
mov dword ptr [ecx + 8], edi
mov dword ptr [ecx + 0Ch], eax
movsx ecx, word ptr [edx + unk_c22912]
movsx edx, word ptr [edx + _ZN11CWaterLevel11m_aVerticesE]
push ecx
push edx
call near ptr _ZN11CWaterLevel19RenderWaterTriangleEii7CRenPariiS0_iiS0_
and byte ptr [esi*8 + unk_c2285a], 0FEh
add esp, 048h
xor ebx, ebx
loc_6efcad:
mov eax, dword ptr ds:[_ZN11CWaterLevel22m_nNumOfWaterTrianglesE]
inc esi
cmp esi, eax
jl near ptr loc_6efbd0
loc_6efcbb:
mov eax, dword ptr ds:[_ZN11CWaterLevel18m_nNumOfWaterQuadsE]
xor edi, edi
cmp eax, ebx
mov dword ptr [esp + 020h], edi
jle near ptr loc_6efe73
mov esi, offset unk_c21c94
loc_6efcd3:
test byte ptr [esi + 4], 1
je near ptr loc_6efe5e
cmp byte ptr ds:[unk_c228dc], bl
je near ptr loc_6efd83
mov eax, edi
and eax, 0Fh
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858620]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
mov byte ptr ds:[unk_c2116c], al
mov eax, edi
cdq
and edx, 0Fh
add eax, edx
sar eax, 4
and eax, 0Fh
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858620]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
mov byte ptr ds:[unk_c2116d], al
mov eax, edi
cdq
and edx, 0FFh
add eax, edx
sar eax, 8
and eax, 0Fh
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858620]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
fld dword ptr ds:[unk_b7c514]
mov byte ptr ds:[unk_c2116e], al
call near ptr __ftol2
mov byte ptr ds:[unk_c2116f], al
mov ecx, dword ptr ds:[unk_c2116c]
mov dword ptr ds:[unk_c21168], ecx
loc_6efd83:
movsx edi, word ptr [esi + 2]
movsx ecx, word ptr [esi]
lea edi, [edi + edi*4]
lea edi, [edi*4 + unk_c22914]
mov ebp, dword ptr [edi]
movsx edx, word ptr [esi - 2]
sub esp, 010h
mov ebx, esp
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [edi + 8]
mov edi, dword ptr [edi + 0Ch]
mov dword ptr [ebx + 8], ebp
mov dword ptr [ebx + 0Ch], edi
movsx eax, word ptr [esi - 4]
lea ecx, [ecx + ecx*4]
sub esp, 010h
shl ecx, 2
lea edi, [ecx + unk_c22914]
mov ebp, dword ptr [edi]
movsx ecx, word ptr [ecx + unk_c22912]
mov ebx, esp
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [edi + 8]
mov edi, dword ptr [edi + 0Ch]
mov dword ptr [ebx + 8], ebp
mov dword ptr [ebx + 0Ch], edi
lea edx, [edx + edx*4]
sub esp, 010h
shl edx, 2
lea edi, [edx + unk_c22914]
mov ebp, dword ptr [edi]
movsx edx, word ptr [edx + _ZN11CWaterLevel11m_aVerticesE]
mov ebx, esp
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [edi + 8]
mov edi, dword ptr [edi + 0Ch]
mov dword ptr [ebx + 8], ebp
mov dword ptr [ebx + 0Ch], edi
lea eax, [eax + eax*4]
shl eax, 2
sub esp, 010h
lea edi, [eax + unk_c22914]
mov ebp, dword ptr [edi]
mov ebx, esp
push ecx
movsx ecx, word ptr [eax + unk_c22912]
movsx eax, word ptr [eax + _ZN11CWaterLevel11m_aVerticesE]
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [edi + 8]
mov edi, dword ptr [edi + 0Ch]
push ecx
push edx
mov dword ptr [ebx + 8], ebp
push eax
mov dword ptr [ebx + 0Ch], edi
call near ptr _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_
and byte ptr [esi + 4], 0FEh
mov edi, dword ptr [esp + 070h]
add esp, 050h
xor ebx, ebx
loc_6efe5e:
mov eax, dword ptr ds:[_ZN11CWaterLevel18m_nNumOfWaterQuadsE]
inc edi
add esi, 0Ah
cmp edi, eax
mov dword ptr [esp + 020h], edi
jl near ptr loc_6efcd3
loc_6efe73:
mov eax, dword ptr ds:[_ZN11CWaterLevel35m_NumBlocksOutsideWorldToBeRenderedE]
xor edi, edi
cmp eax, ebx
jle near ptr loc_6f0064
loc_6efe82:
mov cx, word ptr [edi*2 + _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldXE]
cmp cx, bx
jl short loc_6efeac
cmp cx, 0Ch
jge short loc_6efeac
mov ax, word ptr [edi*2 + _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldYE]
cmp ax, bx
jl short loc_6efeac
db 066h,03Dh,0Ch,00h ; cmp ax, 0xc
jl near ptr loc_6f0056
loc_6efeac:
movsx esi, cx
movsx eax, word ptr [edi*2 + _ZN11CWaterLevel33m_BlocksToBeRenderedOutsideWorldYE]
imul esi, esi, 01F4h
sub esp, 010h
imul eax, eax, 01F4h
mov ecx, esp
mov dword ptr [esp + 03Ch], 0
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [ecx], edx
mov dword ptr [esp + 040h], 03F800000h
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + 4], edx
mov dword ptr [esp + 044h], 0
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 8], edx
mov byte ptr [esp + 048h], bl
mov byte ptr [esp + 049h], bl
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 0Ch], edx
sub esp, 010h
mov ecx, esp
mov dword ptr [esp + 05Ch], 0
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx], edx
mov dword ptr [esp + 060h], 03F800000h
mov edx, dword ptr [esp + 060h]
mov dword ptr [ecx + 4], edx
mov dword ptr [esp + 064h], 0
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 8], edx
mov byte ptr [esp + 068h], bl
mov byte ptr [esp + 069h], bl
mov edx, dword ptr [esp + 068h]
mov dword ptr [ecx + 0Ch], edx
sub esp, 010h
mov dword ptr [esp + 07Ch], 0
mov edx, dword ptr [esp + 07Ch]
mov ecx, esp
mov dword ptr [ecx], edx
mov dword ptr [esp + 080h], 03F800000h
mov edx, dword ptr [esp + 080h]
mov dword ptr [ecx + 4], edx
mov dword ptr [esp + 084h], 0
mov edx, dword ptr [esp + 084h]
mov dword ptr [ecx + 8], edx
mov byte ptr [esp + 088h], bl
mov byte ptr [esp + 089h], bl
mov edx, dword ptr [esp + 088h]
mov dword ptr [ecx + 0Ch], edx
mov dword ptr [esp + 054h], eax
sub esp, 010h
mov dword ptr [esp + 09Ch], 0
mov edx, dword ptr [esp + 09Ch]
add eax, 01F4h
mov ecx, esp
mov dword ptr [ecx], edx
mov dword ptr [esp + 068h], eax
mov dword ptr [esp + 0A0h], 03F800000h
mov edx, dword ptr [esp + 0A0h]
fild dword ptr [esp + 068h]
mov dword ptr [ecx + 4], edx
mov dword ptr [esp + 0A4h], 0
mov edx, dword ptr [esp + 0A4h]
fsub dword ptr ds:[unk_859a94]
mov dword ptr [ecx + 8], edx
mov byte ptr [esp + 0A8h], bl
mov byte ptr [esp + 0A9h], bl
mov edx, dword ptr [esp + 0A8h]
mov dword ptr [esp + 060h], esi
mov dword ptr [ecx + 0Ch], edx
call near ptr __ftol2
push eax
fild dword ptr [esp + 068h]
fsub dword ptr ds:[unk_859a94]
call near ptr __ftol2
add esi, 01F4h
mov dword ptr [esp + 06Ch], esi
fild dword ptr [esp + 06Ch]
push eax
fsub dword ptr ds:[unk_859a94]
call near ptr __ftol2
fild dword ptr [esp + 068h]
push eax
fsub dword ptr ds:[unk_859a94]
call near ptr __ftol2
push eax
call near ptr _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_
add esp, 050h
loc_6f0056:
mov eax, dword ptr ds:[_ZN11CWaterLevel35m_NumBlocksOutsideWorldToBeRenderedE]
inc edi
cmp edi, eax
jl near ptr loc_6efe82
loc_6f0064:
cmp dword ptr ds:[TempBufferVerticesStored], ebx
je short loc_6f00a6
call near ptr _Z10LittleTestv
mov eax, dword ptr ds:[TempBufferVerticesStored]
push 1
push ebx
push eax
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_6f00a6
mov ecx, dword ptr ds:[TempBufferIndicesStored]
push ecx
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_6f00a6:
mov dword ptr ds:[TempBufferVerticesStored], ebx
mov dword ptr ds:[TempBufferIndicesStored], ebx
call near ptr _ZN11CWaterLevel15RenderBoatWakesEv
pop edi
pop esi
pop ebp
pop ebx
add esp, 05Ch
jmp near ptr _Z12DefinedStatev
loc_6f00c3:
pop edi
pop esi
pop ebp
pop ebx
add esp, 05Ch
ret
db 090h,090h,090h,090h,090h
.text ends
end
