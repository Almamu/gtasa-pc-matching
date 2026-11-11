.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN17CEntryExitManager17mp_poolEntryExitsE:byte
public _ZN17CEntryExitManager12GetEntryExitEi
public loc_43ef16
.text segment byte public use32 'CODE'
_ZN17CEntryExitManager12GetEntryExitEi:
mov ecx, dword ptr ds:[_ZN17CEntryExitManager17mp_poolEntryExitsE]
mov edx, dword ptr [ecx + 4]
mov eax, dword ptr [esp + 4]
cmp byte ptr [edx + eax*1], 0
jns short loc_43ef16
xor eax, eax
ret
loc_43ef16:
mov edx, dword ptr [ecx]
imul eax, eax, 03Ch
add eax, edx
ret
db 090h,090h
.text ends
end
