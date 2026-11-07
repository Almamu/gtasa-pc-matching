.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN18CPtrNodeSingleLinknwEj:near
public _ZN18CPtrListSingleLink3AddEPv
public loc_533602
.text segment byte public use32 'CODE'
_ZN18CPtrListSingleLink3AddEPv:
push esi
push 8
mov esi, ecx
call near ptr _ZN18CPtrNodeSingleLinknwEj
add esp, 4
test eax, eax
je short loc_533602
mov ecx, dword ptr [esp + 8]
mov dword ptr [eax], ecx
mov edx, dword ptr [esi]
mov dword ptr [eax + 4], edx
mov dword ptr [esi], eax
pop esi
ret 4
loc_533602:
mov edx, dword ptr [esi]
xor eax, eax
mov dword ptr [eax + 4], edx
mov dword ptr [esi], eax
pop esi
ret 4
db 090h
.text ends
end
