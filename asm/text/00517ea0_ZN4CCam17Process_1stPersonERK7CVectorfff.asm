.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Scale_0:near
extern CVector__Scale_1:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN4CCam16Process_WheelCamERK7CVectorfff:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN5CBike19CalculateLeanMatrixEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CCamera13SetMotionBlurEiiiii:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK8CVehicle12IsUpsideDownEv:near
extern __ftol2:near
extern _vectorOpPlus:near
extern a5:byte
extern fZero:byte
extern unk_858b10:byte
extern unk_858b8c:byte
extern unk_858c24:byte
extern unk_858c54:byte
extern unk_858fe4:byte
extern unk_859018:byte
extern unk_8631ec:byte
extern unk_8cc7a8:byte
extern unk_8cc7b4:byte
extern unk_8ccd0c:byte
extern unk_8ccd10:byte
extern unk_8ccd14:byte
extern unk_b6ec20:byte
extern unk_b6f18c:byte
extern unk_b7004c:byte
extern unk_b7c508:byte
extern unk_b7c50c:byte
extern unk_b7c510:byte
public _ZN4CCam17Process_1stPersonERK7CVectorfff
public loc_517f1f
public loc_517f33
public loc_517f5e
public loc_517f7d
public loc_517fc6
public loc_517fe1
public loc_518047
public loc_518076
public loc_51809f
public loc_5180be
public loc_5180eb
public loc_518102
public loc_518181
public loc_518184
public loc_5181be
public loc_5182bd
public loc_5182c0
public loc_5182e2
public loc_5182e8
public loc_51831e
public loc_51832a
public loc_51834b
public loc_518355
public loc_5184bb
public loc_5184e0
public loc_5184f1
public loc_5184f6
.text segment byte public use32 'CODE'
_ZN4CCam17Process_1stPersonERK7CVectorfff:
sub esp, 05Ch
push ebp
push esi
mov esi, ecx
mov byte ptr ds:[unk_b6ec20], 1
mov eax, dword ptr [esi + 021Ch]
mov dword ptr [esi + 0B4h], 0428C0000h
mov ecx, dword ptr [eax + 018h]
xor ebp, ebp
cmp ecx, ebp
je near ptr loc_5184f6
mov cl, byte ptr [esi + 0Ah]
test cl, cl
je short loc_517f33
mov ecx, dword ptr [esp + 06Ch]
mov edx, ecx
mov dword ptr [esi + 0BCh], ecx
mov dword ptr [esi + 0ACh], ebp
mov dword ptr [esi + 0A8h], edx
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne short loc_517f1f
fld dword ptr [eax + 0558h]
mov dword ptr [esi + 0ACh], ebp
fadd dword ptr ds:[unk_858fe4]
fstp dword ptr [esi + 0BCh]
fld dword ptr [eax + 0558h]
fadd dword ptr ds:[unk_858fe4]
fstp dword ptr [esi + 0A8h]
loc_517f1f:
mov dword ptr ds:[unk_b7004c], 0
mov dword ptr ds:[unk_b6f18c], 0
loc_517f33:
mov ecx, dword ptr [esi + 021Ch]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
push ebx
je near ptr loc_5184f1
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_517f5e
fadd dword ptr ds:[unk_858c54]
loc_517f5e:
fstp dword ptr [esp + 0Ch]
fld dword ptr ds:[unk_8ccd14]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_517f7d
mov dword ptr ds:[unk_8ccd14], 0
loc_517f7d:
fld dword ptr [esp + 0Ch]
mov bl, 080h
fsub dword ptr ds:[unk_8ccd14]
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_8ccd10]
fnstsw ax
test ah, 5
jnp short loc_517fe1
cmp dword ptr [ecx + 0590h], 9
jne near ptr loc_51809f
test byte ptr [ecx + 0614h], bl
jne short loc_517fc6
fld dword ptr ds:[unk_b6f18c]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_51809f
loc_517fc6:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_8ccd10]
fnstsw ax
test ah, 1
jne short loc_517fe1
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr ds:[unk_8ccd14], ecx
loc_517fe1:
push ebp
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 0Ah], bp
jne near ptr loc_51809f
push ebp
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 0Eh], bp
jne near ptr loc_51809f
mov edx, dword ptr [esp + 078h]
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 070h]
push edx
mov edx, dword ptr [esp + 070h]
push eax
push ecx
push edx
mov ecx, esi
call near ptr _ZN4CCam16Process_WheelCamERK7CVectorfff
test al, al
je short loc_518076
mov eax, dword ptr [esi + 021Ch]
test byte ptr [eax + 0614h], bl
je short loc_518047
pop ebx
pop esi
mov dword ptr ds:[unk_b6f18c], 042480000h
pop ebp
add esp, 05Ch
ret 010h
loc_518047:
fld dword ptr ds:[unk_b6f18c]
fsub dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr ds:[unk_b6f18c]
mov esi, dword ptr [esi + 021Ch]
mov al, byte ptr [esi + 0614h]
or al, bl
pop ebx
mov byte ptr [esi + 0614h], al
pop esi
pop ebp
add esp, 05Ch
ret 010h
loc_518076:
mov dword ptr ds:[unk_b6f18c], 0
mov eax, dword ptr [esi + 021Ch]
mov cl, byte ptr [eax + 0614h]
and cl, 07Fh
mov dword ptr ds:[unk_8ccd14], 0
mov byte ptr [eax + 0614h], cl
loc_51809f:
push edi
mov edi, dword ptr [esi + 021Ch]
cmp dword ptr [edi + 014h], ebp
jne short loc_5180be
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5180be:
mov ecx, dword ptr [esi + 021Ch]
cmp dword ptr [ecx + 0590h], 9
mov ebp, dword ptr [edi + 014h]
mov dword ptr [esp + 074h], ebp
jne short loc_5180eb
call near ptr _ZN5CBike19CalculateLeanMatrixEv
mov ecx, dword ptr [esi + 021Ch]
lea edx, [ecx + 05CCh]
mov dword ptr [esp + 074h], edx
mov ebp, edx
loc_5180eb:
movsx eax, word ptr [ecx + 022h]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp dword ptr [eax + 03Ch], 5
mov eax, dword ptr [eax + 05Ch]
je short loc_518102
add eax, 030h
loc_518102:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [eax + 8]
fadd dword ptr ds:[unk_859018]
mov dword ptr [esp + 020h], eax
lea ecx, [esp + 018h]
fstp dword ptr [esp + 01Ch]
push ecx
fld dword ptr [esp + 024h]
lea edx, [esp + 058h]
fadd dword ptr ds:[unk_8631ec]
push ebp
push edx
mov dword ptr [esp + 024h], 0
fstp dword ptr [esp + 02Ch]
mov dword ptr [esi + 0B4h], 042700000h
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
je short loc_518181
lea eax, [ecx + 030h]
jmp short loc_518184
loc_518181:
add eax, 4
loc_518184:
fld dword ptr [edi]
fadd dword ptr [eax]
fstp dword ptr [edi]
fld dword ptr [eax + 4]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [eax + 8]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
mov eax, dword ptr [esi + 021Ch]
mov ecx, dword ptr [eax + 0590h]
cmp ecx, 5
jne short loc_5181be
fld dword ptr [esi + 01A4h]
fadd dword ptr ds:[unk_858b8c]
jmp near ptr loc_5182e2
loc_5181be:
cmp ecx, 9
jne near ptr loc_5182e8
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
je near ptr loc_5182e8
push 1
push 4
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
push ecx
mov ecx, dword ptr [eax + 0460h]
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov eax, dword ptr [esi + 021Ch]
push edx
add eax, 044h
push eax
lea ecx, [esp + 068h]
push ecx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [esp + 028h]
call near ptr _vectorOpPlus
fld dword ptr [esp + 02Ch]
fadd dword ptr ds:[unk_8cc7b4]
lea edx, [esi + 01B4h]
push edx
lea eax, [esi + 0190h]
push eax
fstp dword ptr [esi + 01A4h]
lea ecx, [esp + 044h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr ds:[unk_8ccd0c]
add esp, 0Ch
push edx
lea ecx, [esp + 040h]
call near ptr CVector__Scale_1
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 058h]
push edi
push ecx
call near ptr CVector__Add
lea edx, [esp + 048h]
push edx
lea eax, [esp + 058h]
push edi
push eax
call near ptr CVector__Sub
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 08Ch]
push edx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 03Ch
test al, al
jne short loc_5182e8
mov eax, dword ptr [esi + 021Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_5182bd
lea eax, [ecx + 030h]
jmp short loc_5182c0
loc_5182bd:
add eax, 4
loc_5182c0:
mov edx, dword ptr [eax]
fld dword ptr [esp + 02Ch]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
fadd dword ptr ds:[unk_8cc7b4]
fadd dword ptr ds:[unk_8631ec]
loc_5182e2:
fstp dword ptr [esi + 01A4h]
loc_5182e8:
mov ecx, dword ptr [esi + 021Ch]
call near ptr _ZNK8CVehicle12IsUpsideDownEv
fld dword ptr ds:[unk_b7004c]
test al, al
je short loc_51832a
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jp short loc_51831e
fld dword ptr ds:[unk_b7004c]
fadd dword ptr ds:[unk_858b10]
fstp dword ptr ds:[unk_b7004c]
jmp short loc_518355
loc_51831e:
mov dword ptr ds:[unk_b7004c], 03F000000h
jmp short loc_518355
loc_51832a:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_51834b
fld dword ptr ds:[unk_b7004c]
fsub dword ptr ds:[unk_858b10]
fstp dword ptr ds:[unk_b7004c]
jmp short loc_518355
loc_51834b:
mov dword ptr ds:[unk_b7004c], 0
loc_518355:
fld dword ptr ds:[unk_b7004c]
add ebp, 010h
fadd dword ptr [esi + 01A4h]
lea ebx, [esi + 0190h]
mov ecx, ebx
fstp dword ptr [esi + 01A4h]
mov edx, dword ptr [ebp]
mov dword ptr [ecx], edx
mov eax, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], eax
mov edx, dword ptr [ebp + 8]
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 074h]
add eax, 020h
mov edx, dword ptr [eax]
lea ebp, [esi + 01B4h]
mov ecx, ebp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
push ebp
lea ecx, [esp + 064h]
push ebx
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 03Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 030h]
mov dword ptr [esp + 038h], edx
call near ptr _ZN7CVector9NormaliseEv
push ebx
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 068h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, ebp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov ecx, ebp
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esi + 01A4h]
mov eax, dword ptr [esi + 01A0h]
push 0
push 1
lea ecx, [esp + 01Ch]
push ecx
mov ecx, dword ptr [edi]
push edx
push eax
push ecx
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
pop edi
je near ptr loc_5184f1
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858c24]
fcomp dword ptr [esi + 01A4h]
fnstsw ax
test ah, 041h
jne near ptr loc_5184f1
fld dword ptr ds:[unk_b7c510]
push 2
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
jne short loc_5184bb
fdivr dword ptr ds:[unk_8cc7a8]
mov edx, dword ptr ds:[a5]
push edx
fld dword ptr ds:[unk_b7c510]
fmul st(0), st(1)
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
fmul st(0), st(1)
push eax
call near ptr __ftol2
fmul dword ptr ds:[unk_b7c508]
jmp short loc_5184e0
loc_5184bb:
mov eax, dword ptr ds:[a5]
fstp st(0)
fld dword ptr ds:[unk_b7c510]
push eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
push eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c508]
loc_5184e0:
push eax
call near ptr __ftol2
mov ecx, offset TheCamera
push eax
call near ptr _ZN7CCamera13SetMotionBlurEiiiii
loc_5184f1:
mov byte ptr [esi + 0Ah], 0
pop ebx
loc_5184f6:
pop esi
pop ebp
add esp, 05Ch
ret 010h
db 090h,090h
.text ends
end
