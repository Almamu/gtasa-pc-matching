.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CPickup__GetPickupCoords:near
extern MI_OYSTER:byte
extern MI_PICKUP_BONUS:byte
extern MI_PICKUP_CLOTHES:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CCutsceneMgr21ms_cutsceneLoadStatusE:byte
extern _ZN6CPools31MakeSureSlotInObjectPoolIsEmptyEi:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CObject6CreateEib:near
extern _ZN7CObjectC2Eib:near
extern _ZN7CObjectnwEji:near
extern _ZN7CPickup23PickUpShouldBeInvisibleEv:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
public _ZN7CPickup19GiveUsAPickUpObjectEPP7CObjecti
public loc_45682b
public loc_456868
public loc_45686c
public loc_45687b
public loc_456885
public loc_4568ba
public loc_4568c3
public loc_4568db
public loc_456909
public loc_456911
public loc_4569b1
public loc_4569c7
public loc_4569d0
public loc_456a09
public loc_456a1b
public loc_456a1c
.text segment byte public use32 'CODE'
_ZN7CPickup19GiveUsAPickUpObjectEPP7CObjecti:
sub esp, 0Ch
push esi
mov esi, dword ptr [esp + 014h]
mov dword ptr [esi], 0
cmp dword ptr ds:[_ZN12CCutsceneMgr21ms_cutsceneLoadStatusE], 2
push edi
mov edi, ecx
je near ptr loc_456a1c
movzx eax, word ptr [edi + 018h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp al, 4
jne short loc_45682b
movzx eax, word ptr [edi + 018h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 024h]
push 1
push edx
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
add esp, 8
loc_45682b:
push ebx
mov ebx, dword ptr [esp + 020h]
test ebx, ebx
jl short loc_45686c
push ebx
call near ptr _ZN6CPools31MakeSureSlotInObjectPoolIsEmptyEi
mov eax, dword ptr [esi]
add esp, 4
test eax, eax
jne short loc_456885
shl ebx, 8
push ebx
push 017Ch
call near ptr _ZN7CObjectnwEji
add esp, 8
test eax, eax
je short loc_456868
movzx ecx, word ptr [edi + 018h]
push 0
push ecx
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
jmp short loc_45687b
loc_456868:
xor eax, eax
jmp short loc_45687b
loc_45686c:
movzx edx, word ptr [edi + 018h]
push 0
push edx
call near ptr _ZN7CObject6CreateEib
add esp, 8
loc_45687b:
test eax, eax
mov dword ptr [esi], eax
je near ptr loc_456a1b
loc_456885:
mov byte ptr [eax + 013Ch], 5
lea eax, [esp + 0Ch]
push eax
mov ecx, edi
call near ptr CPickup__GetPickupCoords
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
mov ecx, dword ptr [esi]
fld dword ptr [eax]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_4568ba
fstp dword ptr [eax + 030h]
mov edx, dword ptr [ecx + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [ecx + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_4568c3
loc_4568ba:
fstp dword ptr [ecx + 4]
fstp dword ptr [ecx + 8]
fstp dword ptr [ecx + 0Ch]
loc_4568c3:
mov eax, dword ptr [esi]
movsx ecx, word ptr [eax + 022h]
movzx edx, word ptr ds:[MI_OYSTER]
cmp ecx, edx
jne short loc_4568db
or dword ptr [eax + 01Ch], 0100000h
loc_4568db:
mov ecx, dword ptr [esi]
push 0BFC90FDBh
push 0
push 0
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov edx, dword ptr [esi]
mov eax, dword ptr [edx + 018h]
test eax, eax
je short loc_456911
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [edx + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_456909
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_456911
loc_456909:
lea ecx, [edx + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_456911:
mov ecx, dword ptr [esi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov eax, dword ptr [esi]
and dword ptr [eax + 040h], 0FFFFFFFDh
mov eax, dword ptr [esi]
or dword ptr [eax + 040h], 0800000h
mov eax, dword ptr [esi]
and dword ptr [eax + 01Ch], 0FFFFFFFEh
mov eax, dword ptr [esi]
mov ebx, dword ptr [eax + 0140h]
xor ecx, ecx
or ebx, 1
mov dword ptr [eax + 0140h], ebx
mov cl, byte ptr [edi + 01Dh]
mov eax, dword ptr [esi]
mov edx, dword ptr [eax + 0140h]
xor ecx, edx
and ecx, 2
xor edx, ecx
mov dword ptr [eax + 0140h], edx
mov eax, dword ptr [esi]
or dword ptr [eax + 01Ch], 0200000h
mov ecx, edi
call near ptr _ZN7CPickup23PickUpShouldBeInvisibleEv
mov ecx, dword ptr [esi]
movzx edx, al
mov eax, dword ptr [ecx + 0140h]
shl edx, 019h
xor edx, eax
and edx, 02000000h
xor eax, edx
mov dword ptr [ecx + 0140h], eax
mov eax, dword ptr [esi]
or dword ptr [eax + 01Ch], 080000000h
mov ecx, dword ptr [esi]
push esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov ax, word ptr [edi + 018h]
cmp ax, word ptr ds:[MI_PICKUP_BONUS]
jne short loc_4569b1
mov eax, dword ptr [esi]
mov cl, byte ptr [edi + 8]
mov byte ptr [eax + 013Dh], cl
jmp short loc_4569d0
loc_4569b1:
cmp ax, word ptr ds:[MI_PICKUP_CLOTHES]
jne short loc_4569c7
mov edx, dword ptr [esi]
mov al, byte ptr [edi + 8]
mov byte ptr [edx + 013Dh], al
jmp short loc_4569d0
loc_4569c7:
mov ecx, dword ptr [esi]
mov byte ptr [ecx + 013Dh], 0
loc_4569d0:
mov al, byte ptr [edi + 01Ch]
cmp al, 7
je short loc_456a09
cmp al, 012h
jne short loc_456a1b
mov eax, dword ptr [esi]
or dword ptr [eax + 0140h], 4
mov edi, dword ptr [edi + 8]
mov ecx, dword ptr [esi]
mov eax, 066666667h
imul edi
sar edx, 1
mov eax, edx
pop ebx
shr eax, 01Fh
add edx, eax
pop edi
mov word ptr [ecx + 013Eh], dx
pop esi
add esp, 0Ch
ret 8
loc_456a09:
mov eax, dword ptr [esi]
or dword ptr [eax + 0140h], 8
mov esi, dword ptr [esi]
or dword ptr [esi + 040h], 020000000h
loc_456a1b:
pop ebx
loc_456a1c:
pop edi
pop esi
add esp, 0Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
