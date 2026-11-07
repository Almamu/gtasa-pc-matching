.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN10CPlayerPed17ClearWeaponTargetEv:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN4CPed16SetCurrentWeaponEi:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern unk_858b90:byte
extern unk_859c3c:byte
public CPed__RemoveFromTurretMode
public _ZN4CPed20DettachPedFromEntityEv
public loc_5e7f06
public loc_5e7f6a
public loc_5e7f70
public loc_5e8009
public loc_5e801c
.text segment byte public use32 'CODE'
CPed__RemoveFromTurretMode:
_ZN4CPed20DettachPedFromEntityEv:
sub esp, 018h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0530h]
cmp eax, 036h
push edi
mov edi, dword ptr [esi + 0FCh]
mov dword ptr [esi + 0FCh], 0
jne near ptr loc_5e7f70
mov dword ptr [esi + 0128h], edi
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_5e7f06
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5e7f06:
mov eax, dword ptr [edi + 014h]
fld dword ptr [eax + 010h]
add eax, 010h
fmul dword ptr ds:[unk_859c3c]
sub esp, 0Ch
fld dword ptr [eax + 4]
mov ecx, esp
fmul dword ptr ds:[unk_859c3c]
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_859c3c]
fstp dword ptr [esp + 028h]
fxch st(1)
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [ecx], edx
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 018h]
fadd dword ptr ds:[unk_858b90]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
and dword ptr [esi + 046Ch], 0FFFFFFFEh
loc_5e7f6a:
pop edi
pop esi
add esp, 018h
ret
loc_5e7f70:
mov edi, 037h
cmp eax, edi
je short loc_5e7f6a
mov eax, dword ptr [esi + 04D4h]
mov ecx, dword ptr [esi + 018h]
push 0447A0000h
push 3
push eax
push ecx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
mov ecx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 070Ch]
or ecx, 1
add esp, 010h
cmp eax, edi
mov dword ptr [esi + 01Ch], ecx
je short loc_5e8009
movsx edx, byte ptr [esi + 0718h]
imul edx, edx, 01Ch
mov dword ptr [edx + esi*1 + 05A8h], 0
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
mov dword ptr [eax + esi*1 + 05ACh], 0
mov eax, dword ptr [esi + 070Ch]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov eax, dword ptr [eax + 014h]
add esp, 8
push eax
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponEi
movsx ecx, byte ptr [esi + 0718h]
mov edx, dword ptr [esi + 0784h]
imul ecx, ecx, 01Ch
mov dword ptr [ecx + esi*1 + 05ACh], edx
mov dword ptr [esi + 070Ch], edi
loc_5e8009:
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_5e801c
cmp eax, 1
jne near ptr loc_5e7f6a
loc_5e801c:
pop edi
mov ecx, esi
pop esi
add esp, 018h
jmp near ptr _ZN10CPlayerPed17ClearWeaponTargetEv
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
