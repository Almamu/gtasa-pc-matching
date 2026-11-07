.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
public CEventPedEnteredMyVehicle__m14
public _ZNK25CEventPedEnteredMyVehicle10AffectsPedEv
public loc_4aec3a
.text segment byte public use32 'CODE'
CEventPedEnteredMyVehicle__m14:
_ZNK25CEventPedEnteredMyVehicle10AffectsPedEv:
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4aec3a
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je short loc_4aec3a
mov ecx, dword ptr [esi + 046Ch]
test ch, 1
je short loc_4aec3a
cmp eax, dword ptr [edi + 018h]
jne short loc_4aec3a
mov eax, dword ptr [edi + 014h]
test eax, eax
pop edi
setne al
pop esi
ret 4
loc_4aec3a:
pop edi
xor al, al
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
