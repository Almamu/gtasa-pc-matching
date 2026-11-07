.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_4b8cc0:near
public CEventStuckInAir__getPriority
public _ZNK16CEventStuckInAir16GetEventPriorityEv
public loc_4b1631
public loc_4b1636
.text segment byte public use32 'CODE'
CEventStuckInAir__getPriority:
_ZNK16CEventStuckInAir16GetEventPriorityEv:
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
test eax, eax
je short loc_4b1631
mov eax, dword ptr [eax + 047Ch]
lea ecx, [eax + 034h]
call near ptr sub_4b8cc0
cmp eax, 05Dh
je short loc_4b1631
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 047Ch]
cmp dword ptr [ecx + 070h], 1
mov eax, 04Bh
jg short loc_4b1636
loc_4b1631:
mov eax, 03Fh
loc_4b1636:
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
