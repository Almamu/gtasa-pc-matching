.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN17CVehicleAnimGroup3SetEaaiiPKfS1_S1_
.text segment byte public use32 'CODE'
_ZN17CVehicleAnimGroup3SetEaaiiPKfS1_S1_:
mov al, byte ptr [esp + 4]
mov dl, byte ptr [esp + 8]
mov byte ptr [ecx], al
mov eax, dword ptr [esp + 0Ch]
mov byte ptr [ecx + 1], dl
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 014h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 010h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [ecx + 014h], edx
mov edx, dword ptr [eax + 0Ch]
mov dword ptr [ecx + 018h], edx
mov eax, dword ptr [eax + 010h]
mov dword ptr [ecx + 01Ch], eax
mov eax, dword ptr [esp + 018h]
mov edx, dword ptr [eax]
mov dword ptr [ecx + 020h], edx
mov edx, dword ptr [esp + 01Ch]
push esi
mov esi, dword ptr [edx]
mov dword ptr [ecx + 030h], esi
mov esi, dword ptr [eax + 4]
mov dword ptr [ecx + 024h], esi
mov esi, dword ptr [edx + 4]
mov dword ptr [ecx + 034h], esi
mov esi, dword ptr [eax + 8]
mov dword ptr [ecx + 028h], esi
mov esi, dword ptr [edx + 8]
mov dword ptr [ecx + 038h], esi
mov eax, dword ptr [eax + 0Ch]
mov dword ptr [ecx + 02Ch], eax
mov edx, dword ptr [edx + 0Ch]
mov dword ptr [ecx + 03Ch], edx
pop esi
ret 01Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
