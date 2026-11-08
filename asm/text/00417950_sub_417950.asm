.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _CSurfaceData__isShootT:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z6InvertRK7CMatrixRS_:near
extern _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox:near
extern _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData:near
extern _ZN14SurfaceInfos_c12IsSeeThroughEj:near
extern _ZN8CColLineC2ERK7CVectorS2_:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _atexit:near
extern g_surfaceInfos:byte
extern sub_412aa0:near
extern sub_413100:near
extern sub_4140f0:near
extern unk_9655d0:byte
extern unk_9659b0:byte
extern unk_9659f0:byte
extern unk_9659f4:byte
extern unk_9659f8:byte
extern unknown_libname_137:near
public sub_417950
public loc_417984
public loc_417999
public loc_417a10
public loc_417a2f
public loc_417a4e
public loc_417a67
public loc_417a72
public loc_417a80
public loc_417a9f
public loc_417abe
public loc_417ad7
public loc_417ae3
public loc_417b00
public loc_417b1f
public loc_417b3e
public loc_417b6e
public loc_417b7a
public loc_417be1
.text segment byte public use32 'CODE'
sub_417950:
mov al, byte ptr ds:[unk_9659f8]
sub esp, 038h
test al, 1
jne short loc_417984
mov edx, dword ptr ds:[unk_9659f8]
xor eax, eax
or edx, 1
push offset unknown_libname_137
mov dword ptr ds:[unk_9659f8], edx
mov dword ptr ds:[unk_9659f0], eax
mov dword ptr ds:[unk_9659f4], eax
call near ptr _atexit
add esp, 4
loc_417984:
push ebp
mov ebp, dword ptr [esp + 048h]
push esi
mov esi, dword ptr [ebp + 02Ch]
test esi, esi
jne short loc_417999
pop esi
xor al, al
pop ebp
add esp, 038h
ret
loc_417999:
mov eax, dword ptr [esp + 048h]
push ebx
push edi
push offset unk_9659b0
push eax
call near ptr _Z6InvertRK7CMatrixRS_
mov edi, dword ptr [esp + 054h]
lea ecx, [edi + 010h]
push ecx
lea edx, [esp + 01Ch]
push offset unk_9659b0
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 014h
push eax
push edi
lea eax, [esp + 024h]
push offset unk_9659b0
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 0Ch
push eax
lea ecx, [esp + 030h]
call near ptr _ZN8CColLineC2ERK7CVectorS2_
lea ecx, [esp + 028h]
push ebp
push ecx
call near ptr _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox
add esp, 8
test al, al
je near ptr loc_417be1
mov edx, dword ptr [esp + 05Ch]
mov eax, dword ptr [edx]
mov ebx, dword ptr [esp + 058h]
xor ebp, ebp
cmp word ptr [esi], bp
mov dword ptr [esp + 054h], eax
jle short loc_417a72
xor edi, edi
nop
loc_417a10:
mov al, byte ptr [esp + 060h]
test al, al
je short loc_417a2f
mov ecx, dword ptr [esi + 8]
movzx edx, byte ptr [edi + ecx*1 + 010h]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417a67
loc_417a2f:
mov al, byte ptr [esp + 064h]
test al, al
je short loc_417a4e
mov eax, dword ptr [esi + 8]
movzx ecx, byte ptr [edi + eax*1 + 010h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isShootT
test al, al
jne short loc_417a67
loc_417a4e:
mov eax, dword ptr [esi + 8]
lea edx, [esp + 054h]
push edx
push ebx
add eax, edi
push eax
lea ecx, [esp + 034h]
push ecx
call near ptr sub_412aa0
add esp, 010h
loc_417a67:
movsx edx, word ptr [esi]
inc ebp
add edi, 014h
cmp ebp, edx
jl short loc_417a10
loc_417a72:
xor ebp, ebp
cmp word ptr [esi + 2], bp
jle short loc_417ae3
xor edi, edi
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_417a80:
mov al, byte ptr [esp + 060h]
test al, al
je short loc_417a9f
mov eax, dword ptr [esi + 0Ch]
movzx ecx, byte ptr [edi + eax*1 + 018h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417ad7
loc_417a9f:
mov al, byte ptr [esp + 064h]
test al, al
je short loc_417abe
mov edx, dword ptr [esi + 0Ch]
movzx eax, byte ptr [edi + edx*1 + 018h]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isShootT
test al, al
jne short loc_417ad7
loc_417abe:
mov edx, dword ptr [esi + 0Ch]
lea ecx, [esp + 054h]
push ecx
push ebx
add edx, edi
push edx
lea eax, [esp + 034h]
push eax
call near ptr sub_413100
add esp, 010h
loc_417ad7:
movsx ecx, word ptr [esi + 2]
inc ebp
add edi, 01Ch
cmp ebp, ecx
jl short loc_417a80
loc_417ae3:
push esi
call near ptr _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData
xor edi, edi
add esp, 4
cmp word ptr [esi + 4], di
jle near ptr loc_417b7a
xor ebp, ebp
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_417b00:
mov al, byte ptr [esp + 060h]
test al, al
je short loc_417b1f
mov edx, dword ptr [esi + 018h]
movzx eax, byte ptr [edx + edi*8 + 6]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417b6e
loc_417b1f:
mov al, byte ptr [esp + 064h]
test al, al
je short loc_417b3e
mov ecx, dword ptr [esi + 018h]
movzx edx, byte ptr [ecx + edi*8 + 6]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isShootT
test al, al
jne short loc_417b6e
loc_417b3e:
mov ecx, dword ptr [esi + 01Ch]
mov edx, dword ptr [esi + 018h]
push 0
lea eax, [esp + 058h]
push eax
push ebx
add ecx, ebp
push ecx
mov ecx, dword ptr [esi + 014h]
lea eax, [edx + edi*8]
push eax
push ecx
lea edx, [esp + 040h]
push edx
call near ptr sub_4140f0
add esp, 01Ch
test al, al
je short loc_417b6e
inc dword ptr ds:[unk_9655d0]
loc_417b6e:
movsx eax, word ptr [esi + 4]
inc edi
add ebp, 0Ah
cmp edi, eax
jl short loc_417b00
loc_417b7a:
fld dword ptr [esp + 054h]
mov ebp, dword ptr [esp + 05Ch]
fcomp dword ptr [ebp]
fnstsw ax
test ah, 5
jp short loc_417be1
mov edi, dword ptr [esp + 050h]
push ebx
lea ecx, [esp + 020h]
push edi
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, ebx
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
lea esi, [ebx + 010h]
push esi
lea ecx, [esp + 02Ch]
push edi
push ecx
mov dword ptr [edx + 8], eax
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esi], edx
mov ecx, dword ptr [eax + 4]
add esp, 018h
mov dword ptr [esi + 4], ecx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [esp + 054h]
pop edi
pop ebx
mov dword ptr [esi + 8], edx
mov dword ptr [ebp], eax
pop esi
mov al, 1
pop ebp
add esp, 038h
ret
loc_417be1:
pop edi
pop ebx
pop esi
xor al, al
pop ebp
add esp, 038h
ret
db 090h,090h,090h,090h,090h
.text ends
end
