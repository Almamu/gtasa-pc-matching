.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _ZNK10CColSphere12IntersectRayERK7CVectorS2_RS0_S3_:near
extern sub_410040:near
public sub_5f1890
public loc_5f18a8
public loc_5f192f
public loc_5f198d
public loc_5f1a0a
public loc_5f1af3
.text segment byte public use32 'CODE'
sub_5f1890:
mov ecx, dword ptr [esp + 4]
mov eax, dword ptr [ecx + 014h]
sub esp, 03Ch
test eax, eax
push ebx
push ebp
push esi
push edi
lea esi, [eax + 030h]
jne short loc_5f18a8
lea esi, [ecx + 4]
loc_5f18a8:
mov ebp, dword ptr [esp + 05Ch]
mov ebx, dword ptr [esp + 060h]
mov edi, dword ptr [esp + 054h]
mov eax, ebp
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
push ebp
mov ecx, edi
call near ptr sub_410040
test al, al
je short loc_5f192f
mov eax, dword ptr [esp + 058h]
fld dword ptr [ebp]
fsub dword ptr [eax]
lea ecx, [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [ebp + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [ebp + 8]
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 044h]
push edx
lea eax, [esp + 018h]
push eax
push esi
mov ecx, edi
call near ptr _ZNK10CColSphere12IntersectRayERK7CVectorS2_RS0_S3_
test al, al
je short loc_5f192f
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
loc_5f192f:
fld dword ptr [ebx]
lea ecx, [esp + 010h]
fsub dword ptr [esi]
fstp dword ptr [esp + 010h]
fld dword ptr [ebx + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [ebx + 8]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 044h]
push ecx
lea edx, [esp + 018h]
push edx
push ebx
mov ecx, edi
call near ptr _ZNK10CColSphere12IntersectRayERK7CVectorS2_RS0_S3_
test al, al
jne short loc_5f198d
mov ecx, dword ptr [ebx]
mov eax, dword ptr [esp + 064h]
mov dword ptr [eax], ecx
mov edx, dword ptr [ebx + 4]
pop edi
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ebx + 8]
pop esi
pop ebp
mov dword ptr [eax + 8], ecx
xor al, al
pop ebx
add esp, 03Ch
ret
loc_5f198d:
fld dword ptr [ebx]
fsub dword ptr [esi]
fld dword ptr [ebx + 4]
fsub dword ptr [esi + 4]
fld dword ptr [ebx + 8]
fsub dword ptr [esi + 8]
fld dword ptr [esp + 040h]
fsub dword ptr [esi]
fld dword ptr [esp + 044h]
fsub dword ptr [esi + 4]
fld dword ptr [esp + 048h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 030h]
fld st(2)
fmul st(0), st(3)
fld st(4)
fmul st(0), st(5)
faddp st(1), st(0)
fld st(5)
fmul st(0), st(6)
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcompp
fstp st(0)
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_5f1a0a
mov eax, dword ptr [ebx]
mov edx, dword ptr [esp + 064h]
mov dword ptr [edx], eax
mov ecx, dword ptr [ebx + 4]
pop edi
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [ebx + 8]
pop esi
pop ebp
mov dword ptr [edx + 8], eax
xor al, al
pop ebx
add esp, 03Ch
ret
loc_5f1a0a:
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 044h]
push edx
lea eax, [esp + 018h]
push eax
push esi
mov ecx, edi
call near ptr _ZNK10CColSphere12IntersectRayERK7CVectorS2_RS0_S3_
test al, al
je near ptr loc_5f1af3
fld dword ptr [edi]
mov edx, dword ptr [esp + 014h]
fsub dword ptr [esi]
mov eax, dword ptr [esp + 018h]
fld dword ptr [edi + 4]
mov dword ptr [esp + 020h], edx
fsub dword ptr [esi + 4]
mov dword ptr [esp + 024h], eax
fld dword ptr [edi + 8]
mov ecx, dword ptr [esp + 010h]
fsub dword ptr [esi + 8]
mov dword ptr [esp + 01Ch], ecx
lea ecx, [esp + 028h]
fmul dword ptr [esp + 018h]
fxch st(1)
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fadd dword ptr [esi]
fstp st(1)
fld dword ptr [esp + 020h]
fadd dword ptr [esi + 4]
fld dword ptr [esp + 024h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 024h]
fxch st(1)
fsub dword ptr [edi]
fstp dword ptr [esp + 028h]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
fsub dword ptr [edi + 8]
fstp dword ptr [esp + 030h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [edi + 0Ch]
mov eax, dword ptr [esp + 064h]
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 030h]
fadd dword ptr [edi]
fstp dword ptr [eax]
fstp st(0)
fld dword ptr [esp + 02Ch]
fadd dword ptr [edi + 4]
fstp dword ptr [eax + 4]
fld dword ptr [esp + 030h]
fadd dword ptr [edi + 8]
fstp dword ptr [eax + 8]
loc_5f1af3:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 03Ch
ret
db 090h,090h,090h
.text ends
end
