.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlaceable__GetMatrix:near
extern CVector__Scale:near
extern CVector__Scale_0:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern a5:byte
extern fZero:byte
extern unk_858c24:byte
extern unk_858c54:byte
extern unk_858ee8:byte
extern unk_8631c4:byte
extern unk_8cc7a8:byte
extern unk_8cc7dc:byte
extern unk_8cc7e0:byte
extern unk_8ccc60:byte
extern unk_8ccc64:byte
extern unk_8ccc68:byte
extern unk_8ccc6c:byte
extern unk_8ccc70:byte
extern unk_8ccc74:byte
extern unk_8ccca0:byte
extern unk_8ccca4:byte
extern unk_b6f0ac:byte
extern unk_b6f0b0:byte
extern unk_b6f0b4:byte
extern unk_b6f0b8:byte
extern unk_b6f0c8:byte
extern unk_b7c508:byte
extern unk_b7c50c:byte
extern unk_b7c510:byte
public _ZN4CCam16Process_WheelCamERK7CVectorfff
public loc_51216b
public loc_5121ab
public loc_5121ae
public loc_5121ff
public loc_512258
public loc_5122a6
public loc_5122c4
public loc_5122f5
public loc_512315
public loc_51234c
public loc_51238e
public loc_5123bb
public loc_512618
public loc_512633
public loc_51264c
public loc_51267b
public loc_512718
public loc_51271b
public loc_512747
public loc_5127e4
public loc_512845
public loc_5128d5
public loc_5129a1
public loc_5129dd
public loc_5129e7
public loc_512a05
public loc_512ac1
public loc_512ac4
public loc_512aff
.text segment byte public use32 'CODE'
_ZN4CCam16Process_WheelCamERK7CVectorfff:
sub esp, 080h
push ebx
push ebp
push esi
mov esi, ecx
push edi
mov edi, dword ptr [esi + 021Ch]
mov dword ptr [esi + 0B4h], 0428C0000h
mov al, byte ptr [edi + 036h]
and al, 7
cmp al, 3
jne near ptr loc_5121ff
mov dword ptr [esp + 01Ch], 0BE99999Ah
mov dword ptr [esp + 020h], 0BF000000h
mov dword ptr [esp + 024h], 03DCCCCCDh
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_51216b
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51216b:
mov edi, dword ptr [edi + 014h]
lea edx, [esp + 01Ch]
push edx
lea eax, [esp + 05Ch]
push edi
push eax
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov edx, dword ptr [eax]
lea edi, [esi + 019Ch]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [esi + 021Ch]
mov ecx, dword ptr [eax + 014h]
add esp, 0Ch
test ecx, ecx
je short loc_5121ab
lea eax, [ecx + 030h]
jmp short loc_5121ae
loc_5121ab:
add eax, 4
loc_5121ae:
fld dword ptr [edi]
lea ebp, [esi + 0190h]
fadd dword ptr [eax]
mov dword ptr [esp + 01Ch], 03F800000h
mov edx, dword ptr [esp + 01Ch]
mov ecx, ebp
fstp dword ptr [edi]
mov dword ptr [esp + 020h], 0
fld dword ptr [eax + 4]
mov dword ptr [esp + 024h], 0
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 020h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
jmp near ptr loc_5122c4
loc_5121ff:
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
mov ecx, dword ptr [eax]
mov edi, dword ptr [esi + 021Ch]
mov dword ptr [esp + 040h], ecx
fld dword ptr [esp + 040h]
mov edx, dword ptr [eax + 4]
fsub dword ptr ds:[unk_8cc7dc]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], eax
fstp dword ptr [esp + 040h]
mov dword ptr [esp + 044h], 0C0133333h
mov dword ptr [esp + 048h], 03E99999Ah
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_512258
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_512258:
mov edi, dword ptr [edi + 014h]
lea edx, [esp + 040h]
push edx
lea eax, [esp + 05Ch]
push edi
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ebx, dword ptr [esi + 021Ch]
lea edi, [esi + 019Ch]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [ebx + 014h]
add esp, 0Ch
test eax, eax
jne short loc_5122a6
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5122a6:
mov edx, dword ptr [ebx + 014h]
add edx, 010h
mov ecx, dword ptr [edx]
lea ebp, [esi + 0190h]
mov eax, ebp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
loc_5122c4:
mov ecx, dword ptr [esi + 021Ch]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 2
jne near ptr loc_5123bb
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
je short loc_5122f5
mov ecx, dword ptr [esi + 021Ch]
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 5
jne near ptr loc_5123bb
loc_5122f5:
mov ebx, dword ptr [esi + 021Ch]
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_512315
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_512315:
mov eax, dword ptr [ebx + 014h]
mov edx, dword ptr [eax]
mov ebx, dword ptr [esi + 021Ch]
mov dword ptr [esp + 034h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 03Ch], edx
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_51234c
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebx + 014h]
push eax
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51234c:
mov ebx, dword ptr [ebx + 014h]
add ebx, 020h
mov ecx, dword ptr [ebx]
mov dword ptr [esp + 028h], ecx
mov edx, dword ptr [ebx + 4]
mov dword ptr [esp + 02Ch], edx
mov eax, dword ptr [ebx + 8]
mov ebx, dword ptr [esi + 021Ch]
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 040h], 0BFC66666h
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_51238e
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51238e:
mov ebx, dword ptr [ebx + 014h]
lea edx, [esp + 040h]
push edx
lea eax, [esp + 05Ch]
push ebx
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
jmp near ptr loc_5128d5
loc_5123bb:
mov ebx, dword ptr [esi + 021Ch]
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 2
jne near ptr loc_512845
cmp dword ptr [ebx + 0590h], 5
jne near ptr loc_51264c
mov dword ptr [esp + 01Ch], 0
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 020h], 0
mov edx, dword ptr [esp + 020h]
lea ecx, [esp + 028h]
push ecx
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 028h], 03F800000h
mov eax, dword ptr [esp + 028h]
lea edx, [esp + 05Ch]
push ebp
push edx
mov dword ptr [esp + 03Ch], eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 034h]
mov dword ptr [esp + 03Ch], eax
call near ptr _ZN7CVector9NormaliseEv
push ebp
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 060h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 034h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 028h]
mov dword ptr [esp + 030h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 021Ch]
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [ecx + 0460h]
test ecx, ecx
je near ptr loc_512633
push 1
push 5
lea edx, [esp + 024h]
push edx
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov ecx, dword ptr [esi + 021Ch]
fmul dword ptr [ecx + 044h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [ecx + 048h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [ecx + 04Ch]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_8ccc60]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_8ccc60]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_8ccc60]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd st(0), st(2)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
fadd st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
fstp st(0)
call near ptr CPlaceable__GetMatrix
fld dword ptr ds:[unk_8ccc64]
add eax, 010h
fmul dword ptr [eax]
mov ecx, dword ptr [esi + 021Ch]
fld dword ptr ds:[unk_8ccc64]
fmul dword ptr [eax + 4]
fld dword ptr ds:[unk_8ccc64]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 024h]
fadd dword ptr ds:[unk_8ccc68]
fstp dword ptr [esp + 024h]
cmp word ptr [ecx + 022h], 01AEh
jne near ptr loc_512618
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_8ccc6c]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_8ccc6c]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_8ccc6c]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr ds:[unk_8ccca4]
push ecx
add eax, 010h
push eax
lea edx, [esp + 060h]
push edx
call near ptr CVector__Scale_0
push eax
mov eax, dword ptr ds:[unk_8ccc70]
push eax
lea ecx, [esp + 060h]
push ecx
call near ptr CVector__Scale
fld dword ptr [esp + 034h]
fadd dword ptr [eax]
add esp, 018h
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fadd dword ptr [eax + 8]
fld dword ptr ds:[unk_8ccca0]
fmul dword ptr ds:[unk_8ccc74]
faddp st(1), st(0)
fstp dword ptr [esp + 024h]
loc_512618:
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 020h]
mov edx, edi
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
jmp near ptr loc_5128d5
loc_512633:
fld dword ptr ds:[unk_8ccc68]
db 0DCh,0C0h ; fadd st(0), st(0)
fadd dword ptr [esi + 01A4h]
fstp dword ptr [esi + 01A4h]
jmp near ptr loc_5128d5
loc_51264c:
cmp al, 2
jne near ptr loc_512845
cmp dword ptr [ebx + 0590h], 9
jne near ptr loc_5127e4
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_51267b
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51267b:
mov eax, dword ptr [ebx + 014h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 034h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 020h], 0
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 01Ch], 0
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 034h]
mov dword ptr [esp + 024h], 03F800000h
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 028h], eax
push ecx
lea eax, [esi + 01B4h]
mov dword ptr [esp + 034h], edx
push eax
lea edx, [esp + 060h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, ebp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_8cc7dc]
fsub dword ptr ds:[unk_8cc7e0]
mov ebx, dword ptr [esi + 021Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 040h]
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_512718
add eax, 030h
jmp short loc_51271b
loc_512718:
lea eax, [ebx + 4]
loc_51271b:
mov edx, dword ptr [eax]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_512747
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_512747:
mov ebx, dword ptr [ebx + 014h]
fld dword ptr [esp + 040h]
fmul dword ptr [ebx]
fld dword ptr [esp + 040h]
fmul dword ptr [ebx + 4]
fld dword ptr [esp + 040h]
fmul dword ptr [ebx + 8]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 060h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
fld dword ptr [esp + 044h]
fmul dword ptr [ebp]
fld dword ptr [esp + 044h]
fmul dword ptr [ebp + 4]
fld dword ptr [esp + 044h]
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 060h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
fld dword ptr [esp + 048h]
fmul dword ptr [esi + 01B4h]
fld dword ptr [esp + 048h]
fmul dword ptr [esi + 01B8h]
fld dword ptr [esp + 048h]
fmul dword ptr [esi + 01BCh]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 060h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
jmp near ptr loc_5128d5
loc_5127e4:
cmp al, 2
jne short loc_512845
cmp dword ptr [ebx + 0590h], 6
jne short loc_512845
fld dword ptr [ebp + 8]
fmul dword ptr [ebx + 04Ch]
fld dword ptr [ebp + 4]
fmul dword ptr [ebx + 048h]
faddp st(1), st(0)
fld dword ptr [ebx + 044h]
fmul dword ptr [ebp]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_512845
fld dword ptr [ebp]
mov edx, ebp
fchs
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [ebp + 4]
fchs
fstp dword ptr [esp + 020h]
fld dword ptr [ebp + 8]
mov ecx, dword ptr [esp + 020h]
fchs
mov dword ptr [edx], eax
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
loc_512845:
mov dword ptr [esp + 01Ch], 0
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 028h], ecx
lea ecx, [esp + 028h]
mov dword ptr [esp + 020h], 0
mov edx, dword ptr [esp + 020h]
push ecx
mov dword ptr [esp + 030h], edx
lea edx, [esp + 05Ch]
mov dword ptr [esp + 028h], 03F800000h
mov eax, dword ptr [esp + 028h]
push ebp
push edx
mov dword ptr [esp + 03Ch], eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 040h]
add esp, 0Ch
mov dword ptr [esp + 03Ch], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 034h]
push ebp
lea edx, [esp + 05Ch]
push ecx
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 034h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 034h]
add esp, 0Ch
mov dword ptr [esp + 030h], eax
call near ptr _ZN7CVector9NormaliseEv
loc_5128d5:
mov edx, dword ptr [esi + 01A4h]
mov eax, dword ptr [esi + 01A0h]
push 0
push 1
lea ecx, [esp + 018h]
push ecx
mov ecx, dword ptr [edi]
push edx
push eax
push ecx
mov dword ptr [esp + 028h], 0
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je near ptr loc_5129e7
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858c24]
fcomp dword ptr [esi + 01A4h]
fnstsw ax
test ah, 041h
jne near ptr loc_5129e7
fld dword ptr ds:[unk_b7c510]
fmul dword ptr ds:[unk_b7c510]
fld dword ptr ds:[unk_b7c50c]
fmul dword ptr ds:[unk_b7c50c]
faddp st(1), st(0)
fld dword ptr ds:[unk_b7c508]
fmul dword ptr ds:[unk_b7c508]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[unk_8cc7a8]
fnstsw ax
test ah, 041h
jne short loc_5129a1
fdivr dword ptr ds:[unk_8cc7a8]
fld dword ptr ds:[unk_b7c508]
fmul st(0), st(1)
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
fmul st(0), st(1)
mov dword ptr ds:[unk_b6f0b4], eax
call near ptr __ftol2
fmul dword ptr ds:[unk_b7c510]
mov dword ptr ds:[unk_b6f0b0], eax
call near ptr __ftol2
mov edx, dword ptr ds:[a5]
mov dword ptr ds:[unk_b6f0ac], eax
mov dword ptr ds:[unk_b6f0c8], edx
jmp short loc_5129dd
loc_5129a1:
fstp st(0)
fld dword ptr ds:[unk_b7c508]
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
mov dword ptr ds:[unk_b6f0b4], eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c510]
mov dword ptr ds:[unk_b6f0b0], eax
call near ptr __ftol2
mov dword ptr ds:[unk_b6f0ac], eax
mov eax, dword ptr ds:[a5]
mov dword ptr ds:[unk_b6f0c8], eax
loc_5129dd:
mov dword ptr ds:[unk_b6f0b8], 2
loc_5129e7:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and ecx, 01FFFFh
test ecx, ecx
mov dword ptr [esp + 018h], ecx
fild dword ptr [esp + 018h]
jge short loc_512a05
fadd dword ptr ds:[unk_858c54]
loc_512a05:
fmul dword ptr ds:[unk_8631c4]
lea ecx, [esi + 01B4h]
mov edx, ecx
fcos
fmul dword ptr ds:[unk_858ee8]
fld st(0)
fsin
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fstp dword ptr [esp + 050h]
fmul dword ptr [esp + 03Ch]
fxch st(1)
fcos
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 060h]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [edx], eax
fstp st(0)
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
mov eax, dword ptr [esp + 020h]
fadd st(0), st(1)
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fstp st(0)
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, ebp
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 021Ch]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ecx
mov esi, dword ptr [esi + 021Ch]
mov dword ptr [esp + 014h], 0
mov eax, dword ptr [esi + 014h]
xor ebp, ebp
cmp eax, ebp
mov bl, 1
je short loc_512ac1
add eax, 030h
jmp short loc_512ac4
loc_512ac1:
lea eax, [esi + 4]
loc_512ac4:
push ebp
push 1
push ebp
push ebp
push 1
push ebp
push ebp
push 1
lea edx, [esp + 034h]
push edx
lea ecx, [esp + 088h]
push ecx
push eax
push edi
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebp
je short loc_512aff
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 080h
ret 010h
loc_512aff:
pop edi
pop esi
pop ebp
mov al, bl
pop ebx
add esp, 080h
ret 010h
db 090h,090h
.text ends
end
