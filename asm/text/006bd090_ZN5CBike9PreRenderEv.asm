.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CQuaternion3SetEP5RwV3df:near
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN5CBike19CalculateLeanMatrixEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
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
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern _ZN8CShadows21StoreShadowForVehicleEP8CVehicle12VEH_SHD_TYPE:near
extern _ZN8CVehicle15DoVehicleLightsER7CMatrixj:near
extern _ZN8CVehicle19AddExhaustParticlesEv:near
extern _ZN8CVehicle20ProcessWheelRotationE11tWheelStateRK7CVectorS3_f:near
extern _ZN8CVehicle23AddSingleWheelParticlesE11tWheelStatejffP9CColPointP7CVectorfijPbj:near
extern _ZN8CVehicle26AddDamagedVehicleParticlesEv:near
extern _ZN8CVehicle9PreRenderEv:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _ZNK11CQuaternion3GetEP11RwMatrixTag:near
extern _ZNK7CMatrix8UpdateRWEv:near
extern _ZmlRK7CMatrixS1_:near
extern __CIasin:near
extern __ftol2:near
extern _eh_handler_6bd090:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern sub_411a80:near
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_858c98:byte
extern unk_858ca8:byte
extern unk_858f34:byte
extern unk_8595ec:byte
extern unk_85c6d4:byte
extern unk_871250:byte
extern unk_871284:byte
extern unk_871290:byte
extern unk_8714ac:byte
extern unk_b7c4e4:byte
extern unk_c1c81c:byte
public _ZN5CBike9PreRenderEv
public loc_6bd10f
public loc_6bd115
public loc_6bd14a
public loc_6bd18f
public loc_6bd195
public loc_6bd1ca
public loc_6bd1e2
public loc_6bd1fc
public loc_6bd20f
public loc_6bd236
public loc_6bd269
public loc_6bd299
public loc_6bd2ac
public loc_6bd325
public loc_6bd333
public loc_6bd356
public loc_6bd39f
public loc_6bd406
public loc_6bd408
public loc_6bd4e7
public loc_6bd53b
public loc_6bd586
public loc_6bd652
public loc_6bd654
public loc_6bd719
public loc_6bd74f
public loc_6bd755
public loc_6bd7ec
public loc_6bd816
public loc_6bd84c
public loc_6bd852
public loc_6bd8ef
public loc_6bdaa8
public loc_6bdae6
public loc_6bdaef
public loc_6bdb03
public loc_6bdb99
public loc_6bdc31
public loc_6bdc41
public loc_6bdcfd
public loc_6bdd0d
public loc_6bddec
.text segment byte public use32 'CODE'
_ZN5CBike9PreRenderEv:
push -1
push offset _eh_handler_6bd090
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 019Ch
push ebx
push ebp
push esi
push edi
mov esi, ecx
call near ptr _ZN8CVehicle9PreRenderEv
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
mov ebx, dword ptr [eax + 02Ch]
mov dword ptr [esp + 0A4h], eax
test byte ptr [esi + 042Bh], 1
mov dword ptr [esp + 07Ch], ebx
je near ptr loc_6bd1e2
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
jp short loc_6bd10f
fld dword ptr [esi + 0714h]
jmp short loc_6bd115
loc_6bd10f:
fld dword ptr [esi + 0710h]
loc_6bd115:
fsub st(0), st(1)
mov ecx, dword ptr [ebx + 010h]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fdivp st(1), st(0)
fstp dword ptr [esp + 024h]
fstp st(0)
fld dword ptr [ecx + 8]
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6bd14a
fld dword ptr [esp + 024h]
fmul dword ptr [esi + 0770h]
fsubp st(1), st(0)
loc_6bd14a:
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
jp short loc_6bd18f
fld dword ptr [esi + 071Ch]
jmp short loc_6bd195
loc_6bd18f:
fld dword ptr [esi + 0718h]
loc_6bd195:
fsub st(0), st(1)
mov edx, dword ptr [ebx + 010h]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fdivp st(1), st(0)
fstp dword ptr [esp + 024h]
fstp st(0)
fld dword ptr [edx + 048h]
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6bd1ca
fld dword ptr [esp + 024h]
fmul dword ptr [esi + 0778h]
fsubp st(1), st(0)
loc_6bd1ca:
fsub dword ptr [esi + 0764h]
fmul dword ptr ds:[unk_858f34]
fadd dword ptr [esi + 0764h]
fstp dword ptr [esi + 0764h]
loc_6bd1e2:
mov al, byte ptr [esi + 036h]
shr al, 3
cmp al, 3
je short loc_6bd1fc
test al, al
je short loc_6bd1fc
cmp al, 1
je short loc_6bd1fc
cmp al, 2
jne near ptr loc_6bd39f
loc_6bd1fc:
cmp dword ptr [esi + 0810h], 2
mov byte ptr [esp + 013h], 0
jne short loc_6bd20f
mov byte ptr [esp + 013h], 1
loc_6bd20f:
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
fstp dword ptr [esp + 020h]
loc_6bd236:
test edi, edi
jne short loc_6bd269
fld dword ptr [esi + 0720h]
xor ebx, ebx
fcomp dword ptr ds:[unk_871284]
fnstsw ax
test ah, 1
jne short loc_6bd299
fld dword ptr [esi + 0724h]
fcomp dword ptr ds:[unk_871284]
fnstsw ax
test ah, 5
jp short loc_6bd299
mov ebx, 1
jmp short loc_6bd299
loc_6bd269:
fld dword ptr [esi + 072Ch]
mov ebx, 3
fcomp dword ptr ds:[unk_871284]
fnstsw ax
test ah, 1
jne short loc_6bd299
fld dword ptr [esi + 0728h]
fcomp dword ptr ds:[unk_871284]
fnstsw ax
test ah, 5
jp short loc_6bd299
mov ebx, 2
loc_6bd299:
xor ebp, ebp
test edi, edi
jne short loc_6bd2ac
mov al, byte ptr [esp + 013h]
test al, al
jne short loc_6bd2ac
mov ebp, 4
loc_6bd2ac:
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esi + 0648h]
fsin
fmul dword ptr [eax + 8]
mov eax, ebx
imul eax, eax, 02Ch
fmul dword ptr ds:[unk_858c98]
fld st(0)
lea ecx, [eax + esi*1 + 0660h]
mov edx, ecx
mov eax, dword ptr [edx]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [edx + 4]
mov dword ptr [esp + 018h], eax
mov edx, dword ptr [edx + 8]
mov eax, dword ptr [esi + 014h]
mov dword ptr [esp + 01Ch], edx
lea edx, [esi + edi*1 + 074Ch]
fmul dword ptr [eax + 8]
fld st(1)
fmul dword ptr [eax + 4]
fxch st(2)
fmul dword ptr [eax]
mov al, byte ptr [edx]
test al, al
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fadd st(0), st(2)
fstp dword ptr [esp + 018h]
fstp st(1)
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
je short loc_6bd325
inc ebp
loc_6bd325:
mov al, byte ptr [esi + edi*1 + 074Eh]
test al, al
je short loc_6bd333
add ebp, 2
loc_6bd333:
fld dword ptr [esi + 0648h]
mov dword ptr [esp + 024h], 0BF800000h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6bd356
mov dword ptr [esp + 024h], 03F800000h
loc_6bd356:
mov eax, dword ptr [esi + edi*4 + 0744h]
push ebp
push edx
mov edx, dword ptr [esp + 02Ch]
push eax
push edi
push edx
mov edx, dword ptr [esi + ebx*4 + 0720h]
lea eax, [esp + 028h]
push eax
movzx eax, byte ptr [esi + edi*1 + 065Ch]
push ecx
mov ecx, dword ptr [esp + 03Ch]
push ecx
mov ecx, dword ptr [esi + edi*4 + 080Ch]
push edx
push eax
push ecx
mov ecx, esi
call near ptr _ZN8CVehicle23AddSingleWheelParticlesE11tWheelStatejffP9CColPointP7CVectorfijPbj
inc edi
cmp edi, 2
jl near ptr loc_6bd236
mov ebx, dword ptr [esp + 07Ch]
loc_6bd39f:
mov ecx, esi
mov byte ptr [esi + 05C8h], 0
call near ptr _ZN5CBike19CalculateLeanMatrixEv
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 018h]
fmul dword ptr [esi + 04Ch]
fld dword ptr [eax + 014h]
fmul dword ptr [esi + 048h]
faddp st(1), st(0)
fld dword ptr [eax + 010h]
mov al, byte ptr [esi + 0428h]
test al, 010h
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fdiv dword ptr ds:[unk_c1c81c]
je short loc_6bd406
mov edx, dword ptr [esi + 0384h]
mov eax, dword ptr [edx + 0CCh]
test ah, 010h
jne short loc_6bd406
fcomp dword ptr ds:[unk_871250]
fnstsw ax
test ah, 5
jp short loc_6bd408
test byte ptr [esi + 042Bh], 040h
jne short loc_6bd408
mov ecx, esi
call near ptr _ZN8CVehicle19AddExhaustParticlesEv
jmp short loc_6bd408
loc_6bd406:
fstp st(0)
loc_6bd408:
mov ecx, esi
call near ptr _ZN8CVehicle26AddDamagedVehicleParticlesEv
cmp word ptr [esi + 022h], 020Bh
jne near ptr loc_6bd652
mov al, byte ptr [esi + 042Dh]
test al, al
jns near ptr loc_6bd652
test byte ptr [esi + 0428h], 010h
je near ptr loc_6bd652
test dword ptr [esi + 040h], 020000000h
jne near ptr loc_6bd652
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fld dword ptr ds:[unk_b7c4e4]
fmul dword ptr ds:[unk_8714ac]
and eax, 01FFh
or bl, 0FFh
cmp eax, 0100h
mov dword ptr [esp + 070h], 03E8F5C29h
mov dword ptr [esp + 074h], 03F19999Ah
mov dword ptr [esp + 078h], 03E99999Ah
mov dword ptr [esp + 0B4h], 0BE8F5C29h
mov dword ptr [esp + 0B8h], 03F19999Ah
mov dword ptr [esp + 0BCh], 03E99999Ah
push 1
jae short loc_6bd4e7
xor ebp, ebp
push ebp
push 041F00000h
push ebp
push 03FC00000h
push ebp
push ebp
push ebp
push ebp
push ebp
push ebp
push ebp
push 042200000h
push 03ECCCCCDh
mov byte ptr [esp + 04Bh], al
sub bl, al
lea eax, [esp + 0ECh]
push eax
push 0FFh
push ebp
push ebp
call near ptr __ftol2
lea ecx, [esi + 015h]
push eax
push esi
push ecx
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 054h
jmp short loc_6bd53b
loc_6bd4e7:
push 0
push 041F00000h
push 0
push 03FC00000h
push 0
push 0
push 0
push 0
push 0
push 0
push 0
push 042200000h
push 03ECCCCCDh
lea edx, [esp + 0A8h]
neg al
push edx
mov byte ptr [esp + 04Fh], al
sub bl, al
push 0FFh
call near ptr __ftol2
push eax
push 0
push 0
lea eax, [esi + 016h]
push esi
push eax
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 054h
xor ebp, ebp
loc_6bd53b:
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
fld dword ptr [eax + 028h]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 014h], 0
fld dword ptr [eax + 024h]
mov dword ptr [esp + 018h], 0
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 01Ch], 0
lea ecx, [eax + 030h]
fstp dword ptr [esp + 024h]
fld dword ptr [eax + 020h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 098h]
jne short loc_6bd586
lea ecx, [esi + 4]
loc_6bd586:
fld dword ptr [eax + 018h]
movzx edx, byte ptr [esp + 013h]
fadd dword ptr [ecx + 8]
push ebp
fld dword ptr [eax + 014h]
push 1
fadd dword ptr [ecx + 4]
push ebp
fstp dword ptr [esp + 02Ch]
fld dword ptr [ecx]
movzx ecx, bl
fadd dword ptr [eax + 010h]
push ecx
fstp dword ptr [esp + 09Ch]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
mov dword ptr [esp + 030h], ecx
fadd dword ptr [esp + 034h]
fld dword ptr [esp + 09Ch]
fadd dword ptr [esp + 0A8h]
fstp dword ptr [esp + 09Ch]
fstp dword ptr [esp + 0A0h]
fstp dword ptr [esp + 0A4h]
fild dword ptr [esp + 030h]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr [esp + 028h]
fmul dword ptr ds:[unk_85c6d4]
fstp dword ptr [esp]
push ebp
fild dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_85c6d4]
fstp dword ptr [esp]
push 041200000h
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 0B4h]
mov ecx, dword ptr [esp + 0B8h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0C8h]
mov dword ptr [edx + 4], ecx
push ebp
mov dword ptr [edx + 8], eax
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
mov ebx, dword ptr [esp + 0B4h]
add esp, 038h
jmp short loc_6bd654
loc_6bd652:
xor ebp, ebp
loc_6bd654:
push 4
lea ecx, [esi + 05CCh]
push ecx
mov ecx, esi
call near ptr _ZN8CVehicle15DoVehicleLightsER7CMatrixj
push 1
push esi
call near ptr _ZN8CShadows21StoreShadowForVehicleEP8CVehicle12VEH_SHD_TYPE
mov dword ptr [esp + 070h], ebp
mov dword ptr [esp + 074h], ebp
fld dword ptr [esi + 0494h]
fsin
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [esi + 014h]
mov edi, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
lea ecx, [esp + 078h]
push ecx
push eax
lea edx, [esp + 0D0h]
push edx
mov dword ptr [esp + 01C8h], ebp
mov dword ptr [esp + 08Ch], 0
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
mov dword ptr [esp + 0BCh], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0C0h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0C4h], eax
fnstsw ax
add esp, 014h
test ah, 041h
je short loc_6bd719
fld dword ptr [esi + 0734h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6bd7ec
loc_6bd719:
mov ecx, dword ptr [ebx + 010h]
fld dword ptr [ecx + 024h]
mov dword ptr [esp + 014h], 0
fadd dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 0720h]
fcomp dword ptr [esi + 0724h]
fnstsw ax
test ah, 5
jp short loc_6bd74f
fld dword ptr [esi + 0720h]
jmp short loc_6bd755
loc_6bd74f:
fld dword ptr [esi + 0724h]
loc_6bd755:
fmul dword ptr [esi + 0770h]
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 018h]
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
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 080h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 084h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 088h], eax
fld dword ptr [edi + 040h]
fmul dword ptr ds:[unk_858b8c]
push ecx
lea ecx, [esp + 084h]
lea edx, [esp + 0C4h]
fstp dword ptr [esp]
push ecx
push edx
push ebp
mov ecx, esi
call near ptr _ZN8CVehicle20ProcessWheelRotationE11tWheelStateRK7CVectorS3_f
fst dword ptr [esi + 0758h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 0750h]
fstp dword ptr [esi + 0750h]
loc_6bd7ec:
fld dword ptr [esi + 0738h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6bd816
fld dword ptr [esi + 073Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6bd8ef
loc_6bd816:
mov ecx, dword ptr [ebx + 010h]
fld dword ptr [ecx + 064h]
mov dword ptr [esp + 014h], 0
fadd dword ptr [ecx + 044h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 0728h]
fcomp dword ptr [esi + 072Ch]
fnstsw ax
test ah, 5
jp short loc_6bd84c
fld dword ptr [esi + 0728h]
jmp short loc_6bd852
loc_6bd84c:
fld dword ptr [esi + 072Ch]
loc_6bd852:
fmul dword ptr [esi + 0778h]
mov edx, dword ptr [esp + 018h]
sub esp, 0Ch
mov eax, esp
fsubr dword ptr [ecx + 048h]
mov ecx, dword ptr [esp + 020h]
fld dword ptr [edi + 040h]
mov dword ptr [eax], ecx
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [eax + 4], edx
lea edx, [esp + 07Ch]
push edx
fsubp st(1), st(0)
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 080h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 084h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 088h], eax
fld dword ptr [edi + 044h]
fmul dword ptr ds:[unk_858b8c]
mov eax, dword ptr [esi + 0810h]
push ecx
lea ecx, [esp + 084h]
fstp dword ptr [esp]
push ecx
lea edx, [esp + 0B0h]
push edx
push eax
mov ecx, esi
call near ptr _ZN8CVehicle20ProcessWheelRotationE11tWheelStateRK7CVectorS3_f
fst dword ptr [esi + 075Ch]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 0754h]
fstp dword ptr [esi + 0754h]
loc_6bd8ef:
mov eax, dword ptr [esi + 05A8h]
cmp eax, ebp
je near ptr loc_6bdb03
push ebp
add eax, 010h
push eax
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 060h]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 0120h], ebp
lea ecx, [esp + 016Ch]
mov dword ptr [esp + 011Ch], ecx
lea ecx, [esp + 0DCh]
mov byte ptr [esp + 01B4h], 1
call near ptr _ZN7CMatrix8SetUnityEv
lea ecx, [esp + 0DCh]
call near ptr _ZNK7CMatrix8UpdateRWEv
fld dword ptr [edi + 058h]
fmul dword ptr ds:[unk_8595ec]
mov edx, dword ptr [edi + 058h]
mov dword ptr [esp + 020h], edx
lea ecx, [esp + 098h]
fsin
mov dword ptr [esp + 098h], 0
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8595ec]
fcos
fchs
fxch st(1)
fstp dword ptr [esp + 09Ch]
fstp dword ptr [esp + 0A0h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 0644h]
push ecx
fchs
lea eax, [esp + 09Ch]
fstp dword ptr [esp]
push eax
lea ecx, [esp + 0D4h]
call near ptr _ZN11CQuaternion3SetEP5RwV3df
mov ecx, dword ptr [esp + 011Ch]
push ecx
lea ecx, [esp + 0D0h]
call near ptr _ZNK11CQuaternion3GetEP11RwMatrixTag
lea ecx, [esp + 0DCh]
call near ptr _ZN7CMatrix6UpdateEv
lea ecx, [esp + 028h]
call near ptr _ZN7CMatrix8SetUnityEv
lea edx, [esp + 0DCh]
push edx
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 012Ch]
push ecx
call near ptr _ZmlRK7CMatrixS1_
add esp, 0Ch
push eax
lea ecx, [esp + 02Ch]
mov byte ptr [esp + 01B8h], 2
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 0124h]
mov byte ptr [esp + 01B4h], 1
call near ptr _ZN7CMatrixD2Ev
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
lea ecx, [esp + 028h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov eax, dword ptr [esi + 05BCh]
cmp eax, ebp
je near ptr loc_6bdaef
push ebp
add eax, 010h
push eax
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov al, byte ptr [esi + 036h]
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 05Ch]
mov edi, dword ptr [esp + 060h]
shr al, 3
cmp al, 4
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], edi
je short loc_6bdaa8
cmp al, 5
je short loc_6bdaa8
push edi
push edx
push ecx
lea ecx, [esp + 034h]
call near ptr _ZN7CMatrix12SetTranslateEfff
jmp short loc_6bdae6
loc_6bdaa8:
lea ecx, [esp + 028h]
call near ptr _ZN7CMatrix8SetUnityEv
lea edx, [esp + 0DCh]
push edx
lea ecx, [esp + 02Ch]
call near ptr sub_411a80
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
loc_6bdae6:
lea ecx, [esp + 028h]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6bdaef:
lea ecx, [esp + 0DCh]
mov byte ptr [esp + 01B4h], 0
call near ptr _ZN7CMatrixD2Ev
loc_6bdb03:
mov edi, dword ptr [esi + 05ACh]
cmp edi, ebp
je near ptr loc_6bdb99
fld dword ptr [esi + 0764h]
fsub dword ptr [esi + 076Ch]
fdiv dword ptr [esi + 0798h]
fst dword ptr [esp + 020h]
call near ptr __CIasin
fmul dword ptr ds:[fMinusOne]
push ebp
add edi, 010h
push edi
fstp dword ptr [esp + 028h]
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 060h]
push ebp
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [esp + 024h]
push ebp
mov dword ptr [esp + 020h], ecx
push eax
lea ecx, [esp + 034h]
mov dword ptr [esp + 028h], edx
call near ptr _ZN7CMatrix9SetRotateEfff
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
lea ecx, [esp + 028h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6bdb99:
mov ecx, dword ptr [esi + 05B0h]
add ecx, 010h
push ebp
push ecx
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
fld dword ptr [esi + 0760h]
fsub dword ptr [esi + 07A0h]
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 060h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [ebx + 010h]
mov dword ptr [esp + 01Ch], ecx
fstp dword ptr [esp + 01Ch]
fld dword ptr [eax + 024h]
mov dword ptr [esp + 014h], edx
fadd dword ptr [eax + 4]
mov al, byte ptr [esi + 065Ch]
cmp al, 1
fmul dword ptr ds:[unk_858b8c]
fsub dword ptr [esi + 079Ch]
fld dword ptr [esi + 0760h]
fsub dword ptr [esi + 0768h]
fmul dword ptr [esi + 07A4h]
fsubp st(1), st(0)
fstp dword ptr [esp + 018h]
jne short loc_6bdc31
fld dword ptr [esi + 0750h]
mov edx, dword ptr [esi + 0750h]
fsin
push ecx
lea ecx, [esp + 02Ch]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp]
push ebp
push edx
call near ptr _ZN7CMatrix9SetRotateEfff
jmp short loc_6bdc41
loc_6bdc31:
mov eax, dword ptr [esi + 0750h]
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix10SetRotateXEf
loc_6bdc41:
fld dword ptr [esp + 058h]
lea ecx, [esp + 028h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov ecx, dword ptr [esi + 05B8h]
add ecx, 010h
push ebp
push ecx
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 060h], ecx
lea ecx, [esp + 028h]
mov dword ptr [esp + 058h], edx
mov dword ptr [esp + 05Ch], eax
call near ptr _ZNK7CMatrix8UpdateRWEv
mov edx, dword ptr [esi + 05B4h]
push ebp
add edx, 010h
push edx
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov eax, dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 014h], eax
cmp byte ptr [esi + 065Dh], 1
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
jne short loc_6bdcfd
fld dword ptr [esi + 0754h]
mov eax, dword ptr [esi + 0754h]
fsin
push ecx
lea ecx, [esp + 02Ch]
fmul dword ptr ds:[unk_858ca8]
fstp dword ptr [esp]
push ebp
push eax
call near ptr _ZN7CMatrix9SetRotateEfff
jmp short loc_6bdd0d
loc_6bdcfd:
mov ecx, dword ptr [esi + 0754h]
push ecx
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix10SetRotateXEf
loc_6bdd0d:
fld dword ptr [esp + 058h]
lea ecx, [esp + 028h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov eax, dword ptr [esi + 05A4h]
cmp eax, ebp
je near ptr loc_6bddec
push ebp
add eax, 010h
push eax
lea ecx, [esp + 030h]
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
fld dword ptr [esi + 0648h]
fcos
mov edx, dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 060h]
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [esp + 01Ch], ecx
push ecx
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 01Ch], eax
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [edx + 8]
fmul dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [esi + 0648h]
fabs
fmul dword ptr ds:[unk_871290]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix10SetRotateXEf
mov eax, dword ptr [esi + 0648h]
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrix7RotateYEf
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 014h]
lea ecx, [esp + 028h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
call near ptr _ZNK7CMatrix8UpdateRWEv
loc_6bddec:
lea ecx, [esp + 028h]
mov dword ptr [esp + 01B4h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov ecx, dword ptr [esp + 01ACh]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 01A8h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
