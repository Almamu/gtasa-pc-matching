.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public CEventStuckInAir__m14
public _ZNK16CEventStuckInAir10AffectsPedEv
public loc_4b1592
.text segment byte public use32 'CODE'
CEventStuckInAir__m14:
_ZNK16CEventStuckInAir10AffectsPedEv:
mov eax, dword ptr [esp + 4]
test byte ptr [eax + 046Ch], 1
je short loc_4b1592
xor al, al
ret 4
loc_4b1592:
mov eax, dword ptr [eax + 047Ch]
cmp word ptr [eax + 0272h], 0
setne al
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
