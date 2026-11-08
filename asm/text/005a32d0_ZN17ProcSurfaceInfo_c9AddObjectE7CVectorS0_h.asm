.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN7CEntity11GetRwMatrixEv:near
extern _ZN9CPhysical12SetMoveSpeedEfff:near
extern CPlaceable__SetPositionVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable20AllocateStaticMatrixEv:near
extern _ZN10CPlaceable9SetMatrixERK7CMatrix:near
extern _ZN14SurfaceInfos_c7IsWaterEj:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools16ms_pBuildingPoolE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN6List_c10RemoveHeadEv:near
extern _ZN6List_c7AddItemEP10ListItem_c:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CMatrixC2EP11RwMatrixTagb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CObject14nNoTempObjectsE:byte
extern _ZN7CObjectC2Eib:near
extern _ZN7CObjectnwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CBuildingC2Ev:near
extern _ZN9CBuildingnwEj:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix8UpdateRWEv:near
extern _eh_handler_5a32d0:near
extern _rand:near
extern fOne:byte
extern g_procObjMan:byte
extern g_surfaceInfos:byte
extern sub_5a2e60:near
extern unk_858c7c:byte
extern unk_858ef0:byte
extern unk_bbc8b8:byte
public _ZN17ProcSurfaceInfo_c9AddObjectE7CVectorS0_h
public loc_5a332c
public loc_5a338b
public loc_5a338d
public loc_5a33a0
public loc_5a33a3
public loc_5a33a5
public loc_5a33c0
public loc_5a33e4
public loc_5a3414
public loc_5a3416
public loc_5a342e
public loc_5a3442
public loc_5a345e
public loc_5a36ea
public loc_5a3722
public loc_5a3761
public loc_5a3769
public loc_5a37b6
public loc_5a3848
.text segment byte public use32 'CODE'
_ZN17ProcSurfaceInfo_c9AddObjectE7CVectorS0_h:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_5a32d0
push eax
mov dword ptr fs:[0], esp
sub esp, 0E8h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov ecx, offset unk_bbc8b8
call near ptr _ZN6List_c10RemoveHeadEv
mov esi, eax
xor ebx, ebx
cmp esi, ebx
je near ptr loc_5a33a3
cmp byte ptr [edi + 034h], bl
je short loc_5a332c
fld dword ptr [esp + 011Ch]
fcomp dword ptr ds:[unk_858ef0]
fnstsw ax
test ah, 5
jp short loc_5a332c
cmp dword ptr ds:[g_procObjMan], 0C8h
jge short loc_5a33a3
loc_5a332c:
mov eax, dword ptr [edi + 4]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
or ebp, 0FFFFFFFFh
cmp word ptr [eax + 010h], bp
setne al
db 03Ah,0C3h ; cmp al, bl
mov byte ptr [esp + 01Fh], al
je near ptr loc_5a33e4
cmp word ptr ds:[_ZN7CObject14nNoTempObjectsE], 096h
jae short loc_5a33a3
mov ecx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
push 017Ch
mov byte ptr [ecx + 011h], 1
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 020h], eax
cmp eax, ebx
mov dword ptr [esp + 0100h], ebx
je short loc_5a338b
mov edx, dword ptr [edi + 4]
push ebx
push edx
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
jmp short loc_5a338d
loc_5a338b:
xor eax, eax
loc_5a338d:
cmp eax, ebx
mov dword ptr [esp + 0100h], ebp
mov dword ptr [esi + 8], eax
jne short loc_5a33c0
mov eax, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
loc_5a33a0:
mov byte ptr [eax + 011h], bl
loc_5a33a3:
xor eax, eax
loc_5a33a5:
mov ecx, dword ptr [esp + 0F8h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0F4h
ret 01Ch
loc_5a33c0:
push ebx
push ebx
mov byte ptr [eax + 013Ch], 5
mov ecx, dword ptr [esi + 8]
push ebx
call near ptr _ZN9CPhysical12SetMoveSpeedEfff
mov ecx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov byte ptr [ecx + 011h], bl
inc word ptr ds:[_ZN7CObject14nNoTempObjectsE]
jmp short loc_5a3442
loc_5a33e4:
mov edx, dword ptr ds:[_ZN6CPools16ms_pBuildingPoolE]
push 038h
mov byte ptr [edx + 011h], 1
call near ptr _ZN9CBuildingnwEj
add esp, 4
mov dword ptr [esp + 020h], eax
cmp eax, ebx
mov dword ptr [esp + 0100h], 1
je short loc_5a3414
mov ecx, eax
call near ptr _ZN9CBuildingC2Ev
jmp short loc_5a3416
loc_5a3414:
xor eax, eax
loc_5a3416:
cmp eax, ebx
mov dword ptr [esp + 0100h], ebp
mov dword ptr [esi + 8], eax
jne short loc_5a342e
mov eax, dword ptr ds:[_ZN6CPools16ms_pBuildingPoolE]
jmp near ptr loc_5a33a0
loc_5a342e:
mov ecx, dword ptr [edi + 4]
mov edx, dword ptr [eax]
push ecx
mov ecx, eax
call dword ptr [edx + 018h]
mov edx, dword ptr ds:[_ZN6CPools16ms_pBuildingPoolE]
mov byte ptr [edx + 011h], bl
loc_5a3442:
movzx eax, byte ptr [edi]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c7IsWaterEj
test al, al
je short loc_5a345e
mov eax, dword ptr [esi + 8]
or dword ptr [eax + 01Ch], 0100000h
loc_5a345e:
mov eax, dword ptr [esi + 8]
or dword ptr [eax + 01Ch], 04000000h
mov ecx, dword ptr [edi + 020h]
mov edx, dword ptr [edi + 01Ch]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 014h], edx
call near ptr _rand
mov ecx, dword ptr [edi + 024h]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
mov eax, dword ptr [edi + 028h]
mov dword ptr [esp + 018h], eax
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 014h]
fmul st(0), st(1)
fadd dword ptr [esp + 014h]
mov dword ptr [esp + 014h], ecx
fstp dword ptr [esp + 028h]
fstp st(0)
call near ptr _rand
mov edx, dword ptr [edi + 018h]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
mov eax, dword ptr [edi + 014h]
mov dword ptr [esp + 024h], edx
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 018h], eax
fsub dword ptr [esp + 014h]
fmul st(0), st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fstp st(0)
call near ptr _rand
mov ecx, dword ptr [edi + 030h]
mov edx, dword ptr [edi + 02Ch]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 010h], edx
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 018h]
fmul st(0), st(1)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
mov eax, dword ptr [edi + 4]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
fmul dword ptr ds:[unk_858c7c]
mov ecx, dword ptr [eax]
fld dword ptr [esp + 020h]
mov edx, dword ptr [eax + 4]
fsub dword ptr [esp + 010h]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
cmp byte ptr [edi + 034h], bl
fmul st(0), st(1)
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fstp st(0)
je near ptr loc_5a36ea
fld dword ptr [esp + 011Ch]
fcomp dword ptr ds:[unk_858ef0]
fnstsw ax
test ah, 5
jp near ptr loc_5a36ea
mov dword ptr [esp + 09Ch], ebx
mov dword ptr [esp + 0A0h], ebx
fld dword ptr [esp + 018h]
fcos
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 0118h]
push edx
lea eax, [esp + 040h]
push eax
mov dword ptr [esp + 010Ch], 2
mov dword ptr [esp + 064h], 0
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 024h]
fsin
fstp dword ptr [esp + 060h]
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 038h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 0114h]
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 04Ch]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 044h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 044h]
fld dword ptr [esp + 011Ch]
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
fmul st(0), st(1)
mov dword ptr [esp + 05Ch], ecx
mov ecx, dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 060h], edx
fld dword ptr [esp + 0118h]
mov edx, dword ptr [esp + 03Ch]
fmul st(0), st(1)
mov dword ptr [esp + 064h], eax
mov eax, dword ptr [esp + 040h]
mov dword ptr [esp + 06Ch], ecx
mov ecx, dword ptr [esp + 0114h]
fstp dword ptr [esp + 024h]
mov dword ptr [esp + 070h], edx
fmul dword ptr [esp + 0114h]
mov edx, dword ptr [esp + 0118h]
mov dword ptr [esp + 074h], eax
mov eax, dword ptr [esp + 011Ch]
fstp dword ptr [esp + 0A4h]
mov dword ptr [esp + 07Ch], ecx
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esi + 8]
fadd dword ptr [esp + 0110h]
mov dword ptr [esp + 080h], edx
fld dword ptr [esp + 024h]
mov dword ptr [esp + 084h], eax
fadd dword ptr [esp + 010Ch]
fld dword ptr [esp + 0A4h]
fadd dword ptr [esp + 0108h]
fstp dword ptr [esp + 08Ch]
fstp dword ptr [esp + 090h]
fstp dword ptr [esp + 094h]
call near ptr _ZN10CPlaceable20AllocateStaticMatrixEv
lea ecx, [esp + 05Ch]
push ecx
mov ecx, dword ptr [esi + 8]
call near ptr _ZN10CPlaceable9SetMatrixERK7CMatrix
mov byte ptr [esi + 010h], 1
inc dword ptr ds:[g_procObjMan]
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 0100h], ebp
call near ptr _ZN7CMatrixD2Ev
jmp short loc_5a3722
loc_5a36ea:
fld dword ptr [esp + 0110h]
mov ecx, dword ptr [esi + 8]
fsub dword ptr [esp + 034h]
lea edx, [esp + 0108h]
push edx
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 0114h]
call near ptr CPlaceable__SetPositionVector
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esi + 8]
push eax
push ebx
push ebx
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov byte ptr [esi + 010h], bl
loc_5a3722:
mov cl, byte ptr ds:[_ZN5CGame8currAreaE]
mov eax, dword ptr [esi + 8]
mov byte ptr [eax + 02Fh], cl
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 1
call dword ptr [edx + 010h]
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 01Ch]
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [eax + 018h]
cmp ecx, ebx
je short loc_5a3769
mov ecx, dword ptr [ecx + 4]
mov edx, dword ptr [eax + 014h]
add ecx, 010h
cmp edx, ebx
push ecx
je short loc_5a3761
mov ecx, edx
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_5a3769
loc_5a3761:
lea ecx, [eax + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_5a3769:
mov ecx, dword ptr [esi + 8]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, dword ptr [esi + 8]
push ecx
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
push esi
lea ecx, [edi + 03Ch]
call near ptr _ZN6List_c7AddItemEP10ListItem_c
cmp byte ptr [esp + 01Fh], bl
jne near ptr loc_5a3848
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 044h
jp short loc_5a37b6
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 044h
jnp near ptr loc_5a3848
loc_5a37b6:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx + 018h]
cmp eax, ebx
je near ptr loc_5a3848
mov eax, dword ptr [eax + 4]
add eax, 010h
cmp eax, ebx
je short loc_5a3848
push ebx
call near ptr _ZN7CEntity11GetRwMatrixEv
push eax
lea ecx, [esp + 0B8h]
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 028h]
push edx
push eax
push eax
lea ecx, [esp + 0BCh]
mov dword ptr [esp + 010Ch], 3
call near ptr sub_5a2e60
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 014h]
lea ecx, [esp + 0B0h]
fsub dword ptr [esp + 034h]
fld dword ptr [esp + 0E8h]
fsub st(0), st(1)
fstp dword ptr [esp + 0E8h]
fstp st(0)
call near ptr _ZNK7CMatrix8UpdateRWEv
mov ecx, dword ptr [esi + 8]
call near ptr _ZN7CEntity13UpdateRwFrameEv
lea ecx, [esp + 0B0h]
mov dword ptr [esp + 0100h], ebp
call near ptr _ZN7CMatrixD2Ev
loc_5a3848:
mov eax, esi
jmp near ptr loc_5a33a5
db 090h
.text ends
end
