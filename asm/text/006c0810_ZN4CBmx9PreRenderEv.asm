.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CQuaternion3SetEP5RwV3df:near
extern _ZN5CBike19CalculateLeanMatrixEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CMatrix10SetRotateXEf:near
extern _ZN7CMatrix12SetTranslateEfff:near
extern _ZN7CMatrix6AttachEP11RwMatrixTagb:near
extern _ZN7CMatrix6UpdateEv:near
extern _ZN7CMatrix7RotateYEf:near
extern _ZN7CMatrix8SetUnityEv:near
extern _ZN7CMatrix9SetRotateEfff:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CShadows21StoreShadowForVehicleEP8CVehicle12VEH_SHD_TYPE:near
extern _ZN8CVehicle20ProcessWheelRotationE11tWheelStateRK7CVectorS3_f:near
extern _ZN8CVehicle23AddSingleWheelParticlesE11tWheelStatejffP9CColPointP7CVectorfijPbj:near
extern _ZN8CVehicle9PreRenderEv:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _ZNK11CQuaternion3GetEP11RwMatrixTag:near
extern _ZNK7CMatrix8UpdateRWEv:near
extern _ZmlRK7CMatrixS1_:near
extern __CIasin:near
extern _eh_handler_6c0810:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern sub_411a80:near
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_858c98:byte
extern unk_858cec:byte
extern unk_858f34:byte
extern unk_8595ec:byte
extern unk_8714bc:byte
extern unk_8714c0:byte
extern unk_c1c83c:byte
public _ZN4CBmx9PreRenderEv
public loc_6c088f
public loc_6c0895
public loc_6c08ca
public loc_6c090f
public loc_6c0915
public loc_6c094a
public loc_6c0962
public loc_6c097c
public loc_6c09a3
public loc_6c09d6
public loc_6c0a06
public loc_6c0a15
public loc_6c0a1a
public loc_6c0a93
public loc_6c0aa1
public loc_6c0ac4
public loc_6c0b10
public loc_6c0bd1
public loc_6c0c07
public loc_6c0c0d
public loc_6c0ca1
public loc_6c0ccb
public loc_6c0d01
public loc_6c0d07
public loc_6c0da1
public loc_6c0f4b
public loc_6c0f89
public loc_6c0f92
public loc_6c0fa6
public loc_6c103c
public loc_6c10ae
public loc_6c10dc
public loc_6c10ec
public loc_6c1160
public loc_6c118e
public loc_6c119e
public loc_6c123d
public loc_6c12f2
public loc_6c1361
public loc_6c13d0
public loc_6c143f
.text segment byte public use32 'CODE'
_ZN4CBmx9PreRenderEv:
push -1
push offset _eh_handler_6c0810
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0174h
push ebx
push ebp
push esi
push edi
mov esi, ecx
call near ptr _ZN8CVehicle9PreRenderEv
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
mov ebp, dword ptr [eax + 02Ch]
mov dword ptr [esp + 088h], eax
test byte ptr [esi + 042Bh], 1
mov dword ptr [esp + 020h], ebp
je near ptr loc_6c0962
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 0D0h]
fld dword ptr [esi + 0770h]
fdiv dword ptr [esi + 0780h]
fsubr dword ptr ds:[fOne]
fld dword ptr [esi + 0714h]
fcomp dword ptr [esi + 0710h]
fnstsw ax
test ah, 5
jp short loc_6c088f
fld dword ptr [esi + 0714h]
jmp short loc_6c0895
loc_6c088f:
fld dword ptr [esi + 0710h]
loc_6c0895:
fsub st(0), st(1)
mov ecx, dword ptr [ebp + 010h]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fdivp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [ecx + 8]
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6c08ca
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 0770h]
fsubp st(1), st(0)
loc_6c08ca:
fsub dword ptr [esi + 0760h]
fmul dword ptr ds:[unk_858f34]
fadd dword ptr [esi + 0760h]
fstp dword ptr [esi + 0760h]
fld dword ptr [esi + 0778h]
fdiv dword ptr [esi + 0788h]
fsubr dword ptr ds:[fOne]
fld dword ptr [esi + 071Ch]
fcomp dword ptr [esi + 0718h]
fnstsw ax
test ah, 5
jp short loc_6c090f
fld dword ptr [esi + 071Ch]
jmp short loc_6c0915
loc_6c090f:
fld dword ptr [esi + 0718h]
loc_6c0915:
fsub st(0), st(1)
mov edx, dword ptr [ebp + 010h]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fdivp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [edx + 048h]
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6c094a
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 0778h]
fsubp st(1), st(0)
loc_6c094a:
fsub dword ptr [esi + 0764h]
fmul dword ptr ds:[unk_858f34]
fadd dword ptr [esi + 0764h]
fstp dword ptr [esi + 0764h]
loc_6c0962:
mov al, byte ptr [esi + 036h]
shr al, 3
cmp al, 3
je short loc_6c097c
test al, al
je short loc_6c097c
cmp al, 1
je short loc_6c097c
cmp al, 2
jne near ptr loc_6c0b10
loc_6c097c:
fld dword ptr [esi + 04Ch]
xor edi, edi
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fstp dword ptr [esp + 06Ch]
loc_6c09a3:
test edi, edi
jne short loc_6c09d6
fld dword ptr [esi + 0720h]
xor ebp, ebp
fcomp dword ptr ds:[unk_8714bc]
fnstsw ax
test ah, 1
jne short loc_6c0a06
fld dword ptr [esi + 0724h]
fcomp dword ptr ds:[unk_8714bc]
fnstsw ax
test ah, 5
jp short loc_6c0a06
mov ebp, 1
jmp short loc_6c0a06
loc_6c09d6:
fld dword ptr [esi + 072Ch]
mov ebp, 3
fcomp dword ptr ds:[unk_8714bc]
fnstsw ax
test ah, 1
jne short loc_6c0a06
fld dword ptr [esi + 0728h]
fcomp dword ptr ds:[unk_8714bc]
fnstsw ax
test ah, 5
jp short loc_6c0a06
mov ebp, 2
loc_6c0a06:
xor ebx, ebx
test edi, edi
je short loc_6c0a15
cmp dword ptr [esi + 0810h], 3
jne short loc_6c0a1a
loc_6c0a15:
mov ebx, 4
loc_6c0a1a:
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esi + 0648h]
fsin
fmul dword ptr [eax + 8]
mov eax, ebp
imul eax, eax, 02Ch
fmul dword ptr ds:[unk_858c98]
fld st(0)
lea ecx, [eax + esi*1 + 0660h]
mov edx, ecx
mov eax, dword ptr [edx]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [edx + 4]
mov dword ptr [esp + 014h], eax
mov edx, dword ptr [edx + 8]
mov eax, dword ptr [esi + 014h]
mov dword ptr [esp + 018h], edx
lea edx, [esi + edi*1 + 074Ch]
fmul dword ptr [eax + 8]
fld st(1)
fmul dword ptr [eax + 4]
fxch st(2)
fmul dword ptr [eax]
mov al, byte ptr [edx]
test al, al
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fadd st(0), st(2)
fstp dword ptr [esp + 014h]
fstp st(1)
fld dword ptr [esp + 018h]
fadd st(0), st(1)
fstp dword ptr [esp + 018h]
fstp st(0)
je short loc_6c0a93
inc ebx
loc_6c0a93:
mov al, byte ptr [esi + edi*1 + 074Eh]
test al, al
je short loc_6c0aa1
add ebx, 2
loc_6c0aa1:
fld dword ptr [esi + 0648h]
mov dword ptr [esp + 01Ch], 0BF800000h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6c0ac4
mov dword ptr [esp + 01Ch], 03F800000h
loc_6c0ac4:
mov eax, dword ptr [esi + edi*4 + 0744h]
push ebx
push edx
mov edx, dword ptr [esp + 024h]
push eax
push edi
push edx
mov edx, dword ptr [esi + ebp*4 + 0720h]
lea eax, [esp + 024h]
push eax
movzx eax, byte ptr [esi + edi*1 + 065Ch]
push ecx
mov ecx, dword ptr [esp + 088h]
push ecx
mov ecx, dword ptr [esi + edi*4 + 080Ch]
push edx
push eax
push ecx
mov ecx, esi
call near ptr _ZN8CVehicle23AddSingleWheelParticlesE11tWheelStatejffP9CColPointP7CVectorfijPbj
inc edi
cmp edi, 2
jl near ptr loc_6c09a3
mov ebp, dword ptr [esp + 020h]
loc_6c0b10:
mov ecx, esi
mov byte ptr [esi + 05C8h], 0
call near ptr _ZN5CBike19CalculateLeanMatrixEv
push 1
push esi
call near ptr _ZN8CShadows21StoreShadowForVehicleEP8CVehicle12VEH_SHD_TYPE
xor ebx, ebx
mov dword ptr [esp + 06Ch], ebx
mov dword ptr [esp + 070h], ebx
fld dword ptr [esi + 0494h]
fsin
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [esi + 014h]
mov edi, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
lea ecx, [esp + 078h]
push ecx
push eax
lea edx, [esp + 0A8h]
push edx
mov dword ptr [esp + 01A0h], ebx
mov dword ptr [esp + 08Ch], ebx
fld dword ptr [esi + 0494h]
fcos
fxch st(1)
fchs
fstp dword ptr [esp + 084h]
fstp dword ptr [esp + 088h]
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov eax, dword ptr [esi + 014h]
fld dword ptr [esi + 0730h]
fcomp dword ptr ds:[fZero]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0A0h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0A4h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0A8h], eax
fnstsw ax
add esp, 014h
test ah, 041h
je short loc_6c0bd1
fld dword ptr [esi + 0734h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6c0ca1
loc_6c0bd1:
mov ecx, dword ptr [ebp + 010h]
fld dword ptr [ecx + 024h]
mov dword ptr [esp + 010h], 0
fadd dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 0720h]
fcomp dword ptr [esi + 0724h]
fnstsw ax
test ah, 5
jp short loc_6c0c07
fld dword ptr [esi + 0720h]
jmp short loc_6c0c0d
loc_6c0c07:
fld dword ptr [esi + 0724h]
loc_6c0c0d:
fmul dword ptr [esi + 0770h]
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 014h]
sub esp, 0Ch
fsubr dword ptr [ecx + 8]
mov ecx, esp
fld dword ptr [edi + 040h]
mov dword ptr [ecx], edx
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [ecx + 4], eax
lea eax, [esp + 07Ch]
push eax
fsubp st(1), st(0)
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 07Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 080h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 084h], eax
fld dword ptr [edi + 040h]
fmul dword ptr ds:[unk_858b8c]
push ecx
lea ecx, [esp + 080h]
lea edx, [esp + 09Ch]
fstp dword ptr [esp]
push ecx
push edx
push ebx
mov ecx, esi
call near ptr _ZN8CVehicle20ProcessWheelRotationE11tWheelStateRK7CVectorS3_f
fst dword ptr [esi + 0758h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 0750h]
fstp dword ptr [esi + 0750h]
loc_6c0ca1:
fld dword ptr [esi + 0738h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6c0ccb
fld dword ptr [esi + 073Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6c0da1
loc_6c0ccb:
mov ecx, dword ptr [ebp + 010h]
fld dword ptr [ecx + 064h]
mov dword ptr [esp + 010h], 0
fadd dword ptr [ecx + 044h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 0728h]
fcomp dword ptr [esi + 072Ch]
fnstsw ax
test ah, 5
jp short loc_6c0d01
fld dword ptr [esi + 0728h]
jmp short loc_6c0d07
loc_6c0d01:
fld dword ptr [esi + 072Ch]
loc_6c0d07:
fmul dword ptr [esi + 0778h]
mov edx, dword ptr [esp + 014h]
sub esp, 0Ch
mov eax, esp
fsubr dword ptr [ecx + 048h]
mov ecx, dword ptr [esp + 01Ch]
fld dword ptr [edi + 040h]
mov dword ptr [eax], ecx
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [eax + 4], edx
lea edx, [esp + 07Ch]
push edx
fsubp st(1), st(0)
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 07Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 080h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 084h], eax
fld dword ptr [edi + 044h]
fmul dword ptr ds:[unk_858b8c]
mov eax, dword ptr [esi + 0810h]
push ecx
lea ecx, [esp + 080h]
fstp dword ptr [esp]
push ecx
lea edx, [esp + 094h]
push edx
push eax
mov ecx, esi
call near ptr _ZN8CVehicle20ProcessWheelRotationE11tWheelStateRK7CVectorS3_f
fst dword ptr [esi + 075Ch]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 0754h]
fstp dword ptr [esi + 0754h]
loc_6c0da1:
mov eax, dword ptr [esi + 05A8h]
cmp eax, ebx
je near ptr loc_6c0fa6
push ebx
add eax, 010h
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov ecx, dword ptr [esp + 054h]
mov edx, dword ptr [esp + 058h]
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 0F8h], ebx
lea ecx, [esp + 0144h]
mov dword ptr [esp + 0F4h], ecx
lea ecx, [esp + 0B4h]
mov byte ptr [esp + 018Ch], 1
call near ptr _ZN7CMatrix8SetUnityEv
lea ecx, [esp + 0B4h]
call near ptr _ZNK7CMatrix8UpdateRWEv
fld dword ptr [edi + 058h]
fmul dword ptr ds:[unk_8595ec]
mov edx, dword ptr [edi + 058h]
mov dword ptr [esp + 020h], edx
lea ecx, [esp + 070h]
fsin
mov dword ptr [esp + 070h], 0
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8595ec]
fcos
fchs
fxch st(1)
fstp dword ptr [esp + 074h]
fstp dword ptr [esp + 078h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 0644h]
push ecx
fchs
lea eax, [esp + 074h]
fstp dword ptr [esp]
push eax
lea ecx, [esp + 0ACh]
call near ptr _ZN11CQuaternion3SetEP5RwV3df
mov ecx, dword ptr [esp + 0F4h]
push ecx
lea ecx, [esp + 0A8h]
call near ptr _ZNK11CQuaternion3GetEP11RwMatrixTag
lea ecx, [esp + 0B4h]
call near ptr _ZN7CMatrix6UpdateEv
lea ecx, [esp + 024h]
call near ptr _ZN7CMatrix8SetUnityEv
lea edx, [esp + 0B4h]
push edx
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 0104h]
push ecx
call near ptr _ZmlRK7CMatrixS1_
add esp, 0Ch
push eax
lea ecx, [esp + 028h]
mov byte ptr [esp + 0190h], 2
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 0FCh]
mov byte ptr [esp + 018Ch], 1
call near ptr _ZN7CMatrixD2Ev
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 010h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov eax, dword ptr [esi + 05B8h]
cmp eax, ebx
je near ptr loc_6c0f92
push ebx
add eax, 010h
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov al, byte ptr [esi + 036h]
mov ecx, dword ptr [esp + 054h]
mov edx, dword ptr [esp + 058h]
mov edi, dword ptr [esp + 05Ch]
shr al, 3
cmp al, 4
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], edi
je short loc_6c0f4b
cmp al, 5
je short loc_6c0f4b
push edi
push edx
push ecx
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix12SetTranslateEfff
jmp short loc_6c0f89
loc_6c0f4b:
lea ecx, [esp + 024h]
call near ptr _ZN7CMatrix8SetUnityEv
lea edx, [esp + 0B4h]
push edx
lea ecx, [esp + 028h]
call near ptr sub_411a80
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
loc_6c0f89:
lea ecx, [esp + 024h]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6c0f92:
lea ecx, [esp + 0B4h]
mov byte ptr [esp + 018Ch], 0
call near ptr _ZN7CMatrixD2Ev
loc_6c0fa6:
mov edi, dword ptr [esi + 05ACh]
cmp edi, ebx
je near ptr loc_6c103c
fld dword ptr [esi + 0764h]
fsub dword ptr [esi + 076Ch]
fdiv dword ptr [esi + 0798h]
fst dword ptr [esp + 020h]
call near ptr __CIasin
fmul dword ptr ds:[fMinusOne]
push ebx
add edi, 010h
push edi
fstp dword ptr [esp + 028h]
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 05Ch]
push ebx
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esp + 024h]
push ebx
mov dword ptr [esp + 01Ch], ecx
push eax
lea ecx, [esp + 030h]
mov dword ptr [esp + 024h], edx
call near ptr _ZN7CMatrix9SetRotateEfff
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 010h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6c103c:
mov ecx, dword ptr [esi + 05B0h]
add ecx, 010h
push ebx
push ecx
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 014h], eax
mov al, byte ptr ds:[unk_c1c83c]
test al, al
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 018h], ecx
je short loc_6c10ae
fld dword ptr [esi + 0760h]
mov eax, dword ptr [ebp + 010h]
fsub dword ptr [esi + 07A0h]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 024h]
fadd dword ptr [eax + 4]
fmul dword ptr ds:[unk_858b8c]
fsub dword ptr [esi + 079Ch]
fld dword ptr [esi + 0760h]
fsub dword ptr [esi + 0768h]
fmul dword ptr [esi + 07A4h]
fsubp st(1), st(0)
fstp dword ptr [esp + 014h]
loc_6c10ae:
cmp byte ptr [esi + 065Ch], 1
jne short loc_6c10dc
fld dword ptr [esi + 0750h]
mov edx, dword ptr [esi + 0750h]
fsin
push ecx
lea ecx, [esp + 028h]
fmul dword ptr ds:[unk_858b38]
fstp dword ptr [esp]
push ebx
push edx
call near ptr _ZN7CMatrix9SetRotateEfff
jmp short loc_6c10ec
loc_6c10dc:
mov eax, dword ptr [esi + 0750h]
push eax
lea ecx, [esp + 028h]
call near ptr _ZN7CMatrix10SetRotateXEf
loc_6c10ec:
fld dword ptr [esp + 054h]
lea ecx, [esp + 024h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov ecx, dword ptr [esi + 05B4h]
add ecx, 010h
push ebx
push ecx
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 014h], eax
mov al, byte ptr ds:[unk_c1c83c]
test al, al
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 018h], ecx
je short loc_6c1160
cmp dword ptr [esi + 05ACh], ebx
jne short loc_6c1160
mov edx, dword ptr [esi + 0764h]
mov dword ptr [esp + 018h], edx
loc_6c1160:
cmp byte ptr [esi + 065Dh], 1
jne short loc_6c118e
fld dword ptr [esi + 0754h]
mov eax, dword ptr [esi + 0754h]
fsin
push ecx
lea ecx, [esp + 028h]
fmul dword ptr ds:[unk_858cec]
fstp dword ptr [esp]
push ebx
push eax
call near ptr _ZN7CMatrix9SetRotateEfff
jmp short loc_6c119e
loc_6c118e:
mov ecx, dword ptr [esi + 0754h]
push ecx
lea ecx, [esp + 028h]
call near ptr _ZN7CMatrix10SetRotateXEf
loc_6c119e:
fld dword ptr [esp + 054h]
lea ecx, [esp + 024h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov eax, dword ptr [esi + 05A4h]
cmp eax, ebx
je near ptr loc_6c12f2
mov cl, byte ptr ds:[unk_c1c83c]
test cl, cl
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 06Ch], 0
jne short loc_6c123d
fld dword ptr [esi + 0760h]
fsub dword ptr [esi + 0768h]
fld dword ptr [esi + 0764h]
fsub dword ptr [esi + 076Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [esi + 0830h]
fmul st(0), st(2)
fld st(1)
fmul dword ptr [esi + 0830h]
faddp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 082Ch]
fxch st(2)
fsub st(0), st(1)
fxch st(1)
fxch st(2)
fpatan
fstp st(1)
fstp dword ptr [esp + 06Ch]
loc_6c123d:
push ebx
add eax, 010h
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
fld dword ptr [esi + 0648h]
fcos
mov edx, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 058h]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [esp + 088h]
mov dword ptr [esp + 018h], ecx
push ecx
lea ecx, [esp + 028h]
mov dword ptr [esp + 018h], eax
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [edx + 8]
fmul dword ptr ds:[unk_858c20]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esi + 0648h]
fabs
fmul dword ptr ds:[unk_8714c0]
fadd dword ptr [esp + 070h]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix10SetRotateXEf
fld dword ptr [esi + 081Ch]
push ecx
fadd dword ptr [esi + 0648h]
lea ecx, [esp + 028h]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix7RotateYEf
fld dword ptr [esp + 054h]
lea ecx, [esp + 024h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6c12f2:
mov eax, dword ptr [esi + 05BCh]
cmp eax, ebx
je short loc_6c1361
push ebx
add eax, 010h
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 05Ch]
push ebx
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esi + 0820h]
push ebx
mov dword ptr [esp + 01Ch], ecx
push eax
lea ecx, [esp + 030h]
mov dword ptr [esp + 024h], edx
call near ptr _ZN7CMatrix9SetRotateEfff
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 010h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6c1361:
mov eax, dword ptr [esi + 05C0h]
cmp eax, ebx
je short loc_6c13d0
push ebx
add eax, 010h
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov ecx, dword ptr [esp + 054h]
mov edx, dword ptr [esp + 058h]
mov eax, dword ptr [esp + 05Ch]
push ebx
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr [esi + 0824h]
push ebx
push ecx
lea ecx, [esp + 030h]
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
call near ptr _ZN7CMatrix9SetRotateEfff
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 010h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6c13d0:
mov eax, dword ptr [esi + 05C4h]
cmp eax, ebx
je short loc_6c143f
push ebx
add eax, 010h
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov edx, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 058h]
push ebx
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [esi + 0828h]
push ebx
mov dword ptr [esp + 020h], ecx
push edx
lea ecx, [esp + 030h]
mov dword ptr [esp + 020h], eax
call near ptr _ZN7CMatrix9SetRotateEfff
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 010h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6c143f:
lea ecx, [esp + 024h]
mov dword ptr [esp + 018Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov ecx, dword ptr [esp + 0184h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0180h
ret
db 090h,090h,090h,090h
.text ends
end
