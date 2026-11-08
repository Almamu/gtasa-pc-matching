.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _CSurfaceData__isShootT:near
extern _Z6InvertRK7CMatrixRS_:near
extern _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox:near
extern _ZN10CCollision14TestLineSphereERK8CColLineRK10CColSphere:near
extern _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData:near
extern _ZN14SurfaceInfos_c12IsSeeThroughEj:near
extern _ZN8CColLineC2ERK7CVectorS2_:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _atexit:near
extern g_surfaceInfos:byte
extern m:byte
extern sub_413ac0:near
extern unk_9659a0:byte
extern unk_9659a4:byte
extern unk_9659a8:byte
extern unknown_libname_136:near
public sub_417730
public loc_417748
public loc_417781
public loc_4177e8
public loc_417807
public loc_417826
public loc_417841
public loc_41784c
public loc_417856
public loc_417875
public loc_417894
public loc_4178af
public loc_4178bb
public loc_4178d0
public loc_4178ef
public loc_41790e
public loc_417930
public loc_41793c
public loc_417945
.text segment byte public use32 'CODE'
sub_417730:
sub esp, 038h
push ebp
mov ebp, dword ptr [esp + 048h]
push esi
mov esi, dword ptr [ebp + 02Ch]
test esi, esi
jne short loc_417748
pop esi
xor al, al
pop ebp
add esp, 038h
ret
loc_417748:
test byte ptr ds:[unk_9659a8], 1
jne short loc_417781
mov edx, dword ptr ds:[unk_9659a8]
or edx, 1
push offset unknown_libname_136
mov dword ptr ds:[unk_9659a8], edx
mov dword ptr ds:[unk_9659a0], 0
mov dword ptr ds:[unk_9659a4], 0
call near ptr _atexit
add esp, 4
loc_417781:
mov eax, dword ptr [esp + 048h]
push edi
push offset m
push eax
call near ptr _Z6InvertRK7CMatrixRS_
mov edi, dword ptr [esp + 050h]
lea ecx, [edi + 010h]
push ecx
lea edx, [esp + 018h]
push offset m
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 014h
push eax
push edi
lea eax, [esp + 020h]
push offset m
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 0Ch
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN8CColLineC2ERK7CVectorS2_
lea ecx, [esp + 024h]
push ebp
push ecx
call near ptr _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox
add esp, 8
test al, al
je near ptr loc_41793c
xor ebp, ebp
cmp word ptr [esi], bp
jle short loc_41784c
xor edi, edi
loc_4177e8:
mov al, byte ptr [esp + 054h]
test al, al
je short loc_417807
mov edx, dword ptr [esi + 8]
movzx eax, byte ptr [edi + edx*1 + 010h]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417841
loc_417807:
mov al, byte ptr [esp + 058h]
test al, al
je short loc_417826
mov ecx, dword ptr [esi + 8]
movzx edx, byte ptr [edi + ecx*1 + 010h]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isShootT
test al, al
jne short loc_417841
loc_417826:
mov eax, dword ptr [esi + 8]
add eax, edi
push eax
lea ecx, [esp + 028h]
push ecx
call near ptr _ZN10CCollision14TestLineSphereERK8CColLineRK10CColSphere
add esp, 8
test al, al
jne near ptr loc_417945
loc_417841:
movsx edx, word ptr [esi]
inc ebp
add edi, 014h
cmp ebp, edx
jl short loc_4177e8
loc_41784c:
xor ebp, ebp
cmp word ptr [esi + 2], bp
jle short loc_4178bb
xor edi, edi
loc_417856:
mov al, byte ptr [esp + 054h]
test al, al
je short loc_417875
mov eax, dword ptr [esi + 0Ch]
movzx ecx, byte ptr [edi + eax*1 + 018h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_4178af
loc_417875:
mov al, byte ptr [esp + 058h]
test al, al
je short loc_417894
mov edx, dword ptr [esi + 0Ch]
movzx eax, byte ptr [edi + edx*1 + 018h]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isShootT
test al, al
jne short loc_4178af
loc_417894:
mov ecx, dword ptr [esi + 0Ch]
add ecx, edi
push ecx
lea edx, [esp + 028h]
push edx
call near ptr _ZN10CCollision14TestLineBox_DWERK8CColLineRK4CBox
add esp, 8
test al, al
jne near ptr loc_417945
loc_4178af:
movsx eax, word ptr [esi + 2]
inc ebp
add edi, 01Ch
cmp ebp, eax
jl short loc_417856
loc_4178bb:
push esi
call near ptr _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData
xor edi, edi
add esp, 4
cmp word ptr [esi + 4], di
jle short loc_41793c
xor ebp, ebp
mov edi, edi
loc_4178d0:
mov al, byte ptr [esp + 054h]
test al, al
je short loc_4178ef
mov ecx, dword ptr [esi + 018h]
movzx edx, byte ptr [ecx + edi*8 + 6]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c12IsSeeThroughEj
test al, al
jne short loc_417930
loc_4178ef:
mov al, byte ptr [esp + 058h]
test al, al
je short loc_41790e
mov eax, dword ptr [esi + 018h]
movzx ecx, byte ptr [eax + edi*8 + 6]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isShootT
test al, al
jne short loc_417930
loc_41790e:
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 018h]
add edx, ebp
push edx
mov edx, dword ptr [esi + 014h]
lea ecx, [eax + edi*8]
push ecx
push edx
lea eax, [esp + 030h]
push eax
call near ptr sub_413ac0
add esp, 010h
test al, al
jne short loc_417945
loc_417930:
movsx ecx, word ptr [esi + 4]
inc edi
add ebp, 0Ah
cmp edi, ecx
jl short loc_4178d0
loc_41793c:
pop edi
pop esi
xor al, al
pop ebp
add esp, 038h
ret
loc_417945:
pop edi
pop esi
mov al, 1
pop ebp
add esp, 038h
ret
db 090h,090h
.text ends
end
