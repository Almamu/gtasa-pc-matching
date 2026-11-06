.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CPedDamageResponseCalculator__dtor:near
extern TheCamera:byte
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN13CLocalisation5BloodEv:near
extern _ZN13CPedModelInfo25AnimatePedColModelSkinnedEP7RpClump:near
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN4Fx_c8AddBloodER7CVectorS1_if:near
extern _ZN4Fx_c9AddSparksER7CVectorS1_fiS0_hff:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZN7CCamera18GetGameCamPositionEv:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CEntity13GetIsOnScreenEv:near
extern _ZN7CVector15NormaliseAndMagEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZN9CPhysical18ApplySoftCollisionEP7CEntityR9CColPointRf:near
extern _ZN9CPhysical21SetDamagedPieceRecordEfP7CEntityR9CColPointf:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _eh_handler_6daf00:near
extern fMinusOne:byte
extern fZero:byte
extern g_fx:byte
extern random:near
extern sub_4185c0:near
extern sub_44e480:near
extern sub_506eb0:near
extern unk_858b48:byte
extern unk_858c58:byte
extern unk_858cc8:byte
extern unk_858f9c:byte
extern unk_858fc8:byte
extern unk_858fcc:byte
extern unk_865030:byte
extern unk_8714a8:byte
extern unk_871d9c:byte
extern unk_871da0:byte
extern unk_871da4:byte
extern unk_871da8:byte
extern unk_871dac:byte
extern unk_871db0:byte
extern unk_871db4:byte
extern unk_871db8:byte
extern unk_8d34ec:byte
extern unk_8d34f0:byte
extern unk_8d34f4:byte
extern unk_b9acd0:byte
extern unk_b9ace0:byte
extern unk_b9ace4:byte
extern unk_b9ace8:byte
extern unk_c1cc1c:byte
public _ZN8CVehicle18BladeColSectorListER8CPtrListR9CColModelR7CMatrixsf
public loc_6daf5d
public loc_6daf87
public loc_6dafd1
public loc_6daffd
public loc_6db045
public loc_6db063
public loc_6db09d
public def_6DAF56
public loc_6db129
public loc_6db130
public loc_6db180
public loc_6db187
public loc_6db19f
public loc_6db1c1
public loc_6db214
public loc_6db220
public loc_6db223
public loc_6db2bb
public loc_6db32d
public loc_6db335
public loc_6db393
public loc_6db396
public loc_6db407
public loc_6db437
public loc_6db474
public loc_6db553
public loc_6db555
public loc_6db7b2
public loc_6db7ea
public loc_6db80d
public loc_6db826
public loc_6db872
public loc_6db985
public loc_6db9a0
public loc_6db9b0
public loc_6db9d3
public loc_6db9e0
public loc_6db9ec
public jpt_6DAF56
.text segment byte public use32 'CODE'
_ZN8CVehicle18BladeColSectorListER8CPtrListR9CColModelR7CMatrixsf:
push -1
push offset _eh_handler_6daf00
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 016Ch
mov eax, dword ptr [esp + 017Ch]
push ebx
mov ebx, dword ptr [eax]
movsx eax, word ptr [esp + 018Ch]
push ebp
push esi
add eax, 3
cmp eax, 6
push edi
mov esi, ecx
mov dword ptr [esp + 04Ch], 0
mov dword ptr [esp + 050h], 0
mov dword ptr [esp + 054h], 0
db 0Fh,087h,053h,01h,00h,00h ; ja 0x6db0a9
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6dba0c]
dd offset jpt_6DAF56
loc_6daf5d:
mov ecx, dword ptr ds:[unk_871d9c]
mov edx, dword ptr [esp + 0194h]
mov eax, dword ptr [edx]
mov dword ptr [esp + 04Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
jmp near ptr def_6DAF56
loc_6daf87:
fld dword ptr ds:[unk_871d9c]
mov eax, dword ptr [esp + 0194h]
fchs
fstp dword ptr [esp + 04Ch]
fld dword ptr [eax + 8]
fchs
fld dword ptr [eax + 4]
fchs
fld dword ptr [eax]
fchs
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 030h], edx
jmp near ptr def_6DAF56
loc_6dafd1:
mov ecx, dword ptr [esp + 0194h]
mov eax, dword ptr ds:[unk_871d9c]
add ecx, 010h
mov edx, dword ptr [ecx]
mov dword ptr [esp + 050h], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 030h], ecx
jmp near ptr def_6DAF56
loc_6daffd:
fld dword ptr ds:[unk_871d9c]
mov eax, dword ptr [esp + 0194h]
fchs
fstp dword ptr [esp + 050h]
fld dword ptr [eax + 018h]
fchs
fld dword ptr [eax + 014h]
fchs
fld dword ptr [eax + 010h]
fchs
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 028h], edx
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 030h], ecx
jmp short def_6DAF56
loc_6db045:
mov eax, dword ptr [esp + 0194h]
mov edx, dword ptr ds:[unk_871d9c]
add eax, 020h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 054h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
jmp short loc_6db09d
loc_6db063:
fld dword ptr ds:[unk_871d9c]
mov eax, dword ptr [esp + 0194h]
fchs
fstp dword ptr [esp + 054h]
fld dword ptr [eax + 028h]
fchs
fld dword ptr [eax + 024h]
fchs
fld dword ptr [eax + 020h]
fchs
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
loc_6db09d:
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
def_6DAF56:
mov edi, dword ptr [esp + 0194h]
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 0F8h]
push edi
push edx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 058h], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [esp + 019Ch]
add ecx, 018h
mov dword ptr [esp + 05Ch], edx
mov eax, dword ptr [eax + 8]
mov edx, dword ptr [ecx]
mov dword ptr [esp + 060h], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 040h], edx
lea edx, [esp + 040h]
push edx
mov dword ptr [esp + 048h], eax
lea eax, [esp + 0104h]
push edi
push eax
mov dword ptr [esp + 054h], ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 04Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 050h], edx
mov eax, dword ptr [eax + 8]
add esp, 018h
test ebx, ebx
mov dword ptr [esp + 03Ch], eax
je near ptr loc_6db9ec
jmp short loc_6db130
loc_6db129:
mov ebx, dword ptr [esp + 06Ch]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_6db130:
mov edi, dword ptr [ebx]
cmp edi, esi
mov ecx, dword ptr [ebx + 4]
mov dword ptr [esp + 06Ch], ecx
je near ptr loc_6db9e0
test byte ptr [edi + 01Ch], 1
je near ptr loc_6db9e0
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
cmp word ptr [edi + 02Ch], ax
je near ptr loc_6db9e0
mov dl, byte ptr [edi + 036h]
and dl, 7
cmp dl, 3
mov word ptr [edi + 02Ch], ax
jne short loc_6db180
movsx eax, word ptr [edi + 022h]
mov edx, dword ptr [edi + 018h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
push edx
call near ptr _ZN13CPedModelInfo25AnimatePedColModelSkinnedEP7RpClump
jmp short loc_6db187
loc_6db180:
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
loc_6db187:
mov ebp, eax
mov al, byte ptr [edi + 036h]
and al, 7
cmp al, 4
jne short loc_6db19f
cmp byte ptr [edi + 013Ch], 3
je near ptr loc_6db9e0
loc_6db19f:
test ebp, ebp
je near ptr loc_6db9e0
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_6db1c1
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_6db1c1:
mov eax, dword ptr [edi + 014h]
mov edx, dword ptr [esp + 0190h]
push 0
push 0
push 0
push offset unk_b9acd0
push ebp
push eax
mov eax, dword ptr [esp + 01ACh]
push edx
push eax
call near ptr sub_4185c0
add esp, 020h
test eax, eax
mov dword ptr [esp + 08Ch], eax
jle near ptr loc_6db9e0
mov cl, byte ptr [edi + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_6db437
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6db214
lea ecx, [edi + 4]
loc_6db214:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6db220
add eax, 030h
jmp short loc_6db223
loc_6db220:
lea eax, [esi + 4]
loc_6db223:
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 040h]
fstp dword ptr [esp + 040h]
fstp dword ptr [esp + 044h]
call near ptr sub_44e480
lea edx, [esp + 040h]
push edx
mov ecx, edi
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
mov ebp, eax
mov eax, dword ptr [edi + 0FCh]
test eax, eax
jne short loc_6db2bb
fld dword ptr [esp + 044h]
mov ecx, dword ptr [edi + 046Ch]
fmul dword ptr ds:[unk_858fc8]
and ecx, 0FFFFFFFEh
fld dword ptr [esp + 040h]
mov dword ptr [edi + 046Ch], ecx
fmul dword ptr ds:[unk_858fc8]
sub esp, 0Ch
mov eax, esp
mov dword ptr [esp + 088h], 040A00000h
fstp dword ptr [esp + 080h]
mov ecx, dword ptr [esp + 080h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
fstp dword ptr [esp + 084h]
mov edx, dword ptr [esp + 084h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, edi
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
loc_6db2bb:
push 0
push 3
push 032h
push 0447A0000h
push esi
lea ecx, [esp + 012Ch]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 0
push 0
push ebp
push 3
push 032h
push edx
push esi
lea ecx, [esp + 0148h]
mov dword ptr [esp + 01A0h], 0
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push edi
lea ecx, [esp + 0130h]
mov byte ptr [esp + 0188h], 1
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je short loc_6db32d
push 1
lea eax, [esp + 0168h]
push eax
push edi
lea ecx, [esp + 0124h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
jmp short loc_6db335
loc_6db32d:
mov byte ptr [esp + 016Eh], 1
loc_6db335:
mov eax, dword ptr [edi + 047Ch]
push 0
lea ecx, [esp + 0130h]
push ecx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
call near ptr _ZN13CLocalisation5BloodEv
test al, al
je near ptr loc_6db407
fld dword ptr [esp + 040h]
mov eax, dword ptr [edi + 014h]
test eax, eax
fmul dword ptr ds:[unk_858c58]
mov dword ptr [esp + 0108h], 03C23D70Ah
fstp dword ptr [esp + 0100h]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858c58]
fstp dword ptr [esp + 0104h]
je short loc_6db393
add eax, 030h
jmp short loc_6db396
loc_6db393:
lea eax, [edi + 4]
loc_6db396:
mov edx, dword ptr [eax]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858f9c]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], ecx
fadd dword ptr [esp + 01Ch]
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 024h], edx
mov ecx, edi
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858f9c]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fadd dword ptr ds:[unk_858cc8]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CEntity13GetIsOnScreenEv
test al, al
je short loc_6db407
mov eax, dword ptr [edi + 012Ch]
push eax
push 010h
lea ecx, [esp + 0108h]
push ecx
lea edx, [esp + 028h]
push edx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c8AddBloodER7CVectorS1_if
loc_6db407:
lea ecx, [esp + 012Ch]
mov byte ptr [esp + 0184h], 0
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 0118h]
mov dword ptr [esp + 0184h], 0FFFFFFFFh
call near ptr CPedDamageResponseCalculator__dtor
jmp near ptr loc_6db9e0
loc_6db437:
cmp word ptr [edi + 022h], 0159h
je near ptr loc_6db9e0
mov ecx, dword ptr [esi + 09Ch]
mov edx, dword ptr ds:[unk_871da4]
mov dword ptr [esp + 0CCh], ecx
xor ecx, ecx
xor bl, bl
cmp eax, ecx
mov dword ptr [esp + 068h], 0
mov dword ptr [esi + 09Ch], edx
mov dword ptr [esp + 070h], ecx
jle near ptr loc_6db9d3
loc_6db474:
imul ecx, ecx, 02Ch
lea ebp, [ecx + unk_b9acd0]
mov eax, ebp
mov edx, dword ptr [eax]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [eax + 4]
fld dword ptr [esp + 010h]
mov eax, dword ptr [eax + 8]
fsub dword ptr [esp + 034h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
fst dword ptr [esp + 010Ch]
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 038h]
fld st(0)
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 03Ch]
fst dword ptr [esp + 064h]
fld dword ptr [esp + 010Ch]
mov edx, dword ptr [esp + 064h]
fmul dword ptr [esp + 028h]
mov dword ptr [esp + 0A4h], edx
fld dword ptr [esp + 030h]
fmul st(0), st(2)
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 048h]
fstp st(0)
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 09Ch]
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 048h]
fabs
fld dword ptr ds:[unk_8d34ec]
db 0DCh,0C0h ; fadd st(0), st(0)
fld st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_6db553
fld dword ptr [esp + 0A4h]
fmul dword ptr [ecx + unk_b9ace8]
fld dword ptr [esp + 0A0h]
fmul dword ptr [ecx + unk_b9ace4]
faddp st(1), st(0)
fld dword ptr [esp + 09Ch]
fmul dword ptr [ecx + unk_b9ace0]
faddp st(1), st(0)
fabs
fmul dword ptr ds:[unk_871da0]
fxch st(1)
fcompp
fnstsw ax
test ah, 041h
je near ptr loc_6db826
jmp short loc_6db555
loc_6db553:
fstp st(0)
loc_6db555:
fld dword ptr [esp + 028h]
mov bl, 1
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 048h]
fstp dword ptr [esp + 0FCh]
fld dword ptr [esp + 010h]
fsub st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fsub st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 0FCh]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 0DCh]
mov eax, dword ptr [esp + 0DCh]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 058h], eax
fsub dword ptr [esp + 038h]
lea eax, [esp + 058h]
push eax
fstp dword ptr [esp + 0E4h]
fld dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 0E4h]
fsub dword ptr [esp + 040h]
mov dword ptr [esp + 060h], ecx
lea ecx, [esp + 050h]
push ecx
fstp dword ptr [esp + 0ECh]
mov edx, dword ptr [esp + 0ECh]
mov dword ptr [esp + 068h], edx
lea edx, [esp + 0178h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 064h], ecx
fld dword ptr [esp + 064h]
fadd dword ptr [esi + 044h]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 068h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 0F4h]
mov dword ptr [esp + 06Ch], eax
fld dword ptr [esp + 068h]
add esp, 0Ch
fadd dword ptr [esi + 048h]
lea ecx, [esp + 0E8h]
fstp dword ptr [esp + 0ECh]
fld dword ptr [esp + 060h]
fadd dword ptr [esi + 04Ch]
fstp dword ptr [esp + 0F0h]
call near ptr _ZN7CVector15NormaliseAndMagEv
fmul dword ptr ds:[unk_858b48]
push 03F800000h
push 03E4CCCCDh
push 1
fstp dword ptr [esp + 070h]
sub esp, 0Ch
mov dword ptr [esp + 0E8h], 0
mov edx, dword ptr [esp + 0E8h]
mov ecx, esp
mov dword ptr [ecx], edx
mov dword ptr [esp + 0ECh], 0
mov eax, dword ptr [esp + 0ECh]
mov dword ptr [esp + 0F0h], 0
mov edx, dword ptr [esp + 0F0h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov eax, dword ptr [esp + 07Ch]
push 010h
push eax
lea ecx, [esp + 0108h]
push ecx
lea edx, [esp + 034h]
push edx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c9AddSparksER7CVectorS1_fiS0_hff
mov eax, dword ptr [esi + 0590h]
test eax, eax
jne near ptr loc_6db7ea
fld dword ptr [esi + 084Ch]
fcomp dword ptr ds:[unk_858fcc]
fnstsw ax
test ah, 041h
jne near ptr loc_6db7b2
lea eax, [esp + 068h]
push eax
push ebp
push edi
mov ecx, esi
call near ptr _ZN9CPhysical18ApplySoftCollisionEP7CEntityR9CColPointRf
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
sub esp, 0Ch
mov ecx, esp
sub esp, 0Ch
fstp dword ptr [esp + 0D8h]
mov edx, dword ptr [esp + 0D8h]
fld dword ptr [esp + 02Ch]
mov dword ptr [ecx], edx
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 0DCh]
fld dword ptr [esp + 030h]
mov eax, dword ptr [esp + 0DCh]
fsub dword ptr [esp + 054h]
mov dword ptr [ecx + 4], eax
mov eax, esp
fstp dword ptr [esp + 0E0h]
fld dword ptr ds:[unk_871da8]
mov edx, dword ptr [esp + 0E0h]
fmul dword ptr [esi + 090h]
mov dword ptr [ecx + 8], edx
fld dword ptr [esp + 070h]
fmul st(0), st(1)
fstp dword ptr [esp + 0C0h]
mov ecx, dword ptr [esp + 0C0h]
fld dword ptr [esp + 074h]
mov dword ptr [eax], ecx
fmul st(0), st(1)
fstp dword ptr [esp + 0C4h]
fld dword ptr [esp + 078h]
mov edx, dword ptr [esp + 0C4h]
fmul st(0), st(1)
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 0C8h]
mov ecx, dword ptr [esp + 0C8h]
mov dword ptr [eax + 8], ecx
fstp st(0)
mov ecx, esi
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
mov dword ptr [esi + 084Ch], 03E19999Ah
jmp short loc_6db7ea
loc_6db7b2:
fld dword ptr [esi + 084Ch]
fcomp dword ptr ds:[unk_8714a8]
fnstsw ax
test ah, 5
jp short loc_6db7ea
fld dword ptr [esi + 084Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6db7ea
fld dword ptr [esi + 084Ch]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esi + 084Ch]
loc_6db7ea:
fld dword ptr ds:[unk_871dac]
fmul dword ptr [esi + 08Ch]
fmul dword ptr ds:[unk_865030]
fcom dword ptr [esp + 068h]
fnstsw ax
test ah, 041h
je short loc_6db80d
fstp st(0)
fld dword ptr [esp + 068h]
loc_6db80d:
fmul dword ptr [esp + 019Ch]
push 03F800000h
push ebp
push edi
push ecx
mov ecx, esi
fstp dword ptr [esp]
call near ptr _ZN9CPhysical21SetDamagedPieceRecordEfP7CEntityR9CColPointf
loc_6db826:
mov eax, dword ptr [esp + 070h]
inc eax
movsx ecx, ax
mov dword ptr [esp + 070h], eax
cmp ecx, dword ptr [esp + 08Ch]
jl near ptr loc_6db474
test bl, bl
je near ptr loc_6db9d3
mov dl, byte ptr [edi + 036h]
and dl, 7
cmp dl, 3
je near ptr loc_6db9d3
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr ds:[unk_c1cc1c]
cmp ecx, eax
ja short loc_6db872
add eax, 0FFFFF830h
cmp ecx, eax
jae near ptr loc_6db9d3
loc_6db872:
mov al, byte ptr [esi + 036h]
shr al, 3
test al, al
jne near ptr loc_6db985
mov ecx, offset TheCamera
call near ptr _ZN7CCamera18GetGameCamPositionEv
fld dword ptr [esp + 010h]
fsub dword ptr [eax]
fstp dword ptr [esp + 0B4h]
fld dword ptr [esp + 014h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 0B8h]
fld dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 0B8h]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esp + 0B4h]
mov dword ptr [esp + 014h], ecx
lea ecx, [esp + 010h]
fstp dword ptr [esp + 0BCh]
mov edx, dword ptr [esp + 0BCh]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 018h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_871db8]
mov ecx, offset TheCamera
fstp dword ptr [esp + 080h]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_871db8]
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_871db8]
fstp dword ptr [esp + 088h]
call near ptr _ZN7CCamera18GetGameCamPositionEv
fld dword ptr [esp + 080h]
fadd dword ptr [eax]
push 0
push 0
push 03F800000h
fstp dword ptr [esp + 09Ch]
fld dword ptr [esp + 090h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 094h]
mov ecx, dword ptr [esp + 0A0h]
fadd dword ptr [eax + 8]
mov eax, dword ptr [esp + 09Ch]
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr ds:[unk_871db0]
push eax
fstp dword ptr [esp + 0A8h]
mov edx, dword ptr [esp + 0A8h]
mov dword ptr [esp + 024h], ecx
push 0
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], edx
push ecx
jmp short loc_6db9a0
loc_6db985:
cmp al, 8
jne short loc_6db9b0
mov edx, dword ptr ds:[unk_871db4]
push 0
push 0
push 03F800000h
push edx
push 0
lea eax, [esp + 024h]
push eax
loc_6db9a0:
push 03Fh
push 040h
push edi
mov ecx, offset AudioEngine
push esi
call near ptr sub_506eb0
loc_6db9b0:
mov ecx, dword ptr ds:[unk_8d34f4]
mov edx, dword ptr ds:[unk_8d34f0]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push ecx
push edx
call near ptr random
add esp, 8
add eax, edi
mov dword ptr ds:[unk_c1cc1c], eax
loc_6db9d3:
mov eax, dword ptr [esp + 0CCh]
mov dword ptr [esi + 09Ch], eax
loc_6db9e0:
mov eax, dword ptr [esp + 06Ch]
test eax, eax
jne near ptr loc_6db129
loc_6db9ec:
mov ecx, dword ptr [esp + 017Ch]
pop edi
pop esi
pop ebp
xor al, al
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0178h
ret 014h
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_6DAF56:
dd offset loc_6db063
dd offset loc_6daffd
dd offset loc_6daf87
dd offset def_6DAF56
dd offset loc_6daf5d
dd offset loc_6dafd1
dd offset loc_6db045
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
