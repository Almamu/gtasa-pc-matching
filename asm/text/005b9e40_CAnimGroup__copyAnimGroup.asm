.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN17CVehicleAnimGroup4FromERKS_
.text segment byte public use32 'CODE'
_ZN17CVehicleAnimGroup4FromERKS_:
mov eax, dword ptr [esp + 4]
mov dl, byte ptr [eax]
mov byte ptr [ecx], dl
mov dl, byte ptr [eax + 1]
mov byte ptr [ecx + 1], dl
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax + 0Ch]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr [eax + 010h]
mov dword ptr [ecx + 010h], edx
mov edx, dword ptr [eax + 014h]
mov dword ptr [ecx + 014h], edx
mov edx, dword ptr [eax + 018h]
mov dword ptr [ecx + 018h], edx
mov edx, dword ptr [eax + 01Ch]
mov dword ptr [ecx + 01Ch], edx
mov edx, dword ptr [eax + 020h]
mov dword ptr [ecx + 020h], edx
mov edx, dword ptr [eax + 030h]
mov dword ptr [ecx + 030h], edx
mov edx, dword ptr [eax + 024h]
mov dword ptr [ecx + 024h], edx
mov edx, dword ptr [eax + 034h]
mov dword ptr [ecx + 034h], edx
mov edx, dword ptr [eax + 028h]
mov dword ptr [ecx + 028h], edx
mov edx, dword ptr [eax + 038h]
mov dword ptr [ecx + 038h], edx
mov edx, dword ptr [eax + 02Ch]
mov dword ptr [ecx + 02Ch], edx
mov eax, dword ptr [eax + 03Ch]
mov dword ptr [ecx + 03Ch], eax
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
