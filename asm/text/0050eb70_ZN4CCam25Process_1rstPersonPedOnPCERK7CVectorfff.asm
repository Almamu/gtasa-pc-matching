.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable10GetHeadingEv:near
extern Camera:byte
extern _Pi:byte
extern _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType:near
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN4CPad12SniperZoomInEv:near
extern _ZN4CPad13SniperZoomOutEv:near
extern _ZN4CPad16LookAroundUpDownEv:near
extern _ZN4CPad19LookAroundLeftRightEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CCamera20m_fMouseAccelHorzntlE:byte
extern _ZN7CCamera21m_fMouseAccelVerticalE:byte
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _minusPi:byte
extern _twoPi:byte
extern fMinusOne:byte
extern fOne:byte
extern fVehicleLODDistance:byte
extern fZero:byte
extern sniperZoomValue:byte
extern sub_4d58a0:near
extern sub_509c50:near
extern sub_509ce0:near
extern unk_858b3c:byte
extern unk_858b48:byte
extern unk_858b90:byte
extern unk_858ee8:byte
extern unk_858fc4:byte
extern unk_858fe4:byte
extern unk_859024:byte
extern unk_859aa4:byte
extern unk_859b50:byte
extern unk_85a5c4:byte
extern unk_8630f4:byte
extern unk_8630f8:byte
extern unk_8630fc:byte
extern unk_863100:byte
extern unk_863104:byte
extern unk_863108:byte
extern unk_8ccc54:byte
extern unk_8ccc58:byte
extern unk_8ccc5c:byte
extern unk_b6f066:byte
extern unk_b6f067:byte
extern unk_b6f0ac:byte
extern unk_b6f0b0:byte
extern unk_b6f0b4:byte
extern unk_b6f0b8:byte
extern unk_b6f0c8:byte
extern unk_b6f174:byte
extern unk_b6f980:byte
extern unk_b6fc48:byte
extern unk_b6ffc4:byte
extern unk_b6ffc8:byte
extern unk_b6ffcc:byte
extern unk_b6ffd0:byte
extern unk_b6ffd4:byte
extern unk_b6ffd8:byte
extern unk_b6ffdc:byte
extern unk_b6ffe0:byte
extern unk_b73424:byte
extern unk_b73428:byte
public _ZN4CCam25Process_1rstPersonPedOnPCERK7CVectorfff
public loc_50eb87
public loc_50eb98
public loc_50eca8
public loc_50ecdf
public loc_50ed5b
public loc_50ed86
public loc_50edc2
public loc_50ee4b
public loc_50ee4e
public loc_50ee8e
public loc_50ef63
public loc_50ef7c
public loc_50efd2
public loc_50f012
public loc_50f052
public loc_50f06f
public loc_50f0a7
public loc_50f0ba
public loc_50f0cd
public loc_50f0e0
public loc_50f0ed
public loc_50f0f1
public loc_50f10e
public loc_50f121
public loc_50f138
public loc_50f155
public loc_50f15f
public loc_50f286
public loc_50f28d
public loc_50f2af
public loc_50f2b7
public loc_50f2ea
public loc_50f31e
public loc_50f350
public loc_50f356
public loc_50f3a0
public loc_50f3bd
public loc_50f3d4
public loc_50f3dc
.text segment byte public use32 'CODE'
_ZN4CCam25Process_1rstPersonPedOnPCERK7CVectorfff:
mov al, byte ptr ds:[unk_b6ffe0]
sub esp, 050h
test al, 1
push ebx
push esi
mov esi, ecx
jne short loc_50eb87
or dword ptr ds:[unk_b6ffe0], 1
loc_50eb87:
cmp word ptr [esi + 0Ch], 027h
je short loc_50eb98
mov dword ptr [esi + 0B4h], 0428C0000h
loc_50eb98:
xor ebx, ebx
mov byte ptr ds:[unk_b6f066], bl
mov eax, dword ptr [esi + 021Ch]
cmp dword ptr [eax + 018h], ebx
db 0Fh,084h,025h,08h,00h,00h ; je 0x50f3d4
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
db 0Fh,085h,0FFh,07h,00h,00h ; jne 0x50f3bd
mov edx, dword ptr ds:[unk_8ccc54]
mov ecx, dword ptr ds:[unk_8ccc58]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr ds:[unk_8ccc5c]
push ebp
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 018h]
push edi
push eax
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
push 2
mov edi, eax
call near ptr sub_4d58a0
push eax
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push edi
mov ebp, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
mov edi, eax
shl ebp, 6
add edi, ebp
push edi
push 1
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 044h]
push edx
call near ptr _Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag
push 1
lea eax, [esp + 064h]
push eax
push edi
mov dword ptr [esp + 06Ch], ebx
mov dword ptr [esp + 070h], ebx
mov dword ptr [esp + 074h], ebx
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
mov al, byte ptr [esi + 0Ah]
add esp, 030h
db 03Ah,0C3h ; cmp al, bl
je near ptr loc_50ecdf
mov ecx, dword ptr [esp + 068h]
mov eax, dword ptr [esi + 021Ch]
mov edx, ecx
mov dword ptr [esi + 0BCh], ecx
mov dword ptr [esi + 0ACh], ebx
mov dword ptr [esi + 0A8h], edx
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne short loc_50eca8
fld dword ptr [eax + 0558h]
mov dword ptr [esi + 0ACh], ebx
fadd dword ptr ds:[unk_858fe4]
mov byte ptr ds:[unk_b6ffdc], bl
mov dword ptr ds:[unk_b6ffd8], ebx
mov dword ptr ds:[unk_b6ffd4], ebx
fstp dword ptr [esi + 0BCh]
fld dword ptr [eax + 0558h]
mov byte ptr [esi + 3], 1
fadd dword ptr ds:[unk_858fe4]
fstp dword ptr [esi + 0A8h]
loc_50eca8:
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
lea edx, [esi + 0184h]
mov edi, edx
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [edi], eax
mov dword ptr [edi + 4], ecx
mov dword ptr [edi + 8], edx
mov dword ptr ds:[unk_b6ffd0], 0
mov dword ptr ds:[unk_b6ffc4], eax
mov dword ptr ds:[unk_b6ffc8], ecx
mov dword ptr ds:[unk_b6ffcc], edx
loc_50ecdf:
mov eax, dword ptr [esp + 028h]
mov dword ptr [esi + 0188h], eax
cmp byte ptr ds:[unk_b6f067], bl
je near ptr loc_50ed86
fld dword ptr ds:[fOne]
mov ebp, dword ptr [esi + 021Ch]
fsub dword ptr ds:[unk_b6fc48]
lea edi, [esi + 0184h]
fmul dword ptr [esp + 024h]
fld dword ptr ds:[unk_b6fc48]
fmul dword ptr [edi]
faddp st(1), st(0)
fstp dword ptr [edi]
fld dword ptr ds:[fOne]
fsub dword ptr ds:[unk_b6fc48]
fmul dword ptr [esp + 02Ch]
fld dword ptr ds:[unk_b6fc48]
fmul dword ptr [esi + 018Ch]
faddp st(1), st(0)
fstp dword ptr [esi + 018Ch]
mov eax, dword ptr [ebp + 014h]
cmp eax, ebx
jne short loc_50ed5b
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_50ed5b:
mov ebp, dword ptr [ebp + 014h]
push edi
lea edx, [esp + 04Ch]
push ebp
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 02Ch], eax
jmp near ptr loc_50ee8e
loc_50ed86:
fld dword ptr [esp + 024h]
mov edi, dword ptr [esi + 021Ch]
fsub dword ptr ds:[unk_b6ffc4]
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fsub dword ptr ds:[unk_b6ffc8]
fstp dword ptr [esp + 034h]
jne short loc_50edc2
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_50edc2:
mov edi, dword ptr [edi + 014h]
add edi, 010h
mov edx, dword ptr [edi]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [edi + 4]
mov dword ptr [esp + 01Ch], eax
mov ecx, dword ptr [edi + 8]
mov dword ptr [esp + 020h], ecx
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
mov eax, dword ptr [esi + 021Ch]
fld dword ptr [esp + 034h]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fsqrt
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fxch st(1)
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 038h]
fmul dword ptr ds:[unk_863108]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_863108]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_863108]
fstp dword ptr [esp + 050h]
je short loc_50ee4b
lea eax, [ecx + 030h]
jmp short loc_50ee4e
loc_50ee4b:
add eax, 4
loc_50ee4e:
fxch st(1)
fadd dword ptr [eax]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 050h]
mov edx, dword ptr [esp + 034h]
fadd dword ptr [eax + 8]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
fadd dword ptr ds:[unk_863104]
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 02Ch]
loc_50ee8e:
lea edi, [esi + 019Ch]
mov eax, edi
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 02Ch]
push 1
mov dword ptr [eax + 4], edx
push 3
lea edx, [esp + 05Ch]
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esi + 021Ch]
push edx
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
push ebx
call near ptr _ZN4CPad6GetPadEi
mov eax, dword ptr ds:[unk_b73424]
mov ecx, dword ptr ds:[unk_b73428]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
add esp, 4
mov dword ptr [esp + 01Ch], ecx
fnstsw ax
test ah, 044h
jp near ptr loc_50f012
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_50f012
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19LookAroundLeftRightEv
movsx edx, ax
neg edx
mov dword ptr [esp + 068h], edx
push ebx
fild dword ptr [esp + 06Ch]
fstp dword ptr [esp + 018h]
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad16LookAroundUpDownEv
movsx eax, ax
mov dword ptr [esp + 068h], eax
mov dword ptr [esp + 018h], 03F800000h
fild dword ptr [esp + 068h]
fstp dword ptr [esp + 068h]
fld dword ptr ds:[fOne]
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_50ef63
fstp st(0)
fld dword ptr ds:[fMinusOne]
loc_50ef63:
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_50ef7c
mov dword ptr [esp + 018h], 0BF800000h
loc_50ef7c:
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858fc4]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_863100]
fmulp st(1), st(0)
fmulp st(1), st(0)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 068h]
fmul dword ptr ds:[unk_8630fc]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859b50]
fmulp st(1), st(0)
fmul dword ptr [esp + 018h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_50efd2:
fxch st(1)
mov ecx, esi
fadd dword ptr [esi + 0BCh]
fstp dword ptr [esi + 0BCh]
fadd dword ptr [esi + 0ACh]
fstp dword ptr [esi + 0ACh]
call near ptr sub_509c50
fld dword ptr [esi + 0ACh]
fcomp dword ptr ds:[unk_8630f8]
fnstsw ax
test ah, 041h
jne short loc_50f052
mov dword ptr [esi + 0ACh], 03F860A92h
jmp short loc_50f06f
loc_50f012:
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_859024]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 068h]
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fst dword ptr [esp + 010h]
fmul dword ptr ds:[_ZN7CCamera20m_fMouseAccelHorzntlE]
fmulp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr ds:[_ZN7CCamera21m_fMouseAccelVerticalE]
fmul dword ptr [esp + 068h]
jmp short loc_50efd2
loc_50f052:
fld dword ptr [esi + 0ACh]
fcomp dword ptr ds:[unk_8630f4]
fnstsw ax
test ah, 5
jp short loc_50f06f
mov dword ptr [esi + 0ACh], 0BFC7F1E7h
loc_50f06f:
mov ecx, dword ptr [esi + 021Ch]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
db 0Fh,084h,0DDh,00h,00h,00h ; je 0x50f15f
mov ebp, dword ptr [esi + 021Ch]
cmp dword ptr [ebp + 0FCh], ebx
db 0Fh,084h,0CBh,00h,00h,00h ; je 0x50f15f
movzx eax, word ptr [ebp + 0778h]
cmp eax, 3
db 077h,04Dh ; ja 0x50f0ed
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x50f3dc]
dd offset loc_50f3dc
loc_50f0a7:
mov ecx, dword ptr [ebp + 0FCh]
call near ptr _ZNK10CPlaceable10GetHeadingEv
fadd dword ptr ds:[unk_858fe4]
jmp short loc_50f0f1
loc_50f0ba:
mov ecx, dword ptr [ebp + 0FCh]
call near ptr _ZNK10CPlaceable10GetHeadingEv
fadd dword ptr ds:[_Pi]
jmp short loc_50f0f1
loc_50f0cd:
mov ecx, dword ptr [ebp + 0FCh]
call near ptr _ZNK10CPlaceable10GetHeadingEv
fsub dword ptr ds:[unk_858fe4]
jmp short loc_50f0f1
loc_50f0e0:
mov ecx, dword ptr [ebp + 0FCh]
call near ptr _ZNK10CPlaceable10GetHeadingEv
jmp short loc_50f0f1
loc_50f0ed:
fld dword ptr [esp + 068h]
loc_50f0f1:
fld dword ptr [esi + 0BCh]
fsub st(0), st(1)
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_50f10e
fsub dword ptr ds:[_twoPi]
jmp short loc_50f121
loc_50f10e:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_50f121
fadd dword ptr ds:[_twoPi]
loc_50f121:
fcom dword ptr [ebp + 077Ch]
fnstsw ax
test ah, 041h
jne short loc_50f138
fstp st(0)
fld dword ptr [ebp + 077Ch]
jmp short loc_50f155
loc_50f138:
fld dword ptr [ebp + 077Ch]
fchs
fstp dword ptr [esp + 068h]
fcom dword ptr [esp + 068h]
fnstsw ax
test ah, 5
jp short loc_50f155
fstp st(0)
fld dword ptr [esp + 068h]
loc_50f155:
fadd st(0), st(1)
fstp dword ptr [esi + 0BCh]
fstp st(0)
loc_50f15f:
fld dword ptr [esi + 0ACh]
lea ebp, [esi + 0190h]
fcos
mov ecx, ebp
fld dword ptr [esi + 0BCh]
fcos
fmul st(0), st(1)
fld dword ptr [esi + 0BCh]
fsin
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fld dword ptr [esi + 0ACh]
fsin
fstp dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b3c]
fstp st(1)
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858b3c]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 050h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [esp + 030h]
fadd dword ptr [edi + 4]
fld dword ptr [esp + 050h]
fadd dword ptr [edi + 8]
fld dword ptr [esp + 030h]
fsub dword ptr [edi]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
fxch st(1)
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
fsub dword ptr [edi + 8]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [ebp]
fmul dword ptr ds:[unk_858ee8]
mov ecx, esi
fld dword ptr [ebp + 4]
fmul dword ptr ds:[unk_858ee8]
fld dword ptr [ebp + 8]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 050h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 050h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
mov eax, dword ptr [esi + 0ACh]
mov dword ptr ds:[unk_b6f174], eax
call near ptr sub_509ce0
fld dword ptr [ebp]
fchs
fld dword ptr [esi + 0194h]
fpatan
mov ecx, dword ptr ds:[unk_b6f980]
fst dword ptr [esp + 068h]
fstp dword ptr [ecx + 0558h]
mov edx, dword ptr ds:[unk_b6f980]
fld dword ptr [esp + 068h]
pop edi
fstp dword ptr [edx + 055Ch]
mov eax, dword ptr ds:[unk_b6f980]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
pop ebp
je short loc_50f286
mov eax, dword ptr [esp + 060h]
push eax
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_50f28d
loc_50f286:
mov ecx, dword ptr [esp + 060h]
mov dword ptr [eax + 010h], ecx
loc_50f28d:
mov edx, dword ptr ds:[unk_b6f980]
mov eax, dword ptr [edx + 018h]
cmp eax, ebx
je short loc_50f2b7
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [edx + 014h]
add eax, 010h
cmp ecx, ebx
push eax
je short loc_50f2af
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_50f2b7
loc_50f2af:
lea ecx, [edx + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_50f2b7:
cmp word ptr [esi + 0Ch], 027h
jne near ptr loc_50f3bd
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad13SniperZoomOutEv
test al, al
jne short loc_50f2ea
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad12SniperZoomInEv
test al, al
je short loc_50f356
loc_50f2ea:
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad13SniperZoomOutEv
test al, al
je short loc_50f31e
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[sniperZoomValue]
fadd dword ptr ds:[unk_859aa4]
fmul dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_858fc4]
jmp short loc_50f350
loc_50f31e:
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad12SniperZoomInEv
test al, al
je short loc_50f356
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[sniperZoomValue]
fadd dword ptr ds:[unk_859aa4]
fmul dword ptr ds:[unk_858fc4]
fdivr dword ptr [esi + 0B4h]
loc_50f350:
fstp dword ptr [esi + 0B4h]
loc_50f356:
mov eax, 0B4h
mov dword ptr ds:[unk_b6f0b4], eax
mov dword ptr ds:[unk_b6f0ac], eax
mov dword ptr ds:[unk_b6f0b0], 0FFh
mov dword ptr ds:[unk_b6f0b8], 1
mov dword ptr ds:[unk_b6f0c8], 078h
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 041h
jne short loc_50f3a0
mov dword ptr [esi + 0B4h], 0428C0000h
loc_50f3a0:
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 5
jp short loc_50f3bd
mov dword ptr [esi + 0B4h], 041700000h
loc_50f3bd:
mov byte ptr [esi + 0Ah], bl
mov edx, dword ptr ds:[Camera]
push 03D4CCCCDh
push edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_50f3d4:
pop esi
pop ebx
add esp, 050h
ret 010h
loc_50f3dc:
dd offset loc_50f0a7
dd offset loc_50f0ba
dd offset loc_50f0cd
dd offset loc_50f0e0
nop
nop
nop
nop
.text ends
end
