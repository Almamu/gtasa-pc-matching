.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable10SetHeadingEf:near
extern CPedDamageResponseCalculator__dtor:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern _CSurfaceData__isSoftland:near
extern _CSurfaceData__isSteepSl:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE:byte
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _ZNK16CPedIntelligence13GetTaskUseGunEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _eh_handler_5e2530:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_surfaceInfos:byte
extern sub_40fc80:near
extern sub_4185c0:near
extern sub_4da030:near
extern sub_543490:near
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858c58:byte
extern unk_858cdc:byte
extern unk_858ce8:byte
extern unk_858f10:byte
extern unk_858f9c:byte
extern unk_86c290:byte
extern unk_86c294:byte
extern unk_86c298:byte
extern unk_86c29c:byte
extern unk_86c2a0:byte
extern unk_86c310:byte
extern unk_86c314:byte
extern unk_86c318:byte
extern unk_86c320:byte
extern unk_86c324:byte
extern unk_86c328:byte
extern unk_86c32c:byte
extern unk_86c330:byte
extern unk_8d21e4:byte
extern unk_968e20:byte
extern unk_968e4c:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b6f32c:byte
extern unk_b6f330:byte
public _ZN4CPed22ProcessEntityCollisionEP7CEntityP9CColPoint
public loc_5e25e6
public loc_5e266b
public loc_5e267e
public loc_5e2684
public loc_5e2691
public loc_5e26b2
public loc_5e26ee
public loc_5e2720
public loc_5e276b
public loc_5e2794
public loc_5e27b2
public loc_5e27cb
public loc_5e27ec
public loc_5e27f1
public loc_5e280b
public loc_5e28db
public loc_5e28fa
public loc_5e290f
public loc_5e2923
public loc_5e2938
public loc_5e294d
public loc_5e2961
public loc_5e2980
public loc_5e2994
public loc_5e299a
public loc_5e29a9
public loc_5e2a13
public loc_5e2a5b
public loc_5e2a7c
public loc_5e2a98
public loc_5e2a9b
public loc_5e2b08
public loc_5e2b11
public loc_5e2b32
public loc_5e2b4c
public loc_5e2b8f
public loc_5e2b9c
public loc_5e2bf8
public loc_5e2c71
public loc_5e2c79
public loc_5e2c9f
public loc_5e2cc6
public loc_5e2d06
public loc_5e2d44
public loc_5e2d99
public loc_5e2dd9
public loc_5e2dec
public loc_5e2e43
public loc_5e2e47
public loc_5e2e62
public loc_5e2e87
public loc_5e2eae
public loc_5e2ef7
public loc_5e2f23
public loc_5e2fb9
public loc_5e3079
public loc_5e3082
public loc_5e3099
public loc_5e30ea
public loc_5e3104
public loc_5e3138
public loc_5e3179
public loc_5e319c
public loc_5e31bf
public loc_5e31c6
public loc_5e31f1
public loc_5e3242
public loc_5e3250
public loc_5e326b
public loc_5e327f
public loc_5e328f
public loc_5e32a1
public loc_5e32a7
public loc_5e32c0
public loc_5e32f0
public loc_5e330b
public loc_5e333f
public loc_5e3366
public loc_5e338a
public loc_5e3391
public loc_5e33ae
public loc_5e33d7
public loc_5e3413
public loc_5e343e
public loc_5e3476
public loc_5e34b1
public loc_5e34b3
public loc_5e34ec
public loc_5e34f6
public loc_5e3564
public loc_5e3567
public loc_5e35b4
public loc_5e35cd
public loc_5e35e8
public loc_5e3605
public loc_5e360c
public loc_5e360f
.text segment byte public use32 'CODE'
_ZN4CPed22ProcessEntityCollisionEP7CEntityP9CColPoint:
push -1
push offset _eh_handler_5e2530
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0F0h
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push ebp
fmul dword ptr ds:[unk_86c330]
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 050h], 03F800000h
mov dword ptr [esp + 054h], 03F800000h
mov ebp, dword ptr [eax + 014h]
mov eax, dword ptr [esi + 0474h]
test ah, ah
push edi
mov edi, dword ptr [ebp + 02Ch]
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 044h], 0
mov dword ptr [esp + 048h], 03F800000h
mov byte ptr [esp + 0Fh], 0
mov byte ptr [esp + 0Eh], 0
mov dword ptr [esp + 010h], 03F70A3D7h
mov dword ptr [esp + 038h], ebp
mov dword ptr [esp + 050h], edi
mov dword ptr [esp + 04Ch], 0C47A4000h
jns near ptr loc_5e267e
test byte ptr [esi + 01Ch], 1
je near ptr loc_5e2684
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_5e25e6
cmp eax, 1
jne near ptr loc_5e266b
loc_5e25e6:
movzx ecx, byte ptr ds:[unk_b6f081]
imul ecx, ecx, 0238h
cmp word ptr [ecx + unk_b6f1a8], 035h
jne short loc_5e266b
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
test eax, eax
je short loc_5e266b
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov ecx, dword ptr [eax + 030h]
test ecx, ecx
je short loc_5e266b
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov eax, dword ptr [eax + 030h]
mov edx, dword ptr [eax + 018h]
shr edx, 1
test dl, 1
je short loc_5e266b
mov ecx, esi
call near ptr _ZNK10CPlaceable10GetHeadingEv
fstp dword ptr [esp + 04Ch]
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
push ecx
mov ecx, esi
fld dword ptr [eax + unk_b6f330]
fld dword ptr [eax + unk_b6f32c]
fchs
fxch st(1)
fpatan
fstp dword ptr [esp]
call near ptr _ZN10CPlaceable10SetHeadingEf
loc_5e266b:
mov edi, dword ptr ds:[unk_968e4c]
mov ebp, offset unk_968e20
mov dword ptr [esp + 038h], ebp
mov dword ptr [esp + 050h], edi
loc_5e267e:
test byte ptr [esi + 01Ch], 1
jne short loc_5e2691
loc_5e2684:
test byte ptr [esi + 042h], 1
jne short loc_5e2691
xor eax, eax
jmp near ptr loc_5e360f
loc_5e2691:
push ebx
mov ebx, dword ptr [esp + 0110h]
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 2
jne short loc_5e26b2
cmp dword ptr [ebx + 0590h], 5
jne short loc_5e26b2
mov byte ptr [esp + 013h], 1
loc_5e26b2:
mov eax, dword ptr [esi + 040h]
test eax, 019000h
mov edx, 0100h
jne near ptr loc_5e27b2
mov eax, dword ptr [esi + 0FCh]
test eax, eax
jne near ptr loc_5e27b2
cmp cl, 3
je near ptr loc_5e27b2
mov eax, dword ptr [esi + 01Ch]
mov ecx, eax
shr ecx, 1
test cl, 1
jne short loc_5e26ee
or eax, 2
mov dword ptr [esi + 01Ch], eax
loc_5e26ee:
mov eax, dword ptr [edi + 010h]
mov dword ptr [eax + 8], 0
mov ecx, dword ptr [edi + 010h]
mov dword ptr [ecx + 018h], 0BF800000h
mov eax, dword ptr [esi + 046Ch]
shr eax, 1
test al, 1
mov byte ptr [esp + 012h], 1
je short loc_5e2720
mov eax, dword ptr [edi + 010h]
fld dword ptr [esp + 018h]
fadd dword ptr [eax + 018h]
fstp dword ptr [eax + 018h]
loc_5e2720:
mov eax, dword ptr [edi + 8]
fld dword ptr [eax + 034h]
mov ecx, dword ptr [esi + 0478h]
db 085h,0CAh ; test edx, ecx
fadd dword ptr [eax + 030h]
fstp dword ptr [esp + 014h]
je short loc_5e276b
fld dword ptr [eax + 8]
mov ecx, dword ptr [edi + 010h]
fsub dword ptr [eax + 0Ch]
mov eax, dword ptr [esp + 014h]
mov dword ptr [ecx + 028h], eax
mov eax, dword ptr [edi + 010h]
fadd dword ptr ds:[fOne]
fld dword ptr [eax + 028h]
fsub st(0), st(1)
fstp dword ptr [eax + 028h]
mov ecx, dword ptr [edi + 010h]
mov eax, dword ptr [esp + 014h]
mov dword ptr [ecx + 038h], eax
mov eax, dword ptr [edi + 010h]
fadd dword ptr [eax + 038h]
fstp dword ptr [eax + 038h]
loc_5e276b:
test dword ptr [esi + 0478h], edx
mov ecx, dword ptr [edi + 010h]
je short loc_5e2794
mov byte ptr [edi + 6], 2
mov edx, dword ptr [ecx + 038h]
mov dword ptr [ebp + 024h], edx
mov eax, dword ptr [edi + 010h]
mov ecx, dword ptr [eax + 038h]
mov dword ptr [ebp + 014h], ecx
mov edx, dword ptr [edi + 010h]
mov eax, dword ptr [edx + 018h]
mov dword ptr [ebp + 8], eax
jmp short loc_5e27cb
loc_5e2794:
mov byte ptr [edi + 6], 1
fld dword ptr [ecx + 018h]
fabs
mov dword ptr [ebp + 014h], 03F733333h
fstp dword ptr [ebp + 024h]
mov edx, dword ptr [edi + 010h]
mov eax, dword ptr [edx + 018h]
mov dword ptr [ebp + 8], eax
jmp short loc_5e27cb
loc_5e27b2:
mov byte ptr [edi + 6], 0
mov dword ptr [ebp + 024h], 03F800000h
mov dword ptr [ebp + 014h], 03F733333h
mov dword ptr [ebp + 8], 0BF800000h
loc_5e27cb:
mov ecx, dword ptr [esi + 01Ch]
shr ecx, 4
test cl, 1
mov byte ptr [esp + 020h], 0
je short loc_5e27f1
mov dl, byte ptr [ebx + 036h]
and dl, 7
cmp dl, 1
je short loc_5e27ec
test byte ptr [ebx + 040h], 4
je short loc_5e27f1
loc_5e27ec:
mov byte ptr [esp + 020h], 1
loc_5e27f1:
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_5e280b
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebx + 014h]
push eax
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5e280b:
mov ecx, dword ptr [esp + 020h]
mov edi, dword ptr [ebx + 014h]
mov ebp, dword ptr [esi + 014h]
push ecx
mov ecx, dword ptr [esp + 0118h]
lea edx, [esp + 05Ch]
push edx
lea eax, [esp + 06Ch]
push eax
push ecx
mov ecx, ebx
call near ptr _ZN7CEntity11GetColModelEv
mov edx, dword ptr [esp + 04Ch]
push eax
push edi
push edx
push ebp
call near ptr sub_4185c0
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [esi + 014h]
mov eax, dword ptr [eax + 038h]
mov dword ptr [esp + 080h], eax
mov al, byte ptr [esp + 032h]
add esp, 020h
test al, al
je near ptr loc_5e31c6
mov eax, dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 054h]
mov byte ptr [ecx + 6], 0
mov dword ptr [eax + 024h], 03F800000h
mov dword ptr [eax + 8], 0BF800000h
mov dword ptr [eax + 014h], 03F733333h
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_5e3138
mov al, byte ptr [esi + 046Ch]
and al, 1
mov byte ptr [esp + 043h], al
je short loc_5e28db
fld dword ptr [esp + 06Ch]
mov ecx, dword ptr [esi + 014h]
fadd dword ptr ds:[fOne]
fcomp dword ptr [ecx + 038h]
fnstsw ax
test ah, 041h
je short loc_5e28db
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_5e2d06
fld dword ptr [esp + 06Ch]
fadd dword ptr ds:[unk_858b3c]
fcomp dword ptr [ecx + 038h]
fnstsw ax
test ah, 041h
jne near ptr loc_5e2d06
loc_5e28db:
mov eax, dword ptr [esp + 01Ch]
xor edi, edi
cmp eax, 4
mov byte ptr [esp + 012h], 0
jl short loc_5e2961
mov ecx, dword ptr [esp + 0114h]
mov edx, 3
add ecx, 044h
loc_5e28fa:
fld dword ptr [ecx - 02Ch]
fcomp dword ptr ds:[unk_86c32c]
fnstsw ax
test ah, 5
jp short loc_5e290f
mov byte ptr [esp + 012h], 1
loc_5e290f:
fld dword ptr [ecx]
fcomp dword ptr ds:[unk_86c32c]
fnstsw ax
test ah, 5
jp short loc_5e2923
mov byte ptr [esp + 012h], 1
loc_5e2923:
fld dword ptr [ecx + 02Ch]
fcomp dword ptr ds:[unk_86c32c]
fnstsw ax
test ah, 5
jp short loc_5e2938
mov byte ptr [esp + 012h], 1
loc_5e2938:
fld dword ptr [ecx + 058h]
fcomp dword ptr ds:[unk_86c32c]
fnstsw ax
test ah, 5
jp short loc_5e294d
mov byte ptr [esp + 012h], 1
loc_5e294d:
mov eax, dword ptr [esp + 01Ch]
add edx, 4
add edi, 4
add ecx, 0B0h
cmp edx, eax
jl short loc_5e28fa
loc_5e2961:
cmp edi, eax
jge short loc_5e299a
mov ecx, dword ptr [esp + 0114h]
mov edx, edi
imul edx, edx, 02Ch
lea edx, [edx + ecx*1 + 018h]
mov ecx, eax
sub ecx, edi
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5e2980:
fld dword ptr [edx]
fcomp dword ptr ds:[unk_86c32c]
fnstsw ax
test ah, 5
jp short loc_5e2994
mov byte ptr [esp + 012h], 1
loc_5e2994:
add edx, 02Ch
dec ecx
jne short loc_5e2980
loc_5e299a:
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_5e29a9
cmp eax, 1
jne short loc_5e2a13
loc_5e29a9:
movzx eax, byte ptr [esp + 089h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8d21e4]
mov edx, eax
and edx, 0Fh
mov dword ptr [esp + 018h], edx
shr eax, 4
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858f10]
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858f10]
fld dword ptr ds:[_ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul st(0), st(3)
fxch st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fmul st(0), st(3)
fld dword ptr ds:[fOne]
fsub st(0), st(4)
fmul dword ptr [esi + 012Ch]
faddp st(1), st(0)
fstp dword ptr [esi + 012Ch]
fstp st(0)
jmp short loc_5e2a5b
loc_5e2a13:
movzx eax, byte ptr [esp + 089h]
mov ecx, eax
and ecx, 0Fh
mov dword ptr [esp + 018h], ecx
shr eax, 4
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858f10]
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858f10]
fld dword ptr ds:[_ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul st(0), st(3)
fxch st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fstp dword ptr [esi + 012Ch]
loc_5e2a5b:
mov al, byte ptr [esp + 043h]
fstp st(0)
test al, al
fstp st(0)
jne near ptr loc_5e2b32
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 2
je short loc_5e2a7c
cmp al, 4
jne near ptr loc_5e2b32
loc_5e2a7c:
lea edi, [esi + 0568h]
push edi
mov ecx, ebx
mov dword ptr [edi], ebx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_5e2a98
add eax, 030h
jmp short loc_5e2a9b
loc_5e2a98:
lea eax, [ebx + 4]
loc_5e2a9b:
fld dword ptr [esp + 06Ch]
lea edx, [esi + 056Ch]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 068h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 064h]
fsub dword ptr [eax]
mov dword ptr [esi + 0584h], ebx
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [edx + 8], eax
lea eax, [esi + 0584h]
push eax
mov ecx, ebx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 2
jne short loc_5e2b08
cmp dword ptr [ebx + 0590h], 5
jne short loc_5e2b08
mov eax, dword ptr [esi + 0470h]
or eax, 2
jmp short loc_5e2b11
loc_5e2b08:
mov eax, dword ptr [esi + 0470h]
and eax, 0FFFFFFFDh
loc_5e2b11:
mov dword ptr [esi + 0470h], eax
mov dl, byte ptr [ebx + 036h]
and dl, 7
cmp dl, 2
jne short loc_5e2b4c
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 012Ch]
mov dword ptr [esi + 012Ch], ecx
jmp short loc_5e2b4c
loc_5e2b32:
lea eax, [esi + 0584h]
push eax
mov ecx, ebx
mov dword ptr [eax], ebx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
and dword ptr [esi + 0470h], 0FFFFFF7Dh
loc_5e2b4c:
mov eax, dword ptr [esi + 0478h]
test ah, 1
je short loc_5e2b9c
fld dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_5e2b9c
fld dword ptr [esp + 098h]
fcomp dword ptr [esi + 0588h]
fnstsw ax
test ah, 5
jp short loc_5e2b9c
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 1
jbe short loc_5e2b8f
cmp al, 5
jae short loc_5e2b8f
test byte ptr [ebx + 040h], 8
je short loc_5e2b9c
loc_5e2b8f:
mov edx, dword ptr [esp + 098h]
mov dword ptr [esi + 0588h], edx
loc_5e2b9c:
mov ecx, dword ptr [esi + 0470h]
shr ecx, 015h
and ecx, 1
je short loc_5e2bf8
fld dword ptr [esp + 06Ch]
mov eax, dword ptr [esi + 014h]
fadd dword ptr ds:[fOne]
fcomp dword ptr [eax + 038h]
fnstsw ax
test ah, 5
jnp short loc_5e2bf8
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 1
jne near ptr loc_5e2c9f
fld dword ptr [esp + 078h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 074h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5e2c9f
loc_5e2bf8:
mov al, byte ptr [esp + 012h]
test al, al
jne near ptr loc_5e2c9f
fld dword ptr [esi + 0588h]
fcomp dword ptr ds:[unk_86c328]
fld dword ptr [esp + 06Ch]
fnstsw ax
test ah, 5
jp short loc_5e2c79
fadd dword ptr [esp + 014h]
fadd dword ptr ds:[fOne]
fcomp dword ptr [esi + 0588h]
fld dword ptr [esp + 06Ch]
fadd dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_5e2c71
fld dword ptr [esi + 0588h]
mov eax, dword ptr [esp + 07Ch]
fsub dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 074h]
mov edx, dword ptr [esp + 078h]
mov dword ptr [esp + 04Ch], eax
fst dword ptr [esp + 018h]
mov dword ptr [esp + 044h], ecx
fcomp st(1)
mov dword ptr [esp + 048h], edx
fnstsw ax
test ah, 5
jp short loc_5e2c71
fstp st(0)
fld dword ptr [esp + 018h]
loc_5e2c71:
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_5e2cc6
loc_5e2c79:
fadd dword ptr ds:[fOne]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
mov eax, dword ptr [esi + 0470h]
test eax, 0200000h
je short loc_5e2cc6
and eax, 0FFDFFFFFh
mov dword ptr [esi + 0470h], eax
jmp short loc_5e2cc6
loc_5e2c9f:
test ecx, ecx
je short loc_5e2cc6
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 2
je short loc_5e2cc6
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 07Ch]
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], eax
mov dword ptr [esp + 04Ch], ecx
loc_5e2cc6:
mov ecx, dword ptr [esp + 074h]
mov al, byte ptr [esp + 087h]
lea edx, [esi + 0578h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 078h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 07Ch]
mov dword ptr [edx + 8], ecx
movzx edx, al
push edx
mov ecx, offset g_surfaceInfos
mov byte ptr [esi + 0BAh], al
call near ptr _CSurfaceData__isSteepSl
test al, al
je short loc_5e2d06
or dword ptr [esi + 0470h], 020h
loc_5e2d06:
mov eax, dword ptr ds:[unk_86c290]
mov ecx, dword ptr ds:[unk_86c294]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr [esi + 0530h]
mov edi, 1
cmp eax, edi
mov dword ptr [esp + 018h], ecx
jne short loc_5e2d44
fld dword ptr ds:[unk_86c290]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[unk_86c294]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 018h]
loc_5e2d44:
mov edx, dword ptr [esi + 018h]
push 078h
push edx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov edx, eax
lea eax, [esi + 044h]
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
mov al, byte ptr [ebx + 036h]
and al, 7
add esp, 8
cmp al, 1
mov dword ptr [esp + 02Ch], ecx
jbe short loc_5e2d99
cmp al, 5
jae short loc_5e2d99
fld dword ptr [esp + 028h]
fsub dword ptr [ebx + 044h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [ebx + 048h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [ebx + 04Ch]
fstp dword ptr [esp + 030h]
loc_5e2d99:
mov ecx, dword ptr [esi + 046Ch]
shr ecx, 1
and cl, 1
jne near ptr loc_5e2fb9
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 014h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_5e2dd9
test dword ptr [esi + 0470h], 08000000h
je short loc_5e2dec
loc_5e2dd9:
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp near ptr loc_5e2fb9
loc_5e2dec:
cmp dword ptr [esi + 0128h], ebx
je near ptr loc_5e2fb9
cmp dword ptr [esi + 058Ch], ebx
je near ptr loc_5e2fb9
mov ecx, dword ptr ds:[unk_86c294]
movzx edx, byte ptr [esp + 087h]
mov dword ptr [esp + 020h], ecx
push edx
mov ecx, offset g_surfaceInfos
mov dword ptr [esp + 01Ch], 03E800000h
call near ptr _CSurfaceData__isSoftland
test al, al
je short loc_5e2e43
fld dword ptr ds:[unk_86c324]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 020h]
jmp short loc_5e2e47
loc_5e2e43:
fld dword ptr [esp + 018h]
loc_5e2e47:
fsubr dword ptr [esp + 014h]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5e2e62
fstp st(0)
fld dword ptr ds:[fZero]
loc_5e2e62:
fmul dword ptr ds:[unk_86c298]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 030h]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5e2e87
fstp st(0)
fld dword ptr ds:[fZero]
loc_5e2e87:
fmul dword ptr ds:[unk_86c29c]
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[unk_86c2a0]
fnstsw ax
test ah, 5
jp short loc_5e2eae
mov dword ptr [esp + 014h], 043FA0000h
loc_5e2eae:
fld dword ptr [esp + 028h]
mov byte ptr [esp + 018h], 2
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5e2ef7
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jnp short loc_5e2ef7
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5e2ef7
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jp short loc_5e2f23
loc_5e2ef7:
fld dword ptr [esp + 02Ch]
lea eax, [esp + 020h]
fmul dword ptr ds:[fMinusOne]
push eax
fld dword ptr [esp + 02Ch]
mov ecx, esi
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
mov byte ptr [esp + 018h], al
loc_5e2f23:
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 0
push 0
push ecx
push 3
push 036h
push edx
push ebx
lea ecx, [esp + 0D8h]
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push esi
lea ecx, [esp + 0C0h]
mov dword ptr [esp + 010Ch], 0
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je near ptr loc_5e3082
mov eax, dword ptr [esp + 014h]
push 0
push 3
push 036h
push eax
push ebx
lea ecx, [esp + 03Ch]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
push edi
lea ecx, [esp + 0F8h]
push ecx
push esi
lea ecx, [esp + 034h]
mov byte ptr [esp + 0114h], 1
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 0C0h]
push edx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
mov byte ptr [esp + 0108h], 0
jmp near ptr loc_5e3079
loc_5e2fb9:
test cl, cl
jne near ptr loc_5e3099
test edx, edx
je near ptr loc_5e3099
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_86c320]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 041h
jne near ptr loc_5e3099
cmp dword ptr [esi + 058Ch], ebx
je near ptr loc_5e3099
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 0
push 0
push 2
push 3
push 036h
push eax
push ebx
lea ecx, [esp + 0D8h]
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push esi
lea ecx, [esp + 0C0h]
mov dword ptr [esp + 010Ch], 2
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_5e3082
push 0
push 3
push 036h
push 041700000h
push ebx
lea ecx, [esp + 03Ch]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
push edi
lea ecx, [esp + 0F8h]
push ecx
push esi
lea ecx, [esp + 034h]
mov byte ptr [esp + 0114h], 3
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 0C0h]
push edx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
mov byte ptr [esp + 0108h], 2
loc_5e3079:
lea ecx, [esp + 028h]
call near ptr CPedDamageResponseCalculator__dtor
loc_5e3082:
lea ecx, [esp + 0BCh]
mov dword ptr [esp + 0108h], 0FFFFFFFFh
call near ptr _ZN12CEventDamageD2Ev
loc_5e3099:
mov eax, dword ptr [esi + 046Ch]
fld dword ptr [esp + 060h]
fadd dword ptr ds:[unk_858b1c]
or eax, edi
mov dword ptr [esi + 046Ch], eax
mov eax, dword ptr [esi + 014h]
mov dword ptr [esi + 04Ch], 0
fcomp dword ptr [eax + 038h]
fnstsw ax
test ah, 5
jp near ptr loc_5e31c6
mov ecx, dword ptr [esp + 054h]
mov al, byte ptr [ecx + 6]
test al, al
jne near ptr loc_5e31c6
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_5e30ea
cmp eax, edi
jne near ptr loc_5e31c6
loc_5e30ea:
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_5e3104
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebx + 014h]
push edx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5e3104:
mov eax, dword ptr [esp + 0114h]
mov edi, dword ptr [ebx + 014h]
mov ebp, dword ptr [esi + 014h]
push 0
push 0
push 0
push eax
mov ecx, ebx
call near ptr _ZN7CEntity11GetColModelEv
mov ecx, dword ptr [esp + 04Ch]
push eax
push edi
push ecx
push ebp
call near ptr sub_4185c0
add esp, 020h
mov dword ptr [esp + 01Ch], eax
jmp near ptr loc_5e31c6
loc_5e3138:
mov eax, dword ptr [esi + 0478h]
test ah, 1
je short loc_5e31bf
fld dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_5e31bf
fld dword ptr [esp + 098h]
fcomp dword ptr [esi + 0588h]
fnstsw ax
test ah, 5
jp short loc_5e31bf
mov ecx, ebx
call near ptr sub_4da030
test al, al
je short loc_5e3179
test byte ptr [ebx + 040h], 8
je short loc_5e31bf
loc_5e3179:
test byte ptr [esi + 046Ch], 1
mov edx, dword ptr [esp + 098h]
mov dword ptr [esi + 0588h], edx
je short loc_5e31bf
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_5e319c
lea eax, [esi + 4]
loc_5e319c:
fld dword ptr [esp + 014h]
fadd dword ptr [eax + 8]
fcomp dword ptr [esp + 098h]
fnstsw ax
test ah, 041h
jne short loc_5e31bf
fld dword ptr [esp + 098h]
fsub dword ptr [esp + 014h]
fstp dword ptr [ecx + 038h]
loc_5e31bf:
and dword ptr [esi + 0470h], 0FFFFFFFDh
loc_5e31c6:
mov eax, dword ptr [esp + 01Ch]
test eax, eax
mov dword ptr [esp + 03Ch], 0
jle near ptr loc_5e3366
mov edi, dword ptr [esp + 0114h]
dec eax
lea ecx, [edi + 010h]
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 014h], edi
mov dword ptr [esp + 020h], ecx
loc_5e31f1:
mov eax, dword ptr [esi + 0474h]
test ah, ah
jns near ptr loc_5e330b
test byte ptr [esi + 01Ch], 1
je near ptr loc_5e330b
cmp byte ptr [edi + 021h], 2
jbe near ptr loc_5e330b
mov edi, dword ptr [esp + 0110h]
mov bl, byte ptr [edi + 036h]
mov cl, 1
and bl, 7
cmp bl, 3
mov dl, cl
mov byte ptr [esp + 013h], cl
jne short loc_5e3250
test dword ptr [edi + 0474h], 0100000h
mov byte ptr [esp + 013h], 0
je short loc_5e3242
xor cl, cl
jmp short loc_5e3250
loc_5e3242:
test dword ptr [edi + 046Ch], 04000000h
je short loc_5e3250
xor dl, dl
loc_5e3250:
mov edi, dword ptr [esp + 014h]
mov bl, byte ptr [edi + 021h]
cmp bl, 6
jne short loc_5e326b
test cl, cl
je short loc_5e326b
test dl, dl
je short loc_5e326b
or eax, 010000h
jmp short loc_5e32a1
loc_5e326b:
cmp bl, 5
jne short loc_5e327f
test cl, cl
je short loc_5e327f
test dl, dl
je short loc_5e327f
or eax, 020000h
jmp short loc_5e32a1
loc_5e327f:
cmp bl, 8
jne short loc_5e328f
test cl, cl
je short loc_5e328f
or eax, 040000h
jmp short loc_5e32a1
loc_5e328f:
cmp bl, 4
jne short loc_5e32a7
mov cl, byte ptr [esp + 013h]
test cl, cl
je short loc_5e32a7
or eax, 080000h
loc_5e32a1:
mov dword ptr [esi + 0474h], eax
loc_5e32a7:
mov ebx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 03Ch]
cmp eax, ebx
jge short loc_5e32f0
mov ecx, dword ptr [esp + 014h]
mov edi, ebx
sub edi, eax
jmp short loc_5e32c0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5e32c0:
lea ebp, [ecx + 02Ch]
push ebp
call near ptr sub_40fc80
dec edi
mov ecx, ebp
jne short loc_5e32c0
mov edi, dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 020h]
mov eax, 02Ch
dec edi
sub edx, eax
sub ecx, eax
mov dword ptr [esp + 03Ch], edi
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 020h], ecx
loc_5e32f0:
mov ecx, dword ptr [esp + 01Ch]
mov edi, dword ptr [esp + 014h]
dec ecx
dec ebx
mov dword ptr [esp + 018h], ebx
mov ebx, dword ptr [esp + 0110h]
mov dword ptr [esp + 01Ch], ecx
jmp short loc_5e333f
loc_5e330b:
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 2
jne short loc_5e333f
cmp dword ptr [ebx + 0594h], 6
jne short loc_5e333f
test byte ptr [ebx + 040h], 4
je short loc_5e333f
fld dword ptr [edi + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5e333f
mov dword ptr [edi + 018h], 0
call near ptr _ZN7CVector9NormaliseEv
loc_5e333f:
mov eax, dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 01Ch]
inc eax
add edi, 02Ch
add ecx, 02Ch
cmp eax, edx
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 014h], edi
mov dword ptr [esp + 020h], ecx
jl near ptr loc_5e31f1
loc_5e3366:
fld dword ptr [esp + 050h]
fcomp qword ptr ds:[unk_86c318]
fnstsw ax
test ah, 041h
jne short loc_5e3391
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_5e338a
mov edx, dword ptr [esp + 050h]
push edx
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_5e3391
loc_5e338a:
mov eax, dword ptr [esp + 050h]
mov dword ptr [esi + 010h], eax
loc_5e3391:
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 1
je short loc_5e33ae
mov eax, dword ptr [ebx + 01Ch]
test al, 4
jne short loc_5e33ae
test eax, 040000h
je near ptr loc_5e34f6
loc_5e33ae:
mov edx, dword ptr [esi + 046Ch]
shr edx, 1
test dl, 1
je near ptr loc_5e34f6
mov eax, dword ptr [esp + 01Ch]
test eax, eax
jle near ptr loc_5e34f6
mov edi, dword ptr [esp + 0114h]
add edi, 010h
mov ebp, eax
loc_5e33d7:
mov eax, edi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[unk_86c314]
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
fnstsw ax
test ah, 5
jp short loc_5e3476
cmp byte ptr [edi + 011h], 2
jne short loc_5e3476
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_5e3413
cmp eax, 1
jne short loc_5e3476
loc_5e3413:
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcom dword ptr ds:[unk_858cdc]
fnstsw ax
test ah, 5
jp short loc_5e343e
fstp st(0)
fld dword ptr ds:[unk_858cdc]
loc_5e343e:
fdivr dword ptr ds:[fMinusOne]
mov eax, dword ptr [esi + 014h]
fld st(0)
fmul dword ptr [esi + 044h]
fstp dword ptr [esp + 028h]
fmul dword ptr [esi + 048h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 038h]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [eax + 038h]
mov eax, dword ptr [esi + 0470h]
or eax, 0200020h
mov dword ptr [esi + 0470h], eax
jmp short loc_5e34b3
loc_5e3476:
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_5e34b1
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 02Ch]
loc_5e34b1:
fstp st(0)
loc_5e34b3:
lea ecx, [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 02Ch]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 4], eax
movzx eax, byte ptr [edi + 013h]
mov dword ptr [ecx + 8], edx
push eax
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isSteepSl
test al, al
je short loc_5e34ec
or dword ptr [esi + 0470h], 020h
loc_5e34ec:
add edi, 02Ch
dec ebp
jne near ptr loc_5e33d7
loc_5e34f6:
fld dword ptr [esp + 04Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_5e35b4
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 0114h]
imul ecx, ecx, 02Ch
mov eax, dword ptr [esp + 044h]
lea ebp, [ecx + edx*1]
mov ecx, dword ptr [esp + 048h]
lea edi, [ebp + 010h]
mov dword ptr [ebp + 014h], ecx
mov ecx, edi
mov dword ptr [edi], eax
mov dword ptr [ebp + 018h], 0
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
fld dword ptr [edi]
fmul dword ptr ds:[unk_858f9c]
fld dword ptr [edi + 4]
fmul dword ptr ds:[unk_858f9c]
fld dword ptr [edi + 8]
fmul dword ptr ds:[unk_858f9c]
fstp dword ptr [esp + 030h]
je short loc_5e3564
add eax, 030h
jmp short loc_5e3567
loc_5e3564:
lea eax, [esi + 4]
loc_5e3567:
fld dword ptr [eax]
fsub st(0), st(2)
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fld dword ptr [eax + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 048h]
fstp st(0)
fstp st(0)
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 048h]
fsub dword ptr [esp + 030h]
mov dword ptr [ebp], edx
mov dword ptr [ebp + 4], eax
fstp dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [ebp + 8], ecx
mov ecx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esi + 0470h]
inc ecx
or eax, 020h
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esi + 0470h], eax
loc_5e35b4:
mov edi, dword ptr [esp + 01Ch]
test edi, edi
jg short loc_5e35cd
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_5e360c
loc_5e35cd:
push ebx
mov ecx, esi
call near ptr sub_543490
mov dl, byte ptr [ebx + 036h]
and dl, 7
cmp dl, 1
je short loc_5e35e8
push esi
mov ecx, ebx
call near ptr sub_543490
loc_5e35e8:
test edi, edi
jle short loc_5e360c
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 1
je short loc_5e3605
mov ebx, dword ptr [ebx + 01Ch]
test bl, 4
jne short loc_5e3605
test ebx, 040000h
je short loc_5e360c
loc_5e3605:
or dword ptr [esi + 01Ch], 01000h
loc_5e360c:
mov eax, edi
pop ebx
loc_5e360f:
mov ecx, dword ptr [esp + 0FCh]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 0FCh
ret 8
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
