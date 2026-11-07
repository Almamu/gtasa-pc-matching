.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
public CEvent_85B2E0__m14
public _ZNK18CEventKnockOffBike10AffectsPedEv
public loc_4aff05
public loc_4aff1f
public loc_4aff45
public loc_4aff53
public loc_4aff55
.text segment byte public use32 'CODE'
CEvent_85B2E0__m14:
_ZNK18CEventKnockOffBike10AffectsPedEv:
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4aff53
mov eax, dword ptr [edi + 038h]
test eax, eax
je short loc_4aff05
mov cl, byte ptr [eax + 036h]
and cl, 0F8h
cmp cl, 060h
je short loc_4aff53
loc_4aff05:
mov edx, dword ptr [esi + 0474h]
and edx, 018000000h
cmp edx, 08000000h
jne short loc_4aff1f
test byte ptr [edi + 035h], 2
je short loc_4aff53
loc_4aff1f:
test eax, eax
je short loc_4aff53
mov ecx, dword ptr [eax + 0460h]
cmp ecx, esi
je short loc_4aff45
cmp dword ptr [eax + 0464h], esi
je short loc_4aff45
cmp dword ptr [eax + 0468h], esi
je short loc_4aff45
cmp dword ptr [eax + 046Ch], esi
jne short loc_4aff53
loc_4aff45:
cmp ecx, esi
mov al, 1
jne short loc_4aff55
or byte ptr [edi + 035h], al
pop edi
pop esi
ret 4
loc_4aff53:
xor al, al
loc_4aff55:
pop edi
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
