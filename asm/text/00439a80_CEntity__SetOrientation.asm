.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CMatrix9SetRotateEfff:near
public _ZN10CPlaceable14SetOrientationEfff
public loc_439ade
.text segment byte public use32 'CODE'
_ZN10CPlaceable14SetOrientationEfff:
sub esp, 0Ch
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_439ade
mov eax, dword ptr [ecx + 030h]
mov edx, dword ptr [ecx + 034h]
mov dword ptr [esp + 4], eax
mov eax, dword ptr [ecx + 038h]
mov dword ptr [esp + 8], edx
mov edx, dword ptr [esp + 01Ch]
push edx
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 01Ch]
push eax
push edx
call near ptr _ZN7CMatrix9SetRotateEfff
fld dword ptr [esp + 4]
mov eax, dword ptr [esi + 014h]
fadd dword ptr [eax + 030h]
pop esi
fstp dword ptr [eax + 030h]
fld dword ptr [esp + 4]
fadd dword ptr [eax + 034h]
fstp dword ptr [eax + 034h]
fld dword ptr [esp + 8]
fadd dword ptr [eax + 038h]
fstp dword ptr [eax + 038h]
add esp, 0Ch
ret 0Ch
loc_439ade:
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esi + 010h], eax
pop esi
add esp, 0Ch
ret 0Ch
db 090h,090h,090h,090h
.text ends
end
