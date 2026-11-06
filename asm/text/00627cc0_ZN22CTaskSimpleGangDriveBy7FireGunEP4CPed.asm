.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Scale:near
extern TheCamera:byte
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN4CPed10DoGunFlashEib:near
extern _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon4FireEP7CEntityP7CVectorS3_S1_S3_S3_:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern fZero:byte
extern g_blendDist_:byte
extern unk_858b1c:byte
extern unk_858cc4:byte
extern unk_8d2e90:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b6f338:byte
extern unk_b6f33c:byte
extern unk_b6f340:byte
public _ZN22CTaskSimpleGangDriveBy7FireGunEP4CPed
public loc_627d44
public loc_627d47
public loc_627dbc
public loc_627dbf
public loc_627dfd
public loc_627e07
public loc_627e6f
public loc_627e90
public loc_627ebf
public loc_627ed8
public loc_627ef8
public loc_627f1a
public loc_627f26
public loc_627fc9
public loc_627fdf
public loc_627fe8
public loc_628092
public loc_6280b1
public loc_6280c5
public loc_6280ce
public loc_628169
public loc_628188
public loc_62821a
public loc_628228
public loc_628230
public loc_628234
public loc_62829e
public loc_6282d4
public loc_6282fe
public loc_628327
public loc_62833e
.text segment byte public use32 'CODE'
_ZN22CTaskSimpleGangDriveBy7FireGunEP4CPed:
sub esp, 03Ch
push ebx
push ebp
mov ebp, ecx
mov eax, dword ptr [ebp + 030h]
add eax, 024h
mov ecx, dword ptr [eax]
push esi
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
push edi
mov edi, dword ptr [esp + 050h]
mov ecx, dword ptr [edi + 018h]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
push ecx
mov dword ptr [esp + 01Ch], eax
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov edx, dword ptr [edi + 04A0h]
mov ebx, eax
mov eax, dword ptr [edx + 014h]
push eax
push ebx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push ebx
mov esi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl esi, 6
add eax, esi
push eax
push 1
lea ecx, [esp + 028h]
push ecx
lea edx, [esp + 02Ch]
push edx
call near ptr _Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag
mov eax, dword ptr [edi + 058Ch]
movsx ecx, word ptr [eax + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [eax + 014h]
mov ebx, dword ptr [edx + 014h]
add esp, 020h
test ecx, ecx
je short loc_627d44
lea eax, [ecx + 030h]
jmp short loc_627d47
loc_627d44:
add eax, 4
loc_627d47:
fld dword ptr [esp + 010h]
fsub dword ptr [eax]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 014h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 038h]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 020h], ecx
mov ecx, edi
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 024h], edx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_627e6f
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
mov cx, word ptr [eax + unk_b6f1a8]
cmp cx, 031h
mov dword ptr [esp + 050h], 041A00000h
jne short loc_627dfd
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
je short loc_627dbc
add ecx, 030h
jmp short loc_627dbf
loc_627dbc:
lea ecx, [edi + 4]
loc_627dbf:
fld dword ptr [ecx]
fsub dword ptr [eax + unk_b6f338]
fld dword ptr [ecx + 4]
fsub dword ptr [eax + unk_b6f33c]
fld dword ptr [ecx + 8]
fsub dword ptr [eax + unk_b6f340]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fadd dword ptr ds:[g_blendDist_]
fstp dword ptr [esp + 050h]
jmp short loc_627e07
loc_627dfd:
cmp cx, 037h
jne near ptr loc_62833e
loc_627e07:
lea eax, [esp + 028h]
push eax
mov eax, dword ptr [esp + 014h]
lea ecx, [esp + 044h]
push ecx
mov ecx, dword ptr [esp + 01Ch]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 064h]
push ecx
mov ecx, offset TheCamera
mov dword ptr [edx + 8], eax
call near ptr _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 010h]
mov edx, dword ptr [edi + 0480h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 030h]
mov dword ptr [edx + 02Ch], 0
jmp near ptr loc_627ef8
loc_627e6f:
mov esi, dword ptr [ebp + 034h]
test esi, esi
je short loc_627ebf
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_627e90
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_627e90:
mov esi, dword ptr [esi + 014h]
lea ecx, [ebp + 038h]
push ecx
lea edx, [esp + 044h]
push esi
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [eax]
fsub dword ptr [esp + 01Ch]
add esp, 0Ch
fstp dword ptr [esp + 034h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 038h]
fld dword ptr [eax + 8]
jmp short loc_627ed8
loc_627ebf:
fld dword ptr [ebp + 038h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 034h]
fld dword ptr [ebp + 03Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 038h]
fld dword ptr [ebp + 040h]
loc_627ed8:
fsub dword ptr [esp + 018h]
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
loc_627ef8:
lea ecx, [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [ebp + 02Ch]
test eax, eax
je short loc_627f1a
mov cx, word ptr [eax + 02Ch]
cmp cx, 0E7h
je short loc_627f26
cmp cx, 0ECh
je short loc_627f26
loc_627f1a:
mov dl, byte ptr [ebp + 014h]
cmp dl, 1
jne near ptr loc_627fc9
loc_627f26:
mov eax, dword ptr [edi + 058Ch]
fld dword ptr [esp + 030h]
mov ecx, dword ptr [eax + 014h]
fmul dword ptr [ecx + 8]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [ecx]
faddp st(1), st(0)
fchs
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne near ptr loc_62821a
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 4]
fld dword ptr [esp + 024h]
fmul dword ptr [ecx + 8]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ecx]
faddp st(1), st(0)
fsubr dword ptr [ebx]
fsub dword ptr ds:[unk_858cc4]
fdivrp st(1), st(0)
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
fstp st(0)
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 048h]
mov edx, dword ptr [esp + 038h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
jmp near ptr loc_628228
loc_627fc9:
test eax, eax
je short loc_627fdf
mov cx, word ptr [eax + 02Ch]
cmp cx, 0EBh
je short loc_627fe8
cmp cx, 0E8h
je short loc_627fe8
loc_627fdf:
cmp dl, 3
jne near ptr loc_6280b1
loc_627fe8:
mov ecx, dword ptr [edi + 058Ch]
fld dword ptr [esp + 030h]
mov ecx, dword ptr [ecx + 014h]
fmul dword ptr [ecx + 8]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [ecx]
faddp st(1), st(0)
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_628092
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 4]
fld dword ptr [esp + 024h]
fmul dword ptr [ecx + 8]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ecx]
faddp st(1), st(0)
fsubr dword ptr [ebx + 0Ch]
fadd dword ptr ds:[unk_858cc4]
fdivrp st(1), st(0)
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 01Ch], edx
fstp st(0)
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 048h]
mov eax, dword ptr [esp + 038h]
fadd dword ptr [esp + 018h]
mov dword ptr [esp + 020h], eax
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], ecx
jmp near ptr loc_628234
loc_628092:
mov edx, dword ptr [esp + 010h]
fstp st(0)
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], ecx
jmp near ptr loc_628234
loc_6280b1:
test eax, eax
je short loc_6280c5
mov ax, word ptr [eax + 02Ch]
cmp ax, 0EAh
je short loc_6280ce
cmp ax, 0EEh
je short loc_6280ce
loc_6280c5:
cmp dl, 2
jne near ptr loc_628188
loc_6280ce:
mov edx, dword ptr [edi + 058Ch]
fld dword ptr [esp + 030h]
mov ecx, dword ptr [edx + 014h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fchs
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_628169
fld dword ptr [esp + 020h]
lea eax, [esp + 028h]
fmul dword ptr [ecx + 014h]
push eax
fld dword ptr [esp + 028h]
lea edx, [esp + 044h]
fmul dword ptr [ecx + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fsubr dword ptr [ebx + 4]
fsub dword ptr ds:[unk_858cc4]
fdiv st(0), st(1)
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
push ecx
fstp st(0)
push edx
call near ptr CVector__Scale
push eax
lea eax, [esp + 020h]
push eax
lea ecx, [esp + 048h]
push ecx
call near ptr CVector__Add
mov edx, dword ptr [eax]
mov dword ptr [esp + 034h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 8]
add esp, 018h
mov dword ptr [esp + 024h], edx
jmp near ptr loc_628234
loc_628169:
mov eax, dword ptr [esp + 010h]
fstp st(0)
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
jmp near ptr loc_628234
loc_628188:
mov eax, dword ptr [edi + 058Ch]
fld dword ptr [esp + 030h]
mov ecx, dword ptr [eax + 014h]
fmul dword ptr [ecx + 018h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_62821a
fld dword ptr [esp + 020h]
lea eax, [esp + 040h]
fmul dword ptr [ecx + 014h]
fld dword ptr [esp + 024h]
fmul dword ptr [ecx + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ecx + 010h]
lea ecx, [esp + 028h]
push ecx
faddp st(1), st(0)
fsubr dword ptr [ebx + 010h]
fadd dword ptr ds:[unk_858cc4]
fdiv st(0), st(1)
fstp dword ptr [esp + 054h]
mov edx, dword ptr [esp + 054h]
push edx
fstp st(0)
push eax
call near ptr CVector__Scale
push eax
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 048h]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr [esp + 034h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], edx
mov eax, dword ptr [eax + 8]
add esp, 018h
jmp short loc_628230
loc_62821a:
mov ecx, dword ptr [esp + 010h]
fstp st(0)
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 018h]
loc_628228:
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
loc_628230:
mov dword ptr [esp + 024h], eax
loc_628234:
mov eax, dword ptr [edi + 0528h]
or eax, 1
mov dword ptr [edi + 0528h], eax
fld dword ptr [ebp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_62829e
fld dword ptr [ebp + 03Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_62829e
fld dword ptr [ebp + 040h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_62829e
mov edx, dword ptr [ebp + 034h]
lea ecx, [esp + 01Ch]
push ecx
push 0
push edx
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
lea eax, [esp + 01Ch]
lea ecx, [esp + 01Ch]
push eax
push ecx
lea ecx, [edx + edi*1 + 05A0h]
jmp near ptr loc_628327
loc_62829e:
mov esi, dword ptr [ebp + 034h]
test esi, esi
mov eax, dword ptr [ebp + 038h]
mov ecx, dword ptr [ebp + 03Ch]
mov edx, dword ptr [ebp + 040h]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 03Ch], edx
je short loc_6282fe
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_6282d4
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_6282d4:
mov esi, dword ptr [esi + 014h]
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 044h]
push esi
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 03Ch], eax
loc_6282fe:
mov eax, dword ptr [ebp + 034h]
lea ecx, [esp + 01Ch]
push ecx
lea edx, [esp + 038h]
push edx
push eax
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
lea ecx, [esp + 01Ch]
push ecx
lea edx, [esp + 020h]
push edx
lea ecx, [eax + edi*1 + 05A0h]
loc_628327:
push edi
call near ptr _ZN7CWeapon4FireEP7CEntityP7CVectorS3_S1_S3_S3_
movzx ecx, word ptr ds:[unk_8d2e90]
push 0
push ecx
mov ecx, edi
call near ptr _ZN4CPed10DoGunFlashEib
loc_62833e:
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
