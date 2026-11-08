.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN33CTaskSimpleTogglePedThreatScanner10ProcessPedEP4CPed
.text segment byte public use32 'CODE'
_ZN33CTaskSimpleTogglePedThreatScanner10ProcessPedEP4CPed:
mov dl, byte ptr [ecx + 0Ah]
mov eax, dword ptr [esp + 4]
mov eax, dword ptr [eax + 047Ch]
push ebx
mov bl, byte ptr [ecx + 9]
mov cl, byte ptr [ecx + 8]
add eax, 0238h
mov byte ptr [eax + 0Dh], bl
mov byte ptr [eax + 0Ch], cl
mov byte ptr [eax + 0Eh], dl
mov al, 1
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
