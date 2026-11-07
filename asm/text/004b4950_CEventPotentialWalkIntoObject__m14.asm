.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern unk_858c58:byte
public CEventPotentialWalkIntoObject__m14
public _ZNK29CEventPotentialWalkIntoObject10AffectsPedEv
public loc_4b4a1f
public loc_4b4a35
public loc_4b4a3c
.text segment byte public use32 'CODE'
CEventPotentialWalkIntoObject__m14:
_ZNK29CEventPotentialWalkIntoObject10AffectsPedEv:
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_4b4a3c
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4b4a3c
mov eax, dword ptr [edi + 014h]
test eax, eax
je near ptr loc_4b4a3c
cmp dword ptr [edi + 018h], 1
je near ptr loc_4b4a3c
mov ecx, dword ptr [esi + 0FCh]
test ecx, ecx
jne near ptr loc_4b4a3c
cmp dword ptr [eax + 0FCh], esi
je near ptr loc_4b4a3c
test byte ptr [eax + 040h], 020h
jne near ptr loc_4b4a3c
movsx eax, word ptr [eax + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
fld dword ptr [ecx + 0Ch]
fsub dword ptr [ecx]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jnp short loc_4b4a3c
fld dword ptr [ecx + 010h]
fsub dword ptr [ecx + 4]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jnp short loc_4b4a3c
fld dword ptr [ecx + 014h]
fsub dword ptr [ecx + 8]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jnp short loc_4b4a3c
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov esi, eax
test esi, esi
je short loc_4b4a35
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010h]
cmp eax, 03ABh
jne short loc_4b4a1f
mov eax, dword ptr [esi + 0Ch]
cmp eax, dword ptr [edi + 014h]
je short loc_4b4a3c
loc_4b4a1f:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010h]
cmp eax, 01FEh
jne short loc_4b4a35
mov eax, dword ptr [esi + 01Ch]
cmp eax, dword ptr [edi + 014h]
je short loc_4b4a3c
loc_4b4a35:
pop edi
mov al, 1
pop esi
ret 4
loc_4b4a3c:
pop edi
xor al, al
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
