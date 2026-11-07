.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z11Multiply3x3RK7CVectorRK7CMatrix:near
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN7CMatrix6AttachEP11RwMatrixTagb:near
extern _ZN7CMatrixC2EP11RwMatrixTagb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _eh_handler_6b7f90:near
extern fMinusOne:byte
extern fZero:byte
extern sub_411a80:near
extern unk_858ee8:byte
extern unk_858f34:byte
extern unk_864e30:byte
extern unk_871488:byte
extern unk_8d3244:byte
extern unk_8d3248:byte
extern unk_8d324c:byte
extern unk_8d3250:byte
extern unk_8d3254:byte
extern unk_8d3258:byte
extern unk_8d325c:byte
extern unk_8d3260:byte
extern unk_8d3264:byte
extern unk_8d3274:byte
extern unk_8d3278:byte
extern unk_8d327c:byte
public CBike__bikeAnimFixIsHere
public _ZN5CBike14FixHandsToBarsEP4CPed
public loc_6b7fc6
public loc_6b80d4
public loc_6b80fd
public loc_6b811f
public loc_6b81fa
public loc_6b8551
public loc_6b88b6
public loc_6b88f1
public loc_6b8919
.text segment byte public use32 'CODE'
CBike__bikeAnimFixIsHere:
_ZN5CBike14FixHandsToBarsEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6b7f90
push eax
mov dword ptr fs:[0], esp
sub esp, 0124h
push ebx
mov ebx, ecx
mov al, byte ptr [ebx + 07B5h]
test al, al
jne short loc_6b7fc6
mov al, byte ptr [ebx + 07B4h]
test al, al
je near ptr loc_6b8919
loc_6b7fc6:
xor ecx, ecx
mov dword ptr [esp + 090h], ecx
mov dword ptr [esp + 094h], ecx
mov dword ptr [esp + 0130h], ecx
mov dword ptr [esp + 0D8h], ecx
mov dword ptr [esp + 0DCh], ecx
mov eax, dword ptr [ebx + 05A4h]
cmp eax, ecx
mov byte ptr [esp + 0130h], 1
je near ptr loc_6b88f1
push ebp
push esi
push edi
push ecx
add eax, 010h
push eax
lea ecx, [esp + 0ACh]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [ebx + 014h]
push eax
lea ecx, [esp + 060h]
call near ptr _ZN7CMatrixaSERKS_
lea eax, [esp + 0A4h]
push eax
lea ecx, [esp + 060h]
call near ptr sub_411a80
mov ebp, dword ptr [esp + 0144h]
mov ecx, dword ptr [ebp + 018h]
push ecx
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov cx, word ptr [ebx + 022h]
mov esi, eax
movsx edx, cx
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 05Ch]
add eax, 078h
mov edx, dword ptr [eax]
mov dword ptr [esp + 040h], edx
mov edx, dword ptr [eax + 4]
fld dword ptr [esp + 040h]
mov dword ptr [esp + 044h], edx
fcomp dword ptr ds:[fZero]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], eax
add esp, 4
fnstsw ax
test ah, 044h
jp near ptr loc_6b811f
fld dword ptr [esp + 040h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_6b811f
fld dword ptr [esp + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_6b811f
cmp cx, 01FEh
jne short loc_6b80d4
mov ecx, dword ptr ds:[unk_8d3250]
mov edx, dword ptr ds:[unk_8d3254]
mov eax, dword ptr ds:[unk_8d3258]
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 044h], eax
jmp near ptr loc_6b81fa
loc_6b80d4:
cmp cx, 01FDh
jne short loc_6b80fd
mov ecx, dword ptr ds:[unk_8d325c]
mov edx, dword ptr ds:[unk_8d3260]
mov eax, dword ptr ds:[unk_8d3264]
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 044h], eax
jmp near ptr loc_6b81fa
loc_6b80fd:
mov ecx, dword ptr ds:[unk_8d3244]
mov edx, dword ptr ds:[unk_8d3248]
mov eax, dword ptr ds:[unk_8d324c]
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 044h], eax
jmp near ptr loc_6b81fa
loc_6b811f:
push 018h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
mov ecx, dword ptr ds:[unk_8d3274]
mov edx, dword ptr ds:[unk_8d3278]
add esp, 0Ch
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr ds:[unk_8d327c]
shl edi, 6
add eax, edi
push 0
mov dword ptr [esp + 03Ch], ecx
push eax
lea ecx, [esp + 0F4h]
mov dword ptr [esp + 03Ch], edx
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
lea edx, [esp + 030h]
push edx
lea eax, [esp + 0F0h]
push eax
lea ecx, [esp + 058h]
push ecx
mov byte ptr [esp + 0148h], 2
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esp + 03Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 8]
lea eax, [esp + 068h]
push eax
lea ecx, [esp + 040h]
mov dword ptr [esp + 048h], edx
push ecx
lea edx, [esp + 064h]
push edx
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov ecx, dword ptr [eax]
mov dword ptr [esp + 048h], ecx
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 054h]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 04Ch], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 054h]
mov dword ptr [esp + 050h], eax
fld dword ptr [esp + 04Ch]
add esp, 018h
fadd dword ptr [esp + 040h]
lea ecx, [esp + 0ECh]
mov byte ptr [esp + 013Ch], 1
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 044h]
call near ptr _ZN7CMatrixD2Ev
loc_6b81fa:
mov al, byte ptr [ebx + 07B5h]
test al, al
je near ptr loc_6b8551
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 060h]
push edx
lea eax, [esp + 058h]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push 018h
push esi
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 048h], edx
mov dword ptr [esp + 04Ch], eax
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 050h]
shl edi, 6
add eax, edi
add eax, 030h
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 034h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 03Ch], ecx
fsub dword ptr [esp + 03Ch]
mov dword ptr [esp + 038h], edx
mov edx, eax
mov ecx, dword ptr [edx]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 04Ch]
push 019h
fsub dword ptr [esp + 03Ch]
push esi
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 03Ch]
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
fstp dword ptr [esp + 030h]
mov dword ptr [esp + 044h], edx
fld dword ptr [esp + 044h]
mov dword ptr [esp + 040h], ecx
fadd dword ptr [esp + 04Ch]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 048h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
add eax, edi
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 048h], edx
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 050h]
mov dword ptr [esp + 044h], ecx
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 04Ch]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
push 01Ah
push esi
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
add eax, edi
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 04Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 054h], edx
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 05Ch]
mov dword ptr [esp + 050h], ecx
fld dword ptr [esp + 050h]
push 017h
fadd dword ptr [esp + 05Ch]
push esi
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_871488]
shl edi, 6
fld dword ptr [esp + 064h]
add eax, edi
fmul dword ptr ds:[unk_871488]
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
fstp dword ptr [esp + 088h]
mov dword ptr [esp + 058h], ecx
mov ecx, dword ptr [edx + 4]
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_871488]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 05Ch], ecx
mov dword ptr [esp + 060h], edx
fstp dword ptr [esp + 08Ch]
push 016h
push esi
fadd dword ptr [esp + 068h]
fld dword ptr [esp + 064h]
fadd dword ptr [esp + 090h]
fld dword ptr [esp + 094h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 064h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 068h]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
add esp, 044h
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_864e30]
shl edi, 6
add eax, edi
add eax, 030h
fst dword ptr [esp + 030h]
mov edx, eax
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [edx]
fmul dword ptr ds:[unk_864e30]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
fst dword ptr [esp + 02Ch]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 050h]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 014h]
add esp, 4
fmul dword ptr ds:[unk_864e30]
fst dword ptr [esp + 048h]
fstp dword ptr [esp + 050h]
fadd dword ptr [esp + 024h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 04Ch]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
mov ecx, ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6b8551
push 012Dh
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 038h]
shl edi, 6
add eax, edi
add esp, 0Ch
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 018h], edx
fadd dword ptr [esp + 018h]
mov edx, dword ptr [esp + 048h]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 04Ch], ecx
fadd dword ptr [esp + 04Ch]
mov dword ptr [esp + 050h], edx
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
loc_6b8551:
mov al, byte ptr [ebx + 07B4h]
test al, al
je near ptr loc_6b88b6
fld dword ptr [esp + 03Ch]
lea edx, [esp + 03Ch]
fmul dword ptr ds:[fMinusOne]
push edx
lea eax, [esp + 060h]
push eax
lea ecx, [esp + 058h]
fstp dword ptr [esp + 044h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr [eax + 8]
push 022h
push esi
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 04Ch], edx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 050h]
shl edi, 6
add eax, edi
add eax, 030h
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 030h], ecx
fsub dword ptr [esp + 030h]
mov dword ptr [esp + 02Ch], edx
mov edx, eax
mov ecx, dword ptr [edx]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 04Ch]
push 023h
fsub dword ptr [esp + 030h]
push esi
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 030h]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
fstp dword ptr [esp + 03Ch]
mov dword ptr [esp + 038h], edx
fld dword ptr [esp + 038h]
mov dword ptr [esp + 034h], ecx
fadd dword ptr [esp + 048h]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 04Ch]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
add eax, edi
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 034h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 03Ch], edx
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 04Ch]
mov dword ptr [esp + 038h], ecx
fld dword ptr [esp + 038h]
push 024h
fadd dword ptr [esp + 054h]
push esi
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
add eax, edi
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 048h], edx
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 058h]
mov dword ptr [esp + 044h], ecx
fld dword ptr [esp + 044h]
push 021h
fadd dword ptr [esp + 060h]
push esi
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858f34]
shl edi, 6
fld dword ptr [esp + 068h]
add eax, edi
fmul dword ptr ds:[unk_858f34]
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
fstp dword ptr [esp + 084h]
mov dword ptr [esp + 04Ch], ecx
mov ecx, dword ptr [edx + 4]
fld dword ptr [esp + 058h]
fmul dword ptr ds:[unk_858f34]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 050h], ecx
mov dword ptr [esp + 054h], edx
fstp dword ptr [esp + 08Ch]
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 084h]
fld dword ptr [esp + 08Ch]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
push 020h
push esi
mov dword ptr [eax + 8], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
add esp, 044h
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858ee8]
shl edi, 6
add eax, edi
add eax, 030h
fst dword ptr [esp + 050h]
mov edx, eax
fld dword ptr [esp + 030h]
mov ecx, dword ptr [edx]
fmul dword ptr ds:[unk_858ee8]
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
fst dword ptr [esp + 02Ch]
mov dword ptr [esp + 018h], ecx
fstp dword ptr [esp + 04Ch]
mov dword ptr [esp + 01Ch], edx
fld dword ptr [esp + 020h]
add esp, 4
fmul dword ptr ds:[unk_858ee8]
fst dword ptr [esp + 02Ch]
fstp dword ptr [esp + 050h]
fadd dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 048h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
mov ecx, ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6b88b6
push 012Eh
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
fld dword ptr [esp + 058h]
shl edi, 6
add eax, edi
add esp, 0Ch
add eax, 030h
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 018h], edx
fadd dword ptr [esp + 018h]
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 048h], ecx
fadd dword ptr [esp + 048h]
mov dword ptr [esp + 050h], edx
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
loc_6b88b6:
lea ecx, [esp + 0A4h]
mov byte ptr [ebx + 07B4h], 0
mov byte ptr [ebx + 07B5h], 0
mov byte ptr [esp + 013Ch], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 013Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
pop esi
pop ebp
jmp short loc_6b8919
loc_6b88f1:
lea ecx, [esp + 098h]
mov byte ptr [esp + 0130h], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 050h]
mov dword ptr [esp + 0130h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
loc_6b8919:
mov ecx, dword ptr [esp + 0128h]
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0130h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
