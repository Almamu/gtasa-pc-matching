.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13RpClumpRenderP7RpClump:near
extern _Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType:near
extern _Z18RwFrameSetIdentityP7RwFrame:near
extern _Z20RpClumpForAllAtomicsP7RpClumpPFP8RpAtomicS2_PvES3_:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _ZN7CMatrix6AttachEP11RwMatrixTagb:near
extern _ZN7CMatrix8SetUnityEv:near
extern _ZN7CMatrixC2EP11RwMatrixTagb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK7CMatrix8UpdateRWEv:near
extern _ZmlRK7CMatrixS1_:near
extern _eh_handler_7211f0:near
extern callback:near
extern fOne:byte
extern fZero:byte
extern unk_858c98:byte
extern unk_c4028c:byte
extern unk_c40290:byte
extern unk_c40294:byte
extern unk_c4029c:byte
extern unk_c7c620:byte
extern unk_c7c621:byte
extern unk_c7c622:byte
extern unk_c7c623:byte
extern unk_c7c6f0:byte
extern unk_c802fc:byte
extern unk_c803ec:byte
public sub_7211f0
public loc_721220
public loc_7212a4
public loc_721392
public loc_72147b
public loc_7214c3
public loc_721530
public loc_7215eb
public loc_72164a
.text segment byte public use32 'CODE'
sub_7211f0:
push -1
push offset _eh_handler_7211f0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0178h
push ebx
push ebp
push esi
xor ebx, ebx
xor al, al
push edi
mov byte ptr [esp + 013h], al
mov esi, offset unk_c802fc
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_721220:
cmp byte ptr [esi - 014h], bl
je near ptr loc_7215eb
db 03Ah,0C3h ; cmp al, bl
jne short loc_7212a4
mov eax, dword ptr ds:[_RwEngineInstance]
push offset unk_c4028c
push 014h
call dword ptr [eax + 024h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push offset unk_c40290
push 6
call dword ptr [ecx + 024h]
mov edx, dword ptr ds:[_RwEngineInstance]
push offset unk_c40294
push 8
call dword ptr [edx + 024h]
mov eax, dword ptr ds:[_RwEngineInstance]
push offset unk_c4029c
push 0Ch
call dword ptr [eax + 024h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 014h
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push ebx
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push ebx
push 0Ch
call dword ptr [ecx + 020h]
add esp, 040h
mov byte ptr [esp + 013h], 1
loc_7212a4:
mov edi, dword ptr ds:[unk_c7c6f0]
lea edx, [esi - 010h]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 04Ch], edx
mov ebp, dword ptr [edi + 4]
push ebp
call near ptr _Z18RwFrameSetIdentityP7RwFrame
push ebx
lea eax, [esp + 04Ch]
push eax
push ebp
call near ptr _Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType
mov ecx, dword ptr [esi]
mov edx, dword ptr [esi + 4]
mov eax, dword ptr [esi + 8]
add esp, 010h
mov dword ptr [esp + 014h], ecx
push ebx
lea ecx, [ebp + 010h]
push ecx
lea ecx, [esp + 0100h]
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
lea ecx, [esp + 0F8h]
mov dword ptr [esp + 0190h], ebx
call near ptr _ZNK7CMatrix8UpdateRWEv
mov dword ptr [esp + 090h], ebx
mov dword ptr [esp + 094h], ebx
mov edx, dword ptr [esp + 0138h]
push ebx
push edx
lea ecx, [esp + 058h]
mov byte ptr [esp + 0198h], 1
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov dword ptr [esp + 0D8h], ebx
mov dword ptr [esp + 0DCh], ebx
lea ecx, [esp + 098h]
mov byte ptr [esp + 0190h], 2
call near ptr _ZN7CMatrix8SetUnityEv
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_721392
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_721392
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 044h
jnp near ptr loc_72147b
loc_721392:
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 0F4h]
push edx
mov dword ptr [esp + 044h], 0
mov dword ptr [esp + 048h], 0
mov dword ptr [esp + 04Ch], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 018h]
push edx
lea eax, [esp + 0E8h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 03Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 098h], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 0A8h], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 0B8h], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 09Ch], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 0ACh], edx
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 0BCh], eax
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 0A0h], ecx
mov dword ptr [esp + 0B0h], edx
mov dword ptr [esp + 0C0h], eax
loc_72147b:
lea ecx, [esp + 098h]
push ecx
lea edx, [esp + 054h]
push edx
lea eax, [esp + 0148h]
push eax
call near ptr _ZmlRK7CMatrixS1_
add esp, 0Ch
push eax
lea ecx, [esp + 054h]
mov byte ptr [esp + 0194h], 3
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 0140h]
mov byte ptr [esp + 0190h], 2
call near ptr _ZN7CMatrixD2Ev
fld dword ptr [esi - 4]
xor eax, eax
loc_7214c3:
fld st(0)
add eax, 4
cmp eax, 0Ch
fmul dword ptr [esp + eax*4 + 040h]
fstp dword ptr [esp + eax*4 + 040h]
fld st(0)
fmul dword ptr [esp + eax*4 + 044h]
fstp dword ptr [esp + eax*4 + 044h]
fld st(0)
fmul dword ptr [esp + eax*4 + 048h]
fstp dword ptr [esp + eax*4 + 048h]
jl short loc_7214c3
lea ecx, [esp + 050h]
fstp st(0)
call near ptr _ZNK7CMatrix8UpdateRWEv
push ebp
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
push ebx
push offset callback
push edi
mov byte ptr ds:[unk_c7c620], bl
mov byte ptr ds:[unk_c7c621], bl
mov byte ptr ds:[unk_c7c622], bl
mov byte ptr ds:[unk_c7c623], 0FFh
call near ptr _Z20RpClumpForAllAtomicsP7RpClumpPFP8RpAtomicS2_PvES3_
push edi
call near ptr _Z13RpClumpRenderP7RpClump
add esp, 014h
xor eax, eax
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_721530:
fld dword ptr [esp + eax*4 + 050h]
add eax, 4
cmp eax, 0Ch
fmul dword ptr ds:[unk_858c98]
fstp dword ptr [esp + eax*4 + 040h]
fld dword ptr [esp + eax*4 + 044h]
fmul dword ptr ds:[unk_858c98]
fstp dword ptr [esp + eax*4 + 044h]
fld dword ptr [esp + eax*4 + 048h]
fmul dword ptr ds:[unk_858c98]
fstp dword ptr [esp + eax*4 + 048h]
jl short loc_721530
lea ecx, [esp + 050h]
call near ptr _ZNK7CMatrix8UpdateRWEv
push ebp
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
mov cl, byte ptr [esi + 0Ch]
mov dl, byte ptr [esi + 010h]
mov al, byte ptr [esi + 014h]
push ebx
mov byte ptr ds:[unk_c7c620], cl
mov cl, byte ptr [esi + 018h]
push offset callback
push edi
mov byte ptr ds:[unk_c7c621], dl
mov byte ptr ds:[unk_c7c622], al
mov byte ptr ds:[unk_c7c623], cl
call near ptr _Z20RpClumpForAllAtomicsP7RpClumpPFP8RpAtomicS2_PvES3_
push edi
call near ptr _Z13RpClumpRenderP7RpClump
add esp, 014h
lea ecx, [esp + 098h]
mov byte ptr [esi - 014h], bl
mov byte ptr [esp + 0190h], 1
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 050h]
mov byte ptr [esp + 0190h], bl
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 0F8h]
mov dword ptr [esp + 0190h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov al, byte ptr [esp + 013h]
loc_7215eb:
add esi, 030h
cmp esi, offset unk_c803ec
jl near ptr loc_721220
pop edi
pop esi
pop ebp
db 03Ah,0C3h ; cmp al, bl
pop ebx
je short loc_72164a
mov edx, dword ptr ds:[unk_c4028c]
mov eax, dword ptr ds:[_RwEngineInstance]
push edx
push 014h
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[unk_c40290]
mov edx, dword ptr ds:[_RwEngineInstance]
push ecx
push 6
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[unk_c40294]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 8
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[unk_c4029c]
mov eax, dword ptr ds:[_RwEngineInstance]
push edx
push 0Ch
call dword ptr [eax + 020h]
add esp, 020h
loc_72164a:
mov ecx, dword ptr [esp + 0178h]
mov dword ptr fs:[0], ecx
add esp, 0184h
ret
db 090h
.text ends
end
