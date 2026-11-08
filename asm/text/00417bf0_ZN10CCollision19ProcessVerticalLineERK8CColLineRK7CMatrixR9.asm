.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox:near
extern _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData:near
extern _ZN14SurfaceInfos_c12IsSeeThroughEj:near
extern _ZmlRK7CMatrixRK7CVector:near
extern g_surfaceInfos:byte
extern sub_412aa0:near
extern sub_413100:near
extern sub_4140f0:near
extern unk_9659fc:byte
extern unk_965a20:byte
extern unk_965a28:byte
public _ZN10CCollision19ProcessVerticalLineERK8CColLineRK7CMatrixR9CColModelR9CColPointRfbbP15CStoredCollPoly
public loc_417c06
public loc_417c16
public loc_417cf3
public loc_417d12
public loc_417d2f
public loc_417d3a
public loc_417d44
public loc_417d63
public loc_417d80
public loc_417d8c
public loc_417da6
public loc_417dc5
public loc_417df2
public loc_417dfe
public loc_417ed5
public loc_417ee9
.text segment byte public use32 'CODE'
_ZN10CCollision19ProcessVerticalLineERK8CColLineRK7CMatrixR9CColModelR9CColPointRfbbP15CStoredCollPoly:
mov ecx, dword ptr [esp + 0Ch]
sub esp, 02Ch
push esi
mov esi, dword ptr [ecx + 02Ch]
test esi, esi
jne short loc_417c06
xor al, al
pop esi
add esp, 02Ch
ret
loc_417c06:
test byte ptr ds:[unk_965a28], 1
jne short loc_417c16
or dword ptr ds:[unk_965a28], 1
loc_417c16:
mov eax, dword ptr [esp + 034h]
fld dword ptr [eax]
push ebx
push ebp
mov ebp, dword ptr [esp + 040h]
fsub dword ptr [ebp + 030h]
push edi
fld dword ptr [eax + 4]
push ecx
fsub dword ptr [ebp + 034h]
fld dword ptr [eax + 8]
fsub dword ptr [ebp + 038h]
fld st(2)
fmul dword ptr [ebp]
fld st(1)
fmul dword ptr [ebp + 8]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [ebp + 4]
faddp st(1), st(0)
fstp dword ptr [esp + 020h]
fld st(2)
fmul dword ptr [ebp + 010h]
fld st(1)
fmul dword ptr [ebp + 018h]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [ebp + 014h]
faddp st(1), st(0)
fstp dword ptr [esp + 024h]
fxch st(2)
fmul dword ptr [ebp + 020h]
fxch st(2)
fmul dword ptr [ebp + 028h]
faddp st(2), st(0)
fmul dword ptr [ebp + 024h]
faddp st(1), st(0)
fstp dword ptr [esp + 028h]
fld dword ptr [eax + 010h]
fsub dword ptr [ebp + 030h]
fld dword ptr [eax + 014h]
fsub dword ptr [ebp + 034h]
fld dword ptr [eax + 018h]
lea eax, [esp + 020h]
fsub dword ptr [ebp + 038h]
push eax
fld st(2)
fmul dword ptr [ebp]
fld st(1)
fmul dword ptr [ebp + 8]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [ebp + 4]
faddp st(1), st(0)
fstp dword ptr [esp + 034h]
fld st(2)
fmul dword ptr [ebp + 010h]
fld st(1)
fmul dword ptr [ebp + 018h]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [ebp + 014h]
faddp st(1), st(0)
fstp dword ptr [esp + 038h]
fxch st(2)
fmul dword ptr [ebp + 020h]
fxch st(2)
fmul dword ptr [ebp + 028h]
faddp st(2), st(0)
fmul dword ptr [ebp + 024h]
faddp st(1), st(0)
fstp dword ptr [esp + 03Ch]
call near ptr _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox
add esp, 8
test al, al
je near ptr loc_417ee9
mov ecx, dword ptr [esp + 050h]
mov edx, dword ptr [ecx]
xor ebx, ebx
cmp word ptr [esi], bx
mov dword ptr [esp + 048h], edx
jle short loc_417d3a
xor edi, edi
loc_417cf3:
mov al, byte ptr [esp + 054h]
test al, al
je short loc_417d12
mov eax, dword ptr [esi + 8]
movzx ecx, byte ptr [edi + eax*1 + 010h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417d2f
loc_417d12:
mov eax, dword ptr [esp + 04Ch]
mov ecx, dword ptr [esi + 8]
lea edx, [esp + 048h]
push edx
push eax
add ecx, edi
push ecx
lea edx, [esp + 028h]
push edx
call near ptr sub_412aa0
add esp, 010h
loc_417d2f:
movsx eax, word ptr [esi]
inc ebx
add edi, 014h
cmp ebx, eax
jl short loc_417cf3
loc_417d3a:
xor ebx, ebx
cmp word ptr [esi + 2], bx
jle short loc_417d8c
xor edi, edi
loc_417d44:
mov al, byte ptr [esp + 054h]
test al, al
je short loc_417d63
mov ecx, dword ptr [esi + 0Ch]
movzx edx, byte ptr [edi + ecx*1 + 018h]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417d80
loc_417d63:
mov ecx, dword ptr [esp + 04Ch]
mov edx, dword ptr [esi + 0Ch]
lea eax, [esp + 048h]
push eax
push ecx
add edx, edi
push edx
lea eax, [esp + 028h]
push eax
call near ptr sub_413100
add esp, 010h
loc_417d80:
movsx ecx, word ptr [esi + 2]
inc ebx
add edi, 01Ch
cmp ebx, ecx
jl short loc_417d44
loc_417d8c:
push esi
call near ptr _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData
xor edi, edi
add esp, 4
mov byte ptr ds:[unk_965a20], 0
cmp word ptr [esi + 4], di
jle short loc_417dfe
xor ebx, ebx
loc_417da6:
mov al, byte ptr [esp + 054h]
test al, al
je short loc_417dc5
mov edx, dword ptr [esi + 018h]
movzx eax, byte ptr [edx + edi*8 + 6]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417df2
loc_417dc5:
mov edx, dword ptr [esp + 04Ch]
mov eax, dword ptr [esi + 01Ch]
push offset unk_9659fc
lea ecx, [esp + 04Ch]
push ecx
mov ecx, dword ptr [esi + 018h]
push edx
add eax, ebx
push eax
mov eax, dword ptr [esi + 014h]
lea edx, [ecx + edi*8]
push edx
push eax
lea ecx, [esp + 034h]
push ecx
call near ptr sub_4140f0
add esp, 01Ch
loc_417df2:
movsx edx, word ptr [esi + 4]
inc edi
add ebx, 0Ah
cmp edi, edx
jl short loc_417da6
loc_417dfe:
mov eax, dword ptr [esp + 050h]
fld dword ptr [esp + 048h]
fcomp dword ptr [eax]
fnstsw ax
test ah, 5
jp near ptr loc_417ee9
mov esi, dword ptr [esp + 04Ch]
push esi
lea ecx, [esp + 014h]
push ebp
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, esi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
add esi, 010h
push esi
lea ecx, [esp + 020h]
push ebp
push ecx
mov dword ptr [edx + 8], eax
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esi], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esi + 4], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esi + 8], edx
mov al, byte ptr ds:[unk_965a20]
add esp, 018h
test al, al
je short loc_417ed5
mov ebx, dword ptr [esp + 05Ch]
test ebx, ebx
je short loc_417ed5
push ebx
lea eax, [esp + 014h]
push ebp
mov ecx, 0Bh
mov esi, offset unk_9659fc
mov edi, ebx
push eax
rep movsd
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
lea esi, [ebx + 0Ch]
push esi
mov dword ptr [ecx + 8], eax
lea ecx, [esp + 020h]
push ebp
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esi], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esi + 4], ecx
mov edx, dword ptr [eax + 8]
add ebx, 018h
push ebx
lea eax, [esp + 02Ch]
push ebp
push eax
mov dword ptr [esi + 8], edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [ebx], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 024h
mov dword ptr [ebx + 8], eax
loc_417ed5:
mov ecx, dword ptr [esp + 048h]
mov edx, dword ptr [esp + 050h]
pop edi
pop ebp
pop ebx
mov dword ptr [edx], ecx
mov al, 1
pop esi
add esp, 02Ch
ret
loc_417ee9:
pop edi
pop ebp
pop ebx
xor al, al
pop esi
add esp, 02Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
