.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
public CEventPotentialGetRunOver__m14
public _ZNK25CEventPotentialGetRunOver10AffectsPedEv
public loc_4ae2e3
public loc_4ae2ea
.text segment byte public use32 'CODE'
CEventPotentialGetRunOver__m14:
_ZNK25CEventPotentialGetRunOver10AffectsPedEv:
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
jne short loc_4ae2ea
loc_4ae2e3:
pop edi
xor al, al
pop esi
ret 4
loc_4ae2ea:
mov eax, dword ptr [esi + 0FCh]
test eax, eax
jne short loc_4ae2e3
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne short loc_4ae2e3
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4ae2e3
cmp dword ptr [eax + 0590h], 5
pop edi
setne al
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
