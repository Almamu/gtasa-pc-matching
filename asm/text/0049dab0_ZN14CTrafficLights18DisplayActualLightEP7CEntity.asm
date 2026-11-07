.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_TRAFFICLIGHTS:byte
extern MI_TRAFFICLIGHTS_MIAMI:byte
extern _ZN14CTrafficLights20LightForCars2_VisualEv:near
extern _ZN14CTrafficLights20LightForCars1_VisualEv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CShinyTexts11RegisterOneE7CVectorS0_S0_S0_ffffffffhhhhf:near
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN13CBrightLights11RegisterOneE7CVectorS0_S0_S0_hhhh:near
extern _ZN14CBaseModelInfo11Get2dEffectEi:near
extern _ZN14CTrafficLights34FindOrientationForTrafficLightTypeEP7CEntity:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern MI_TRAFFICLIGHTS_3:byte
extern MI_TRAFFICLIGHTS_4:byte
extern MI_TRAFFICLIGHTS_5:byte
extern MI_TRAFFICLIGHTS_GAY:byte
extern gpShadowExplosionTex:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern sub_49d4d0:near
extern unk_858b8c:byte
extern unk_858ca8:byte
extern unk_85a5c4:byte
extern unk_85a5c8:byte
extern unk_85a5cc:byte
extern unk_8a6214:byte
extern unk_8a6218:byte
extern unk_8a621c:byte
extern unk_a9ad94:byte
extern unk_a9adb0:byte
extern unk_a9adb4:byte
extern unk_a9adb8:byte
extern unk_a9adbc:byte
extern unk_a9adc0:byte
extern unk_a9adc4:byte
extern unk_a9adc8:byte
extern unk_a9adcc:byte
extern unk_a9add0:byte
extern unk_a9add4:byte
extern unk_a9add8:byte
extern unk_a9addc:byte
extern unk_a9ade0:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
extern unk_b6f9b4:byte
extern unk_b7c4e0:byte
extern unk_b7c4e4:byte
extern unk_b7c4f8:byte
extern unk_c812a8:byte
public _ZN14CTrafficLights18DisplayActualLightEP7CEntity
public loc_49dae3
public loc_49db41
public loc_49db49
public loc_49db6d
public loc_49db79
public loc_49dba2
public loc_49dbdd
public loc_49dc09
public loc_49dc10
public loc_49dc3f
public loc_49dc8a
public loc_49dc8c
public loc_49dca0
public loc_49dca2
public loc_49dd86
public loc_49dda0
public loc_49de1d
public loc_49de2c
public loc_49de95
public loc_49de9c
public loc_49deac
public loc_49deb3
public loc_49dec0
public loc_49df4f
public loc_49e018
public loc_49e078
public loc_49e0a2
public loc_49e0e1
public loc_49e11f
public loc_49e149
public loc_49e179
public loc_49e1cd
public loc_49e1d9
public loc_49e1f3
public loc_49e1fc
public loc_49e25e
public loc_49e290
public loc_49e2c2
public loc_49e2f4
public loc_49e3e3
public loc_49e3f0
public loc_49e422
public loc_49e478
public loc_49e4aa
public loc_49e4dc
public loc_49e5cc
.text segment byte public use32 'CODE'
_ZN14CTrafficLights18DisplayActualLightEP7CEntity:
sub esp, 09Ch
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 0ACh]
mov eax, dword ptr [esi + 014h]
test eax, eax
push edi
mov dword ptr [esp + 028h], 1
jne short loc_49dae3
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49dae3:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[unk_85a5cc]
fnstsw ax
test ah, 5
jnp near ptr loc_49e5cc
mov eax, dword ptr [esi + 01Ch]
test ah, 2
jne near ptr loc_49e5cc
movsx eax, word ptr [esi + 022h]
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_3]
cmp eax, edx
je short loc_49db41
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_4]
cmp eax, ecx
je short loc_49db41
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_5]
cmp eax, edx
je short loc_49db41
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_GAY]
cmp eax, ecx
je short loc_49db41
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_MIAMI]
cmp eax, edx
jne short loc_49db49
loc_49db41:
mov dword ptr [esp + 028h], 0Dh
loc_49db49:
push esi
call near ptr _ZN14CTrafficLights34FindOrientationForTrafficLightTypeEP7CEntity
fstp dword ptr [esp]
call near ptr sub_49d4d0
add esp, 4
cmp eax, 1
jne short loc_49db6d
call near ptr _ZN14CTrafficLights20LightForCars1_VisualEv
movzx eax, al
mov dword ptr [esp + 010h], eax
jmp short loc_49db79
loc_49db6d:
call near ptr _ZN14CTrafficLights20LightForCars2_VisualEv
movzx ecx, al
mov dword ptr [esp + 010h], ecx
loc_49db79:
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov dword ptr [esp + 078h], edi
jne short loc_49dba2
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49dba2:
mov eax, dword ptr [esi + 014h]
fld dword ptr ds:[unk_b6f9b0]
fmul dword ptr [eax + 014h]
add eax, 010h
fld dword ptr ds:[unk_b6f9b4]
mov byte ptr [esp + 027h], 1
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr ds:[unk_b6f9ac]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_49dbdd
mov byte ptr [esp + 027h], 0
loc_49dbdd:
movzx eax, byte ptr [edi + 0Dh]
xor ebx, ebx
test eax, eax
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
mov dword ptr [esp + 040h], 0
jle near ptr loc_49de2c
jmp short loc_49dc10
loc_49dc09:
mov edi, dword ptr [esp + 078h]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_49dc10:
push ebx
mov ecx, edi
call near ptr _ZN14CBaseModelInfo11Get2dEffectEi
mov ebp, eax
mov al, byte ptr [ebp + 0Ch]
test al, al
jne near ptr loc_49de1d
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_49dc3f
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49dc3f:
mov edx, dword ptr [esi + 014h]
push ebp
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
add esp, 0Ch
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 040h]
mov al, byte ptr [ebp + 010h]
cmp al, 0C8h
jbe short loc_49dc8a
mov dl, byte ptr [ebp + 011h]
mov cl, 064h
db 03Ah,0CAh ; cmp cl, dl
sbb edi, edi
add edi, 2
jmp short loc_49dc8c
loc_49dc8a:
xor edi, edi
loc_49dc8c:
fld dword ptr [ebp + 4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_49dca0
mov al, 1
jmp short loc_49dca2
loc_49dca0:
xor al, al
loc_49dca2:
xor al, byte ptr [esp + 027h]
je near ptr loc_49de1d
cmp edi, dword ptr [esp + 010h]
jne near ptr loc_49de1d
push 0
fld dword ptr ds:[unk_b7c4e4]
fmul dword ptr ds:[unk_858ca8]
push 0
fld dword ptr ds:[unk_b7c4e0]
movzx eax, byte ptr [edi + unk_a9ad94]
fmul dword ptr ds:[unk_85a5c8]
push 041700000h
push 0
push 03FC00000h
push 0
push 0
push 0
push 0
push 1
push 0
push 0
push 042480000h
push ecx
mov dword ptr [esp + 058h], eax
lea edx, [esp + 04Ch]
fstp dword ptr [esp]
push edx
fild dword ptr [esp + 05Ch]
push 0FFh
fmul st(0), st(1)
call near ptr __ftol2
movzx ecx, byte ptr [edi + unk_8a6218]
mov dword ptr [esp + 060h], ecx
fild dword ptr [esp + 060h]
push eax
fmul st(0), st(1)
call near ptr __ftol2
movzx edx, byte ptr [edi + unk_8a6214]
mov dword ptr [esp + 064h], edx
fild dword ptr [esp + 064h]
push eax
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
push eax
lea eax, [ebx + esi*1]
push 0
push eax
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
mov eax, dword ptr [esi + 014h]
add esp, 054h
test eax, eax
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
jne short loc_49dd86
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49dd86:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_49dda0
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49dda0:
mov cl, byte ptr [esp + 010h]
mov edx, dword ptr [esp + 02Ch]
xor eax, eax
mov al, byte ptr [esp + 028h]
add al, cl
push 0
push 0
push 0
push eax
mov eax, dword ptr [esp + 040h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [edi]
mov edx, dword ptr [edi + 4]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edi + 8]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esi + 014h]
mov dword ptr [eax + 8], ecx
add edx, 020h
mov ecx, dword ptr [edx]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 048h]
mov dword ptr [eax + 8], edx
mov edx, dword ptr [esp + 04Ch]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN13CBrightLights11RegisterOneE7CVectorS0_S0_S0_hhhh
add esp, 040h
loc_49de1d:
mov eax, dword ptr [esp + 044h]
inc ebx
cmp ebx, eax
jl near ptr loc_49dc09
test eax, eax
loc_49de2c:
je near ptr loc_49e018
fild dword ptr [esp + 044h]
mov edi, dword ptr [esp + 010h]
cmp edi, 3
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 03Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 040h]
fmul st(0), st(1)
fstp dword ptr [esp + 040h]
fstp st(0)
jae near ptr loc_49e018
fld dword ptr ds:[unk_c812a8]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne near ptr loc_49df4f
mov al, byte ptr [edi + unk_a9ad94]
mov ecx, 032h
db 03Ah,0C1h ; cmp al, cl
jae short loc_49de95
mov dword ptr [esp + 044h], ecx
jmp short loc_49de9c
loc_49de95:
movzx edx, al
mov dword ptr [esp + 044h], edx
loc_49de9c:
mov al, byte ptr [edi + unk_8a6218]
db 03Ah,0C1h ; cmp al, cl
jae short loc_49deac
mov dword ptr [esp + 010h], ecx
jmp short loc_49deb3
loc_49deac:
movzx eax, al
mov dword ptr [esp + 010h], eax
loc_49deb3:
mov al, byte ptr [edi + unk_8a6214]
db 03Ah,0C1h ; cmp al, cl
jb short loc_49dec0
movzx ecx, al
loc_49dec0:
fild dword ptr [esp + 044h]
push 0
push 1
push 1
fmul dword ptr ds:[unk_8a621c]
sub esp, 0Ch
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 02Ch], 0
fstp dword ptr [esp + 8]
mov eax, dword ptr [esp + 02Ch]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 030h], 0
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 034h], 0
fmul dword ptr ds:[unk_8a621c]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 040h]
fmul dword ptr ds:[unk_8a621c]
fstp dword ptr [esp]
push 041600000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 060h]
mov eax, dword ptr [esp + 064h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 074h]
mov dword ptr [ecx + 4], eax
push 0
mov dword ptr [ecx + 8], edx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
loc_49df4f:
fld dword ptr ds:[unk_c812a8]
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 041h
jne near ptr loc_49e018
movzx eax, byte ptr [edi + unk_a9ad94]
mov dword ptr [esp + 020h], eax
push 0
push 0
fild dword ptr [esp + 028h]
push 042200000h
push 03F800000h
push 041400000h
fmul dword ptr ds:[unk_b7c4f8]
fmul dword ptr ds:[unk_c812a8]
fmul dword ptr ds:[unk_85a5c4]
call near ptr __ftol2
movzx ecx, byte ptr [edi + unk_8a6218]
mov dword ptr [esp + 034h], ecx
fild dword ptr [esp + 034h]
push eax
fmul dword ptr ds:[unk_b7c4f8]
fmul dword ptr ds:[unk_c812a8]
fmul dword ptr ds:[unk_85a5c4]
call near ptr __ftol2
movzx edx, byte ptr [edi + unk_8a6214]
mov dword ptr [esp + 038h], edx
fild dword ptr [esp + 038h]
push eax
fmul dword ptr ds:[unk_b7c4f8]
fmul dword ptr ds:[unk_c812a8]
fmul dword ptr ds:[unk_85a5c4]
call near ptr __ftol2
mov ecx, dword ptr ds:[gpShadowExplosionTex]
push eax
push 080h
push 0C1000000h
push 0
push 0
push 041000000h
lea eax, [esp + 06Ch]
push eax
push ecx
push 2
push esi
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
add esp, 044h
loc_49e018:
movsx eax, word ptr [esi + 022h]
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_4]
cmp eax, edx
je near ptr loc_49e179
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_GAY]
cmp eax, ecx
je near ptr loc_49e179
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_5]
cmp eax, edx
jne near ptr loc_49e0e1
mov eax, dword ptr ds:[unk_a9ade0]
test al, 1
jne short loc_49e078
or eax, 1
mov dword ptr ds:[unk_a9ade0], eax
mov dword ptr ds:[unk_a9add4], 0BD343958h
mov dword ptr ds:[unk_a9add8], 0BE85A1CBh
mov dword ptr ds:[unk_a9addc], 03FC7CED9h
loc_49e078:
test al, 2
jne short loc_49e0a2
or eax, 2
mov dword ptr ds:[unk_a9ade0], eax
mov dword ptr ds:[unk_a9adc8], 03E6353F8h
mov dword ptr ds:[unk_a9adcc], 0BE85A1CBh
mov dword ptr ds:[unk_a9add0], 03FEEF9DBh
loc_49e0a2:
mov eax, dword ptr ds:[unk_a9add4]
mov ecx, dword ptr ds:[unk_a9add8]
mov edx, dword ptr ds:[unk_a9addc]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr ds:[unk_a9adc8]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr ds:[unk_a9adcc]
mov dword ptr [esp + 034h], edx
mov edx, dword ptr ds:[unk_a9add0]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
jmp near ptr loc_49e1d9
loc_49e0e1:
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS]
cmp eax, ecx
jne near ptr loc_49e5cc
mov eax, dword ptr ds:[unk_a9ade0]
test al, 4
jne short loc_49e11f
or eax, 4
mov dword ptr ds:[unk_a9ade0], eax
mov dword ptr ds:[unk_a9adbc], 0402B126Fh
mov dword ptr ds:[unk_a9adc0], 03FA18937h
mov dword ptr ds:[unk_a9adc4], 0BF09FBE7h
loc_49e11f:
test al, 8
jne short loc_49e149
or eax, 8
mov dword ptr ds:[unk_a9ade0], eax
mov dword ptr ds:[unk_a9adb0], 0402B126Fh
mov dword ptr ds:[unk_a9adb4], 03F36872Bh
mov dword ptr ds:[unk_a9adb8], 0BE020C4Ah
loc_49e149:
mov edx, dword ptr ds:[unk_a9adbc]
mov eax, dword ptr ds:[unk_a9adc0]
mov ecx, dword ptr ds:[unk_a9adc4]
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr ds:[unk_a9adb0]
mov dword ptr [esp + 030h], eax
mov eax, dword ptr ds:[unk_a9adb4]
mov dword ptr [esp + 034h], ecx
mov ecx, dword ptr ds:[unk_a9adb8]
jmp short loc_49e1cd
loc_49e179:
mov dword ptr [esp + 014h], 0BE10624Eh
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 0BE20C49Ch
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 03FCDB22Dh
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 048h], 03E418937h
mov edx, dword ptr [esp + 048h]
mov dword ptr [esp + 04Ch], 0BE20C49Ch
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [esp + 050h], 03FEC8B44h
mov ecx, dword ptr [esp + 050h]
loc_49e1cd:
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], ecx
loc_49e1d9:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, ecx
shr eax, 1
and eax, 03FFFh
cmp eax, 02EE0h
jae short loc_49e1f3
mov al, 2
jmp short loc_49e1fc
loc_49e1f3:
cmp eax, 03C18h
sbb al, al
inc al
loc_49e1fc:
movzx eax, al
cmp eax, 2
jne near ptr loc_49e3e3
fld dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 034h]
fadd dword ptr [esp + 02Ch]
mov dword ptr [esp + 050h], ecx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 028h]
fadd dword ptr [esp + 030h]
mov dword ptr [esp + 048h], edx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_49e25e
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e25e:
mov edi, dword ptr [esi + 014h]
test edi, edi
mov eax, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 06Ch], eax
mov dword ptr [esp + 070h], ecx
mov dword ptr [esp + 074h], edx
jne short loc_49e290
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e290:
mov ebx, dword ptr [esi + 014h]
test ebx, ebx
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 058h], edx
mov dword ptr [esp + 05Ch], eax
jne short loc_49e2c2
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e2c2:
mov ebp, dword ptr [esi + 014h]
test ebp, ebp
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 060h], edx
mov dword ptr [esp + 064h], eax
mov dword ptr [esp + 068h], ecx
jne short loc_49e2f4
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e2f4:
mov esi, dword ptr [esi + 014h]
lea eax, [esp + 048h]
push eax
lea ecx, [esp + 080h]
push edi
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
lea edx, [esp + 078h]
push edx
mov edi, eax
lea eax, [esp + 0A4h]
push ebx
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
lea ecx, [esp + 06Ch]
push ecx
lea edx, [esp + 0A4h]
push ebp
push edx
mov ebx, eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ebp, eax
lea eax, [esp + 084h]
push eax
lea ecx, [esp + 0C8h]
push esi
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 030h
push 042700000h
push 0
push 0
push 0FFh
mov ecx, dword ptr [edi]
push 1
push 03F800000h
push 0
push 03F800000h
push 03F000000h
push 0
push 0
push 0
push 03F000000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [edi + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [edi + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [ebx]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [ebx + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [ebx + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [ebp]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [ebp + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [ebp + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN11CShinyTexts11RegisterOneE7CVectorS0_S0_S0_ffffffffhhhhf
add esp, 064h
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_49e3e3:
test eax, eax
je short loc_49e3f0
test ch, 1
je near ptr loc_49e5cc
loc_49e3f0:
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 068h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esp + 060h], ecx
mov dword ptr [esp + 064h], edx
jne short loc_49e422
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e422:
fld dword ptr [esp + 014h]
mov edi, dword ptr [esi + 014h]
test edi, edi
fadd dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 05Ch], ecx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 028h]
fadd dword ptr [esp + 030h]
mov dword ptr [esp + 054h], edx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 058h], eax
jne short loc_49e478
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e478:
mov ebx, dword ptr [esi + 014h]
test ebx, ebx
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 06Ch], eax
mov dword ptr [esp + 070h], ecx
mov dword ptr [esp + 074h], edx
jne short loc_49e4aa
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e4aa:
mov ebp, dword ptr [esi + 014h]
test ebp, ebp
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], eax
jne short loc_49e4dc
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_49e4dc:
mov esi, dword ptr [esi + 014h]
lea edx, [esp + 060h]
push edx
lea eax, [esp + 0A4h]
push edi
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
lea ecx, [esp + 060h]
push ecx
lea edx, [esp + 098h]
push ebx
push edx
mov edi, eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ebx, eax
lea eax, [esp + 084h]
push eax
lea ecx, [esp + 0B0h]
push ebp
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
lea edx, [esp + 06Ch]
push edx
mov ebp, eax
lea eax, [esp + 0A4h]
push esi
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 030h
push 042700000h
push 0FFh
push 0FFh
push 0FFh
mov edx, dword ptr [edi]
push 1
push 03F800000h
push 03F000000h
push 03F800000h
push 03F800000h
push 0
push 03F000000h
push 0
push 03F800000h
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [edi + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [ebx]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [ebx + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebx + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [ebp]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr _ZN11CShinyTexts11RegisterOneE7CVectorS0_S0_S0_ffffffffhhhhf
add esp, 064h
loc_49e5cc:
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
