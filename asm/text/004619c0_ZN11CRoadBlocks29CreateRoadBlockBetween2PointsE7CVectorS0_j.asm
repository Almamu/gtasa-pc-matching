.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_ROADBLOCKFUCKEDCAR1:byte
extern MI_ROADWORKBARRIER1:byte
extern _Z11Multiply3x3RK7CVectorRK7CMatrix:near
extern _Z15FindPlayerCoorsi:near
extern _Z16FindPlayerWantedi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming21GetDefaultCopCarModelEj:near
extern _ZN11CAutomobile14SetTotalDamageEb:near
extern _ZN11CAutomobile19PlaceOnRoadProperlyEv:near
extern _ZN11CAutomobileC2Eihh:near
extern _ZN11CRoadBlocks28ClearSpaceForRoadBlockObjectE7CVectorS0_:near
extern _ZN12CFireManager9StartFireEP7CEntityS1_fhja:near
extern _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CMatrix12SetTranslateEfff:near
extern _ZN7CMatrix16SetTranslateOnlyEfff:near
extern _ZN7CMatrix7RotateYEf:near
extern _ZN7CMatrix7RotateZEf:near
extern _ZN7CMatrix8SetUnityEv:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CObject14nNoTempObjectsE:byte
extern _ZN7CObject26DeleteAllTempObjectsInAreaE7CVectorf:near
extern _ZN7CObjectC2Eib:near
extern _ZN7CObjectnwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWanted14AreFbiRequiredEv:near
extern _ZN7CWanted15AreArmyRequiredEv:near
extern _ZN7CWanted15AreSwatRequiredEv:near
extern _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle:near
extern _ZN8CVehiclenwEj:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK8CVehicle9UsesSirenEv:near
extern __ftol2:near
extern _eh_handler_4619c0:near
extern _rand:near
extern fMinusOne:byte
extern fZero:byte
extern gFireManager:byte
extern g_blendDistInv_:byte
extern sub_6144b0:near
extern sub_6c26f0:near
extern unk_858b14:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858bf4:byte
extern unk_858c24:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_858f44:byte
extern unk_859cd4:byte
extern unk_859cd8:byte
extern unk_859cdc:byte
extern unk_859ce0:byte
extern unk_8e4cd0:byte
public _ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j
public loc_461b72
public loc_461b9c
public loc_461bb7
public loc_461bd2
public loc_461bed
public loc_461bf8
public loc_461c19
public loc_461c2d
public loc_461caa
public loc_461cc0
public loc_461ce1
public loc_461ce9
public loc_461d0d
public loc_461d20
public loc_461d30
public loc_461d72
public loc_461e1a
public loc_461e33
public loc_461e53
public loc_461eb1
public loc_461eec
public loc_461f09
public loc_461f0e
public loc_461f32
public loc_461f46
public loc_461fd9
public loc_461fe0
public loc_462110
public loc_462142
public loc_462144
public loc_462186
public loc_46218f
public loc_4621ef
public loc_462220
public loc_462222
public loc_46228c
public loc_462294
public loc_462326
public loc_462342
public loc_46235d
public loc_4623b0
public loc_4623b7
public loc_4623f4
public loc_46242a
public loc_462437
public loc_462489
public loc_462490
public loc_4624be
public loc_4624c6
public loc_4624df
public loc_4624e1
public loc_46256f
public loc_4625e0
public loc_462925
public loc_462927
public loc_462969
public loc_462972
public loc_46299b
public loc_4629a9
public loc_4629b4
.text segment byte public use32 'CODE'
_ZN11CRoadBlocks29CreateRoadBlockBetween2PointsE7CVectorS0_j:
push -1
push offset _eh_handler_4619c0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 010Ch
push ebx
push ebp
push esi
push edi
xor edi, edi
mov dword ptr [esp + 0B4h], edi
mov dword ptr [esp + 0B8h], edi
fld dword ptr [esp + 0140h]
fsub dword ptr [esp + 0134h]
mov dword ptr [esp + 0124h], edi
fld dword ptr [esp + 013Ch]
fsub dword ptr [esp + 0130h]
fld dword ptr [esp + 0138h]
fsub dword ptr [esp + 012Ch]
fstp dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 068h]
mov dword ptr [esp + 02Ch], ecx
fst dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 06Ch]
fld st(1)
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 070h]
mov dword ptr [esp + 030h], edx
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 068h]
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fstp dword ptr [esp + 0BCh]
fld dword ptr [esp + 0134h]
fadd dword ptr [esp + 0140h]
fld dword ptr [esp + 0130h]
fadd dword ptr [esp + 013Ch]
fld dword ptr [esp + 012Ch]
fadd dword ptr [esp + 0138h]
fstp dword ptr [esp + 0D4h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 0DCh], eax
mov eax, dword ptr [esp + 070h]
mov dword ptr [esp + 034h], eax
fst dword ptr [esp + 020h]
fld dword ptr [esp + 0D4h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0D4h]
fstp dword ptr [esp + 0D8h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 05Ch], ecx
fchs
lea ecx, [esp + 05Ch]
fstp dword ptr [esp + 060h]
mov dword ptr [esp + 064h], edi
call near ptr _ZN7CVector9NormaliseEv
or esi, 0FFFFFFFFh
lea edx, [esp + 0E0h]
push esi
push edx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 8]
fsub dword ptr [esp + 02Ch]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr [esp + 020h]
fld dword ptr [eax]
fsub dword ptr [esp + 0D4h]
fxch st(2)
fmul dword ptr [esp + 064h]
fxch st(2)
fmul dword ptr [esp + 05Ch]
faddp st(2), st(0)
fmul dword ptr [esp + 060h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_461b72
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 064h]
loc_461b72:
mov ebx, dword ptr [esp + 0144h]
cmp ebx, edi
je short loc_461b9c
call near ptr sub_6144b0
mov ebp, eax
cmp ebp, esi
mov dword ptr [esp + 020h], ebp
jne near ptr loc_461c2d
mov dword ptr [esp + 0124h], esi
jmp near ptr loc_4629b4
loc_461b9c:
push esi
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted15AreArmyRequiredEv
test al, al
je short loc_461bb7
mov ebp, 01B1h
jmp short loc_461bf8
loc_461bb7:
push esi
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted14AreFbiRequiredEv
test al, al
je short loc_461bd2
mov ebp, 01EAh
jmp short loc_461bf8
loc_461bd2:
push esi
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted15AreSwatRequiredEv
test al, al
je short loc_461bed
mov ebp, 01ABh
jmp short loc_461bf8
loc_461bed:
push edi
call near ptr _ZN10CStreaming21GetDefaultCopCarModelEj
add esp, 4
mov ebp, eax
loc_461bf8:
lea eax, [ebp + ebp*4]
cmp byte ptr [eax*4 + unk_8e4cd0], 1
mov dword ptr [esp + 020h], ebp
je short loc_461c19
push edi
call near ptr _ZN10CStreaming21GetDefaultCopCarModelEj
mov ebp, eax
add esp, 4
mov dword ptr [esp + 020h], ebp
loc_461c19:
cmp ebp, 020Bh
jne short loc_461c2d
mov dword ptr [esp + 0124h], esi
jmp near ptr loc_4629b4
loc_461c2d:
mov ecx, dword ptr [ebp*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 014h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 0C0h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0C4h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0C8h], eax
mov ecx, dword ptr [ecx + 014h]
add ecx, 0Ch
cmp ebx, edi
mov edx, dword ptr [ecx]
mov dword ptr [esp + 068h], edx
fld dword ptr [esp + 068h]
fsub dword ptr [esp + 0C0h]
mov eax, dword ptr [ecx + 4]
mov dword ptr [esp + 06Ch], eax
mov ecx, dword ptr [ecx + 8]
fadd dword ptr ds:[unk_858ca0]
mov dword ptr [esp + 070h], ecx
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 06Ch]
fsub dword ptr [esp + 0C4h]
fadd dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 010h]
je short loc_461caa
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
loc_461caa:
mov edx, dword ptr [esp + 0BCh]
xor ebx, ebx
mov dword ptr [esp + 058h], ebx
mov dword ptr [esp + 01Ch], edx
xor esi, esi
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_461cc0:
cmp ebp, 01B1h
je short loc_461ce1
cmp dword ptr [esp + 0144h], edi
jne short loc_461ce1
call near ptr _rand
and al, 1
mov byte ptr [esp + esi*1 + 0CCh], al
jmp short loc_461ce9
loc_461ce1:
mov byte ptr [esp + esi*1 + 0CCh], 0
loc_461ce9:
mov al, byte ptr [esp + esi*1 + 0CCh]
fld dword ptr [esp + 01Ch]
test al, al
je short loc_461d0d
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 1
jne short loc_461d30
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 024h]
jmp short loc_461d20
loc_461d0d:
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 1
jne short loc_461d30
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 010h]
loc_461d20:
inc ebx
fstp dword ptr [esp + 01Ch]
cmp ebx, 5
je short loc_461d30
inc esi
cmp esi, 5
jl short loc_461cc0
loc_461d30:
cmp ebx, edi
lea eax, [ebx + 1]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
mov dword ptr [esp + 058h], ebx
mov dword ptr [esp + 028h], edi
fdivr dword ptr [esp + 01Ch]
fst dword ptr [esp + 018h]
jle near ptr loc_4624df
fld dword ptr [esp + 010h]
mov edi, dword ptr [esp + 0144h]
fmul dword ptr ds:[unk_858b8c]
xor ebp, ebp
fst dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
loc_461d72:
mov ecx, dword ptr [esp + 028h]
mov al, byte ptr [esp + ecx*1 + 0CCh]
xor bl, bl
test al, al
je near ptr loc_461e33
fld dword ptr [esp + 024h]
mov edx, dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858b8c]
mov eax, dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 084h], edx
fadd dword ptr [esp + 018h]
mov edx, eax
mov dword ptr [esp + 088h], eax
mov dword ptr [esp + 08Ch], ecx
fstp dword ptr [esp + 018h]
mov dword ptr [esp + 074h], edx
fld dword ptr [esp + 05Ch]
mov dword ptr [esp + 07Ch], 0
fchs
mov dword ptr [esp + 094h], 0
fstp dword ptr [esp + 078h]
mov dword ptr [esp + 098h], 0
mov dword ptr [esp + 09Ch], 03F800000h
call near ptr _rand
and eax, 0FFh
cmp edi, ebp
je short loc_461e1a
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858bf4]
fmul dword ptr ds:[unk_859ce0]
jmp near ptr loc_461f46
loc_461e1a:
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858bf4]
fmul dword ptr ds:[unk_858f44]
jmp near ptr loc_461f46
loc_461e33:
cmp edi, ebp
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
je short loc_461e53
call near ptr _rand
and eax, 0FFh
cmp eax, 040h
setl bl
loc_461e53:
test bl, bl
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 084h], ecx
mov dword ptr [esp + 088h], edx
mov dword ptr [esp + 08Ch], eax
je short loc_461eb1
fld dword ptr [esp + 030h]
mov dword ptr [esp + 074h], 0
fchs
mov dword ptr [esp + 078h], 0
fstp dword ptr [esp + 094h]
mov dword ptr [esp + 07Ch], 03F800000h
mov dword ptr [esp + 098h], ecx
mov dword ptr [esp + 09Ch], 0
jmp short loc_461eec
loc_461eb1:
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
fchs
mov dword ptr [esp + 074h], edx
fstp dword ptr [esp + 078h]
mov dword ptr [esp + 07Ch], 0
mov dword ptr [esp + 094h], 0
mov dword ptr [esp + 098h], 0
mov dword ptr [esp + 09Ch], 03F800000h
loc_461eec:
call near ptr _rand
test al, 1
je short loc_461f0e
test bl, bl
lea ecx, [esp + 074h]
push 040490FDBh
je short loc_461f09
call near ptr _ZN7CMatrix7RotateYEf
jmp short loc_461f0e
loc_461f09:
call near ptr _ZN7CMatrix7RotateZEf
loc_461f0e:
call near ptr _rand
and eax, 0FFh
cmp edi, ebp
je short loc_461f32
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858bf4]
fmul dword ptr ds:[unk_859cdc]
jmp short loc_461f46
loc_461f32:
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858bf4]
fmul dword ptr ds:[unk_859cd8]
loc_461f46:
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
lea ecx, [esp + 074h]
push eax
call near ptr _ZN7CMatrix7RotateZEf
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 0F8h]
fld dword ptr [esp + 0134h]
fadd st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 0130h]
mov ecx, dword ptr [esp + 010h]
fadd st(0), st(1)
push ecx
lea ecx, [esp + 078h]
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
push edx
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0100h]
fadd dword ptr [esp + 0134h]
fstp dword ptr [esp + 0F4h]
mov eax, dword ptr [esp + 0F4h]
push eax
call near ptr _ZN7CMatrix16SetTranslateOnlyEfff
fld dword ptr [esp + 0ACh]
test bl, bl
je short loc_461fd9
fsub dword ptr [esp + 0C0h]
jmp short loc_461fe0
loc_461fd9:
fsub dword ptr [esp + 0C8h]
loc_461fe0:
fadd dword ptr ds:[unk_858c24]
lea ecx, [esp + 074h]
push ecx
lea edx, [esp + 0C4h]
fstp dword ptr [esp + 0B0h]
push edx
fld dword ptr [esp + 01Ch]
lea eax, [esp + 0E8h]
fadd dword ptr [esp + 020h]
push eax
fstp dword ptr [esp + 024h]
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 0B0h]
mov dword ptr [esp + 058h], edx
mov dword ptr [esp + 05Ch], eax
lea ecx, [esp + 080h]
fstp dword ptr [esp + 054h]
push ecx
fld dword ptr [esp + 05Ch]
lea edx, [esp + 078h]
fadd dword ptr [esp + 0B8h]
push edx
lea eax, [esp + 0118h]
push eax
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 0C4h]
fstp dword ptr [esp + 068h]
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 050h], ecx
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 0BCh]
mov dword ptr [esp + 054h], edx
mov dword ptr [esp + 058h], eax
add esp, 0Ch
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
mov ecx, esp
fadd dword ptr [esp + 0B4h]
mov dword ptr [ecx], edx
sub esp, 0Ch
fstp dword ptr [esp + 054h]
mov eax, dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
mov dword ptr [ecx + 4], eax
fadd dword ptr [esp + 0C4h]
mov eax, esp
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 060h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 068h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN11CRoadBlocks28ClearSpaceForRoadBlockObjectE7CVectorS0_
add esp, 018h
test al, al
je near ptr loc_4624c6
cmp edi, ebp
je near ptr loc_4621ef
test bl, bl
jne short loc_462110
call near ptr _rand
and eax, 0FFh
cmp eax, 040h
jge near ptr loc_4621ef
loc_462110:
push 017Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 044h], eax
cmp eax, ebp
mov byte ptr [esp + 0124h], 1
je short loc_462142
movzx edx, word ptr ds:[MI_ROADBLOCKFUCKEDCAR1]
push 1
push edx
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
mov esi, eax
jmp short loc_462144
loc_462142:
xor esi, esi
loc_462144:
mov ecx, dword ptr [esi + 014h]
lea eax, [esp + 074h]
push eax
mov byte ptr [esp + 0128h], 0
call near ptr _ZN7CMatrixaSERKS_
fld dword ptr [esp + 0ACh]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0A8h]
cmp eax, ebp
mov ecx, dword ptr [esp + 0A4h]
je short loc_462186
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_46218f
loc_462186:
fstp dword ptr [esi + 8]
mov dword ptr [esi + 4], ecx
fstp dword ptr [esi + 0Ch]
loc_46218f:
mov edx, dword ptr [esi]
push ebp
mov ecx, esi
call dword ptr [edx + 010h]
inc word ptr ds:[_ZN7CObject14nNoTempObjectsE]
mov byte ptr [esi + 013Ch], 3
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 0927C0h
push esi
mov dword ptr [esi + 0150h], eax
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
push 2
push 0EA60h
push 1
push 040333333h
push ebp
push esi
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager9StartFireEP7CEntityS1_fhja
mov esi, dword ptr [esi + 0164h]
cmp esi, ebp
je near ptr loc_4624c6
mov byte ptr [esi + 021h], 05Ch
jmp near ptr loc_4624c6
loc_4621ef:
push 0988h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 044h], eax
cmp eax, ebp
mov byte ptr [esp + 0124h], 2
je short loc_462220
mov ecx, dword ptr [esp + 020h]
push 1
push 1
push ecx
mov ecx, eax
call near ptr _ZN11CAutomobileC2Eihh
mov esi, eax
jmp short loc_462222
loc_462220:
xor esi, esi
loc_462222:
mov dl, byte ptr [esi + 036h]
mov eax, dword ptr [esi]
and dl, 7
or dl, 020h
mov ecx, esi
mov byte ptr [esp + 0124h], 0
mov byte ptr [esi + 036h], dl
call dword ptr [eax + 0D4h]
fsub dword ptr ds:[unk_858cc8]
lea edx, [esp + 074h]
push edx
fadd dword ptr [esp + 0B0h]
fstp dword ptr [esp + 0B0h]
mov ecx, dword ptr [esi + 014h]
call near ptr _ZN7CMatrixaSERKS_
mov ecx, esi
call near ptr _ZN11CAutomobile19PlaceOnRoadProperlyEv
mov eax, dword ptr [esi]
push ebp
mov ecx, esi
call dword ptr [eax + 010h]
mov eax, dword ptr [esi + 018h]
cmp eax, ebp
je short loc_462294
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
cmp ecx, ebp
push eax
je short loc_46228c
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_462294
loc_46228c:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_462294:
push esi
mov dword ptr [esi + 04F8h], 1
call near ptr _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle
mov dl, byte ptr [esi + 042Ch]
mov cl, byte ptr [esi + 0428h]
or dl, 040h
and cl, 0E7h
add esp, 4
xor bl, bl
cmp edi, ebp
mov byte ptr [esi + 03BAh], 0
mov byte ptr [esi + 03BBh], 0
mov byte ptr [esi + 03B7h], 0
mov byte ptr [esi + 03B8h], 0
mov dword ptr [esi + 03C8h], ebp
mov byte ptr [esi + 03D0h], 0
mov byte ptr [esi + 042Ch], dl
mov byte ptr [esi + 0428h], cl
je short loc_462342
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 044h], eax
fild dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b90]
call near ptr __ftol2
test eax, eax
mov ecx, esi
push 1
jne short loc_462326
call near ptr _ZN11CAutomobile14SetTotalDamageEb
jmp short loc_46235d
loc_462326:
mov edx, dword ptr [esi]
push 1
push 1
push 1
call dword ptr [edx + 0A8h]
add dword ptr [esi + 04D8h], 0F4240h
mov bl, 1
jmp short loc_46235d
loc_462342:
mov ecx, esi
call near ptr _ZNK8CVehicle9UsesSirenEv
test al, al
je short loc_46235d
call near ptr _rand
test al, 1
je short loc_46235d
or byte ptr [esi + 042Dh], 080h
loc_46235d:
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_859cd4]
fnstsw ax
test ah, 041h
jne near ptr loc_4624be
mov eax, dword ptr [esi + 018h]
push ebp
push eax
call near ptr _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
or byte ptr [esi + 042Ah], 010h
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 01B58h
mov dword ptr [esi + 04D0h], eax
mov eax, dword ptr [esp + 064h]
add esp, 0Ch
cmp eax, 3
jle short loc_4623b0
mov byte ptr [esi + 04AEh], 1
jmp short loc_4623b7
loc_4623b0:
mov byte ptr [esi + 04AEh], 2
loc_4623b7:
mov ecx, dword ptr [esp + 028h]
mov al, byte ptr [esp + ecx*1 + 0CCh]
test al, al
je short loc_46242a
push 2
mov byte ptr [esi + 04ADh], 2
call near ptr sub_6c26f0
mov ecx, dword ptr [esi + eax*4 + 0648h]
add esp, 4
cmp ecx, ebp
je short loc_4623f4
mov edx, dword ptr [esi]
push 1
push 03F800000h
push 2
push eax
push ebp
mov ecx, esi
call dword ptr [edx + 06Ch]
loc_4623f4:
cmp byte ptr [esi + 04AEh], 1
jbe near ptr loc_462490
push 3
call near ptr sub_6c26f0
mov ecx, dword ptr [esi + eax*4 + 0648h]
add esp, 4
cmp ecx, ebp
je short loc_462490
mov edx, dword ptr [esi]
push 1
push 03F800000h
push 3
push eax
push ebp
mov ecx, esi
call dword ptr [edx + 06Ch]
jmp short loc_462490
loc_46242a:
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
lea edi, [eax + 030h]
jne short loc_462437
lea edi, [esi + 4]
loc_462437:
lea eax, [esp + 0110h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
add esp, 8
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
mov edi, dword ptr [esp + 0144h]
fsub dword ptr [eax]
mov eax, dword ptr [esi + 014h]
fxch st(1)
fmul dword ptr [eax + 4]
fxch st(2)
fmul dword ptr [eax + 8]
faddp st(2), st(0)
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_462489
mov byte ptr [esi + 04ADh], 0
jmp short loc_462490
loc_462489:
mov byte ptr [esi + 04ADh], 1
loc_462490:
test bl, bl
je short loc_4624c6
push 2
push 0EA60h
push 1
push 040333333h
push ebp
push esi
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager9StartFireEP7CEntityS1_fhja
mov esi, dword ptr [esi + 0490h]
cmp esi, ebp
je short loc_4624c6
mov byte ptr [esi + 021h], 05Ch
jmp short loc_4624c6
loc_4624be:
mov edx, dword ptr [esi]
push 1
mov ecx, esi
call dword ptr [edx]
loc_4624c6:
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 058h]
inc eax
cmp eax, ecx
mov dword ptr [esp + 028h], eax
jl near ptr loc_461d72
xor edi, edi
jmp short loc_4624e1
loc_4624df:
fstp st(0)
loc_4624e1:
cmp dword ptr [esp + 0144h], edi
jne near ptr loc_4629a9
movzx ebp, word ptr ds:[MI_ROADWORKBARRIER1]
mov ecx, dword ptr [ebp*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 014h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 0C0h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0C4h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0C8h], eax
mov ecx, dword ptr [ecx + 014h]
add ecx, 0Ch
mov edx, dword ptr [ecx]
mov dword ptr [esp + 068h], edx
mov eax, dword ptr [ecx + 4]
fld dword ptr [esp + 068h]
mov dword ptr [esp + 06Ch], eax
fsub dword ptr [esp + 0C0h]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 070h], ecx
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0BCh]
fdiv dword ptr [esp + 024h]
call near ptr __ftol2
mov edi, eax
cmp edi, 8
mov dword ptr [esp + 020h], edi
jle short loc_46256f
mov edi, 8
mov dword ptr [esp + 020h], edi
loc_46256f:
fild dword ptr [esp + 020h]
lea edx, [edi + 1]
mov dword ptr [esp + 014h], edx
mov ecx, dword ptr [esp + 0D4h]
fmul dword ptr [esp + 024h]
mov edx, dword ptr [esp + 0D8h]
sub esp, 010h
mov eax, esp
fsubr dword ptr [esp + 0CCh]
fidiv dword ptr [esp + 024h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 0CCh]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0Ch]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 0ECh]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN7CObject26DeleteAllTempObjectsInAreaE7CVectorf
xor eax, eax
add esp, 010h
test edi, edi
mov dword ptr [esp + 028h], eax
jle near ptr loc_4629a9
jmp short loc_4625e0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_4625e0:
fild dword ptr [esp + 028h]
lea ebx, [eax + 1]
mov dword ptr [esp + 014h], ebx
lea ecx, [esp + 074h]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 024h]
fild dword ptr [esp + 014h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 018h]
call near ptr _ZN7CMatrix8SetUnityEv
push 0
push 0
push 0
lea ecx, [esp + 080h]
call near ptr _ZN7CMatrix12SetTranslateEfff
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
fchs
mov eax, dword ptr [esp + 02Ch]
fstp dword ptr [esp + 088h]
mov ecx, edx
mov dword ptr [esp + 084h], edx
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 08Ch], 0
mov dword ptr [esp + 074h], eax
mov dword ptr [esp + 078h], ecx
mov dword ptr [esp + 07Ch], edx
mov dword ptr [esp + 094h], 0
mov dword ptr [esp + 098h], 0
mov dword ptr [esp + 09Ch], 03F800000h
call near ptr _rand
and eax, 0FFh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
lea ecx, [esp + 074h]
fsub dword ptr ds:[unk_858bf4]
fmul dword ptr ds:[unk_859cd8]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
push eax
call near ptr _ZN7CMatrix7RotateZEf
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858c80]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858c80]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [esp + 0D4h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 0ECh]
fld dword ptr [esp + 0134h]
fadd st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 0130h]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 0ECh]
fadd dword ptr [esp + 012Ch]
fstp dword ptr [esp + 0F8h]
fld dword ptr [esp + 014h]
fadd st(0), st(3)
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
push ecx
fadd st(0), st(1)
fstp dword ptr [esp + 048h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0FCh]
fadd dword ptr [esp + 0D8h]
fstp dword ptr [esp + 0E4h]
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 0E4h]
push edx
push eax
lea ecx, [esp + 080h]
call near ptr _ZN7CMatrix16SetTranslateOnlyEfff
call near ptr _rand
and eax, 0Fh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[g_blendDistInv_]
fadd dword ptr [esp + 0A4h]
fstp dword ptr [esp + 0A4h]
call near ptr _rand
and eax, 0Fh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
mov eax, dword ptr [esp + 0A4h]
push 0
fmul dword ptr ds:[g_blendDistInv_]
lea ecx, [esp + 05Bh]
push ecx
push ecx
fadd dword ptr [esp + 0B4h]
fstp dword ptr [esp + 0B4h]
mov edx, dword ptr [esp + 0B4h]
fld dword ptr [esp + 0B8h]
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp dword ptr [esp + 0C0h]
mov al, byte ptr [esp + 06Bh]
add esp, 014h
test al, al
je near ptr loc_46299b
fld dword ptr [esp + 0ACh]
lea ecx, [esp + 074h]
fsub dword ptr [esp + 0C8h]
push ecx
lea edx, [esp + 0C4h]
push edx
lea eax, [esp + 0118h]
fstp dword ptr [esp + 0B4h]
push eax
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 0B0h]
mov dword ptr [esp + 058h], edx
mov dword ptr [esp + 05Ch], eax
lea ecx, [esp + 080h]
fstp dword ptr [esp + 054h]
push ecx
fld dword ptr [esp + 05Ch]
lea edx, [esp + 078h]
fadd dword ptr [esp + 0B8h]
push edx
lea eax, [esp + 0118h]
push eax
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 0C4h]
fstp dword ptr [esp + 068h]
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 050h], ecx
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 0BCh]
mov dword ptr [esp + 054h], edx
mov dword ptr [esp + 058h], eax
add esp, 0Ch
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
mov ecx, esp
fadd dword ptr [esp + 0B4h]
mov dword ptr [ecx], edx
sub esp, 0Ch
fstp dword ptr [esp + 054h]
mov eax, dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
mov dword ptr [ecx + 4], eax
fadd dword ptr [esp + 0C4h]
mov eax, esp
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 060h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 068h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN11CRoadBlocks28ClearSpaceForRoadBlockObjectE7CVectorS0_
add esp, 018h
test al, al
je near ptr loc_46299b
push 017Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov byte ptr [esp + 0124h], 3
je short loc_462925
push 1
push ebp
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
mov esi, eax
jmp short loc_462927
loc_462925:
xor esi, esi
loc_462927:
mov ecx, dword ptr [esi + 014h]
lea edx, [esp + 074h]
push edx
mov byte ptr [esp + 0128h], 0
call near ptr _ZN7CMatrixaSERKS_
fld dword ptr [esp + 0ACh]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0A8h]
test eax, eax
mov ecx, dword ptr [esp + 0A4h]
je short loc_462969
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_462972
loc_462969:
fstp dword ptr [esi + 8]
mov dword ptr [esi + 4], ecx
fstp dword ptr [esi + 0Ch]
loc_462972:
inc word ptr ds:[_ZN7CObject14nNoTempObjectsE]
mov byte ptr [esi + 013Ch], 3
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 0927C0h
push esi
mov dword ptr [esi + 0150h], edx
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
loc_46299b:
mov eax, ebx
cmp eax, edi
mov dword ptr [esp + 028h], eax
jl near ptr loc_4625e0
loc_4629a9:
mov dword ptr [esp + 0124h], 0FFFFFFFFh
loc_4629b4:
lea ecx, [esp + 074h]
call near ptr _ZN7CMatrixD2Ev
mov ecx, dword ptr [esp + 011Ch]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0118h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
