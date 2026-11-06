.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
public sub_5f1670
public loc_5f16a3
.text segment byte public use32 'CODE'
sub_5f1670:
sub esp, 024h
mov eax, dword ptr [esp + 02Ch]
push ebx
push ebp
lea ecx, [eax + 024h]
mov edx, dword ptr [ecx]
push esi
push edi
mov edi, dword ptr [esp + 040h]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
xor ebx, ebx
mov ebp, edi
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 030h], ebx
lea esi, [eax + 8]
sub ebp, eax
loc_5f16a3:
fld dword ptr [esi - 8]
lea ecx, [esp + 01Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi - 4]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
fld dword ptr [esi]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 020h]
fchs
mov ecx, edx
mov dword ptr [esp + 028h], edx
mov eax, edi
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 030h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [eax + 8], ecx
fmul dword ptr [esi + ebp*1]
fld dword ptr [esp + 014h]
inc ebx
fmul dword ptr [edi + 4]
add esi, 0Ch
add edi, 0Ch
cmp ebx, 4
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [edi - 0Ch]
faddp st(1), st(0)
fchs
fstp dword ptr [edx + ebx*4 - 4]
mov eax, dword ptr [esi - 014h]
mov ecx, dword ptr [esi - 010h]
mov edx, dword ptr [esi - 0Ch]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
jl near ptr loc_5f16a3
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
