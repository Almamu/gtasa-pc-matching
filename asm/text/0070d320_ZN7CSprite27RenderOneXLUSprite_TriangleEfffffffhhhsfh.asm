.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _ZN5CDraw12ms_fFarClipZE:byte
extern __ftol2:near
extern _ZN5CDraw13ms_fNearClipZE:byte
extern _im2DRenderPrimitive:near
extern sniperZoomValue:byte
extern unk_858f54:byte
extern unk_859918:byte
extern unk_c4b8e4:byte
extern unk_c4b8e8:byte
extern unk_c4b8ec:byte
extern unk_c4b8f0:byte
extern unk_c4b8fc:byte
extern unk_c4b900:byte
extern unk_c4b904:byte
extern unk_c4b908:byte
extern unk_c4b90c:byte
extern unk_c4b918:byte
extern unk_c4b91c:byte
extern unk_c4b920:byte
extern unk_c4b924:byte
extern unk_c4b928:byte
extern vertices:byte
public _ZN7CSprite27RenderOneXLUSprite_TriangleEfffffffhhhsfh
public loc_70d38b
public loc_70d39b
public loc_70d480
.text segment byte public use32 'CODE'
_ZN7CSprite27RenderOneXLUSprite_TriangleEfffffffhhhsfh:
fld dword ptr [esp + 01Ch]
push ebx
fcomp dword ptr ds:[unk_858f54]
push esi
fnstsw ax
test ah, 5
jp short loc_70d38b
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[unk_859918]
fnstsw ax
test ah, 5
jnp near ptr loc_70d480
fld dword ptr [esp + 024h]
fsub dword ptr ds:[unk_859918]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
movzx ebx, byte ptr [esp + 028h]
movzx ecx, byte ptr [esp + 02Ch]
imul ebx, eax
movzx edx, byte ptr [esp + 030h]
imul ecx, eax
movsx esi, word ptr [esp + 034h]
imul edx, eax
imul esi, eax
sar ebx, 8
sar ecx, 8
sar edx, 8
sar esi, 8
jmp short loc_70d39b
loc_70d38b:
mov dl, byte ptr [esp + 030h]
mov cl, byte ptr [esp + 02Ch]
mov bl, byte ptr [esp + 028h]
mov esi, dword ptr [esp + 034h]
loc_70d39b:
mov eax, dword ptr [esp + 0Ch]
mov dword ptr ds:[vertices], eax
mov eax, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c4b8fc], eax
mov eax, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c4b918], eax
mov eax, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c4b8e4], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c4b900], eax
mov eax, dword ptr [esp + 020h]
mov dword ptr ds:[unk_c4b91c], eax
mov eax, dword ptr ds:[_RwEngineInstance]
fld dword ptr [eax + 01Ch]
movsx esi, si
movzx ecx, cl
fsub dword ptr [eax + 018h]
fld dword ptr [esp + 024h]
imul ecx, esi
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
movzx edx, dl
fmulp st(1), st(0)
imul edx, esi
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
sar ecx, 8
fmul dword ptr [esp + 024h]
movzx ecx, cl
sar edx, 8
fdivp st(1), st(0)
movzx edx, dl
push 3
push offset vertices
push 3
fadd dword ptr [eax + 018h]
mov eax, dword ptr [esp + 044h]
mov dword ptr ds:[unk_c4b8ec], eax
mov dword ptr ds:[unk_c4b908], eax
mov dword ptr ds:[unk_c4b924], eax
fst dword ptr ds:[unk_c4b8e8]
movzx eax, bl
fst dword ptr ds:[unk_c4b904]
imul eax, esi
fstp dword ptr ds:[unk_c4b920]
xor ebx, ebx
mov bh, byte ptr [esp + 048h]
sar eax, 8
mov bl, al
shl ebx, 8
or ebx, ecx
shl ebx, 8
mov eax, ebx
or eax, edx
mov dword ptr ds:[unk_c4b8f0], eax
mov dword ptr ds:[unk_c4b90c], eax
mov dword ptr ds:[unk_c4b928], eax
call near ptr _im2DRenderPrimitive
add esp, 0Ch
loc_70d480:
pop esi
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
