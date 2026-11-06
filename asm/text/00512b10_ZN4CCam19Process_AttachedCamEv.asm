.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern __ftol2:near
extern a5:byte
extern unk_858c24:byte
extern unk_8595ec:byte
extern unk_8cc7a8:byte
extern unk_b6f054:byte
extern unk_b6f0ac:byte
extern unk_b6f0b0:byte
extern unk_b6f0b4:byte
extern unk_b6f0b8:byte
extern unk_b6f0c8:byte
extern unk_b6f960:byte
extern unk_b6f96c:byte
extern unk_b6f978:byte
extern unk_b6f980:byte
extern unk_b6f984:byte
extern unk_b7c508:byte
extern unk_b7c50c:byte
extern unk_b7c510:byte
public _ZN4CCam19Process_AttachedCamEv
public loc_512b54
public loc_512b93
public loc_512b96
public loc_512bde
public loc_512c1e
public loc_512c21
public loc_512c53
public loc_512c65
public loc_512c68
public loc_512ca0
public loc_512e02
public loc_512e3b
public loc_512e4a
.text segment byte public use32 'CODE'
_ZN4CCam19Process_AttachedCamEv:
sub esp, 038h
push ebx
mov ebx, ecx
mov dword ptr [ebx + 0B4h], 0428C0000h
fld dword ptr ds:[unk_b6f978]
mov ecx, dword ptr ds:[unk_b6f984]
fmul dword ptr ds:[unk_8595ec]
mov eax, dword ptr [ecx + 014h]
test eax, eax
push esi
lea esi, [ecx + 014h]
push edi
fstp dword ptr [esp + 010h]
mov edi, ecx
jne short loc_512b54
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_512b54:
mov esi, dword ptr [esi]
push offset unk_b6f960
lea ecx, [esp + 03Ch]
push esi
push ecx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
lea edi, [ebx + 019Ch]
mov edx, edi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov ecx, dword ptr ds:[unk_b6f984]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
test eax, eax
je short loc_512b93
add eax, 030h
jmp short loc_512b96
loc_512b93:
lea eax, [ecx + 4]
loc_512b96:
fld dword ptr [edi]
fadd dword ptr [eax]
fstp dword ptr [edi]
fld dword ptr [eax + 4]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [eax + 8]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
mov al, byte ptr ds:[unk_b6f054]
test al, al
je near ptr loc_512c53
mov ecx, dword ptr ds:[unk_b6f984]
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea esi, [ecx + 014h]
push ebp
mov ebp, ecx
jne short loc_512bde
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_512bde:
mov esi, dword ptr [esi]
push offset unk_b6f96c
lea edx, [esp + 040h]
push esi
push edx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov edx, dword ptr [eax]
lea esi, [ebx + 0190h]
mov ecx, esi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr ds:[unk_b6f984]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
test eax, eax
pop ebp
je short loc_512c1e
add eax, 030h
jmp short loc_512c21
loc_512c1e:
lea eax, [ecx + 4]
loc_512c21:
fld dword ptr [esi]
fadd dword ptr [eax]
fstp dword ptr [esi]
fld dword ptr [eax + 4]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [eax + 8]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
fld dword ptr [esi]
fsub dword ptr [edi]
fstp dword ptr [esi]
fld dword ptr [esi + 4]
fsub dword ptr [edi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esi + 8]
fsub dword ptr [edi + 8]
fstp dword ptr [esi + 8]
jmp short loc_512ca0
loc_512c53:
mov ecx, dword ptr ds:[unk_b6f980]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_512c65
add eax, 030h
jmp short loc_512c68
loc_512c65:
lea eax, [ecx + 4]
loc_512c68:
fld dword ptr [eax]
lea esi, [ebx + 0190h]
fsub dword ptr [edi]
mov ecx, esi
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 030h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 030h]
fsub dword ptr [edi + 8]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [ecx + 8], edx
loc_512ca0:
mov ecx, esi
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esp + 02Ch], 0
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 014h], eax
lea eax, [esp + 014h]
mov dword ptr [esp + 030h], 0
mov ecx, dword ptr [esp + 030h]
push eax
mov dword ptr [esp + 01Ch], ecx
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 038h], 03F800000h
mov edx, dword ptr [esp + 038h]
push esi
push ecx
mov dword ptr [esp + 028h], edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 02Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], edx
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 040h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 014h]
mov dword ptr [esp + 01Ch], edx
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [ebx + 01A4h]
mov edx, dword ptr [ebx + 01A0h]
push 0
push 1
lea eax, [esp + 014h]
push eax
mov eax, dword ptr [edi]
push ecx
push edx
push eax
mov dword ptr [esp + 024h], 0
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je near ptr loc_512e4a
fld dword ptr [esp + 0Ch]
fsub dword ptr ds:[unk_858c24]
fcomp dword ptr [ebx + 01A4h]
fnstsw ax
test ah, 041h
jne near ptr loc_512e4a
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
jne short loc_512e02
fdivr dword ptr ds:[unk_8cc7a8]
fld dword ptr ds:[unk_b7c508]
fmul st(0), st(1)
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
fmul st(0), st(1)
mov dword ptr ds:[unk_b6f0b4], eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c510]
fmul st(0), st(1)
mov dword ptr ds:[unk_b6f0b0], eax
call near ptr __ftol2
fstp st(0)
mov ecx, dword ptr ds:[a5]
mov dword ptr ds:[unk_b6f0c8], ecx
jmp short loc_512e3b
loc_512e02:
fstp st(0)
fld dword ptr ds:[unk_b7c508]
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
mov dword ptr ds:[unk_b6f0b4], eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c510]
mov dword ptr ds:[unk_b6f0b0], eax
call near ptr __ftol2
mov edx, dword ptr ds:[a5]
mov dword ptr ds:[unk_b6f0c8], edx
loc_512e3b:
mov dword ptr ds:[unk_b6f0ac], eax
mov dword ptr ds:[unk_b6f0b8], 2
loc_512e4a:
fld dword ptr [esp + 010h]
add ebx, 01B4h
fsin
pop edi
pop esi
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 8]
fcos
fld dword ptr [esp + 0Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 02Ch]
fstp st(0)
fld dword ptr [esp + 024h]
fadd st(0), st(1)
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [ebx], eax
fstp st(0)
fstp st(0)
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 01Ch]
fadd dword ptr [esp + 038h]
mov dword ptr [ebx + 4], ecx
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
mov dword ptr [ebx + 8], edx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
pop ebx
add esp, 038h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
