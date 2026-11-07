.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
public _CEvent_85B070__m14
public _ZNK17CEventChatPartner10AffectsPedEv
public loc_4aeddd
.text segment byte public use32 'CODE'
_CEvent_85B070__m14:
_ZNK17CEventChatPartner10AffectsPedEv:
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 8]
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4aeddd
mov eax, dword ptr [esi + 010h]
test eax, eax
je short loc_4aeddd
mov al, 1
pop esi
ret 4
loc_4aeddd:
xor al, al
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
