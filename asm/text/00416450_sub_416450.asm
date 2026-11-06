.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
public sub_416450
public loc_4164bf
public loc_41659f
.text segment byte public use32 'CODE'
sub_416450:
sub esp, 028h
push ebx
push esi
mov esi, dword ptr [esp + 034h]
fld dword ptr [esi]
push edi
mov edi, dword ptr [esp + 03Ch]
fsub dword ptr [edi]
fstp dword ptr [esp + 010h]
fld dword ptr [esi + 4]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 8]
fsub dword ptr [edi + 8]
fst dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fsub dword ptr [edi + 0Ch]
fstp dword ptr [esp + 038h]
fld dword ptr [esi + 0Ch]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4164bf
mov dword ptr [esp + 038h], 0
loc_4164bf:
fld dword ptr [esp + 038h]
mov ebx, dword ptr [esp + 044h]
fmul dword ptr [esp + 038h]
fst dword ptr [esp + 03Ch]
fcomp dword ptr [ebx]
fnstsw ax
test ah, 5
jp near ptr loc_41659f
fld dword ptr [esp + 038h]
fcomp dword ptr [esi + 0Ch]
fnstsw ax
test ah, 5
jp near ptr loc_41659f
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 038h]
mov eax, dword ptr [esp + 040h]
fld dword ptr [esp + 014h]
mov ecx, eax
fmul dword ptr [esp + 038h]
add esi, 010h
fld dword ptr [esp + 018h]
add edi, 010h
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 030h]
fld dword ptr [esi - 010h]
fsub st(0), st(2)
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [esi - 0Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fstp st(0)
fld dword ptr [esi - 8]
mov dword ptr [ecx], edx
fsub dword ptr [esp + 030h]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx + 4], edx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 010h]
lea ecx, [eax + 010h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 014h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx + 8], edx
mov dx, word ptr [esi]
lea ecx, [eax + 020h]
mov word ptr [ecx], dx
mov dl, byte ptr [esi + 2]
mov byte ptr [ecx + 2], dl
mov dx, word ptr [edi]
lea ecx, [eax + 023h]
mov word ptr [ecx], dx
mov dl, byte ptr [edi + 2]
mov byte ptr [ecx + 2], dl
mov ecx, dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 03Ch]
pop edi
mov dword ptr [eax + 028h], ecx
pop esi
mov dword ptr [ebx], edx
mov al, 1
pop ebx
add esp, 028h
ret
loc_41659f:
pop edi
pop esi
xor al, al
pop ebx
add esp, 028h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
