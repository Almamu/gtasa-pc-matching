.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
extern sub_6d1bd0:near
public CEventVehicleDamage__m14
public _ZNK19CEventVehicleDamage10AffectsPedEv
public loc_4b1a49
public loc_4b1a50
public loc_4b1a69
.text segment byte public use32 'CODE'
CEventVehicleDamage__m14:
_ZNK19CEventVehicleDamage10AffectsPedEv:
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4b1a49
mov eax, dword ptr [edi + 018h]
test eax, eax
je short loc_4b1a49
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_4b1a50
mov ecx, dword ptr [esi + 058Ch]
test ecx, ecx
je short loc_4b1a50
push esi
call near ptr sub_6d1bd0
test al, al
je short loc_4b1a50
mov eax, dword ptr [esi + 058Ch]
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
je short loc_4b1a50
loc_4b1a49:
pop edi
xor al, al
pop esi
ret 4
loc_4b1a50:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4b1a69
cmp dword ptr [esi + 058Ch], eax
jne short loc_4b1a69
pop edi
mov eax, 1
pop esi
ret 4
loc_4b1a69:
pop edi
xor eax, eax
pop esi
ret 4
.text ends
end
