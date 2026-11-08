.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CPhysical12SetTurnSpeedEfff:near
extern CPlaceable__SetPositionVector:near
extern MI_GRASSHOUSE:byte
extern _ZN10CPlaceable9SetMatrixERK7CMatrix:near
extern _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh:near
extern _ZN11FxPrtMult_cC2Ev:near
extern _ZN13CLocalisation10ShootLimbsEv:near
extern _ZN13CLocalisation5BloodEv:near
extern _ZN21CAEVehicleAudioEntity13AddAudioEventEif:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType:near
extern _ZN7CObject14nNoTempObjectsE:byte
extern _ZN7CObjectC2Eib:near
extern _ZN7CObjectnwEj:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _eh_handler_6a9680:near
extern _miGrassplant:byte
extern _miKmbDeadarm:byte
extern _miKmbDeadhead:byte
extern _miKmbDeadleg:byte
extern _miKmbDeadtorso:byte
extern _rand:near
extern fZero:byte
extern g_blendDistInv_:byte
extern pSmokeII_3_expandFx:byte
extern sub_4ab2d0:near
extern unk_858b1c:byte
extern unk_858b90:byte
extern unk_858c58:byte
extern unk_858c7c:byte
extern unk_858c80:byte
extern unk_858cec:byte
extern unk_858ef4:byte
extern unk_859018:byte
extern unk_8e4b9d:byte
public _ZN11CAutomobile16ProcessHarvesterEv
public loc_6a9708
public loc_6a9710
public loc_6a974f
public loc_6a9752
public loc_6a975e
public loc_6a9761
public loc_6a97e0
public loc_6a9815
public loc_6a9845
public loc_6a9847
public loc_6a9858
public loc_6a9876
public loc_6a9880
public loc_6a98be
public loc_6a98df
public loc_6a98eb
public loc_6a98ee
public loc_6a9969
public loc_6a999e
public loc_6a99be
public loc_6a99c0
public loc_6a99c8
public loc_6a99c9
public loc_6a9a8e
public loc_6a9a97
public loc_6a9aa0
public loc_6a9aa9
public def_6A9A87
public loc_6a9af0
public loc_6a9af2
public loc_6a9bc2
public loc_6a9bca
public loc_6a9bea
public loc_6a9c65
public loc_6a9c67
public jpt_6A9A87
.text segment byte public use32 'CODE'
_ZN11CAutomobile16ProcessHarvesterEv:
push -1
push offset _eh_handler_6a9680
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 050h
push ebx
mov ebx, ecx
test byte ptr [ebx + 036h], 0F8h
mov dword ptr [esp + 0Ch], ebx
db 0Fh,085h,0BEh,05h,00h,00h ; jne 0x6a9c67
mov byte ptr ds:[unk_8e4b9d], 1
fld dword ptr [ebx + 048h]
fld dword ptr [ebx + 044h]
push ebp
fld st(0)
mov ebp, dword ptr [ebx + 014h]
fmul st(0), st(1)
push esi
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne near ptr loc_6a99c9
test byte ptr ds:[_ZN6CTimer14m_FrameCounterE], 1
push edi
je near ptr loc_6a9858
mov eax, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edi, dword ptr [eax + 8]
test edi, edi
mov dword ptr [esp + 01Ch], eax
je near ptr loc_6a99c8
mov ebx, edi
imul ebx, ebx, 07C4h
jmp short loc_6a9710
loc_6a9708:
mov eax, dword ptr [esp + 01Ch]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_6a9710:
mov ecx, dword ptr [eax + 4]
mov dl, byte ptr [edi + ecx*1 - 1]
dec edi
sub ebx, 07C4h
test dl, dl
js near ptr loc_6a9847
mov esi, dword ptr [eax]
add esi, ebx
je near ptr loc_6a9847
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_6a9847
mov ecx, dword ptr [esp + 018h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_6a974f
lea ecx, [eax + 030h]
jmp short loc_6a9752
loc_6a974f:
add ecx, 4
loc_6a9752:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6a975e
add eax, 030h
jmp short loc_6a9761
loc_6a975e:
lea eax, [esi + 4]
loc_6a9761:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fmul dword ptr [ebp + 014h]
fld dword ptr [esp + 014h]
fmul dword ptr [ebp + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ebp + 010h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 041h
jne near ptr loc_6a9845
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp near ptr loc_6a9847
fld dword ptr [esp + 010h]
fmul dword ptr [ebp + 4]
fld dword ptr [esp + 014h]
fmul dword ptr [ebp + 8]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ebp]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6a97e0
fchs
loc_6a97e0:
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_6a9847
fld dword ptr [esp + 010h]
fmul dword ptr [ebp + 024h]
fld dword ptr [esp + 014h]
fmul dword ptr [ebp + 028h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ebp + 020h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6a9815
fchs
loc_6a9815:
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_6a9847
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 054h]
mov eax, dword ptr [esp + 018h]
push 0
push 073h
lea ecx, [eax + 0138h]
mov byte ptr [eax + 0980h], 014h
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
jmp short loc_6a9847
loc_6a9845:
fstp st(0)
loc_6a9847:
test edi, edi
jne near ptr loc_6a9708
mov ebx, dword ptr [esp + 018h]
jmp near ptr loc_6a99c8
loc_6a9858:
mov eax, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov esi, dword ptr [eax + 8]
test esi, esi
mov dword ptr [esp + 01Ch], eax
je near ptr loc_6a99c8
mov edi, esi
imul edi, edi, 019Ch
jmp short loc_6a9880
loc_6a9876:
mov eax, dword ptr [esp + 01Ch]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_6a9880:
mov ecx, dword ptr [eax + 4]
mov dl, byte ptr [esi + ecx*1 - 1]
dec esi
sub edi, 019Ch
test dl, dl
js near ptr loc_6a99c0
mov ecx, dword ptr [eax]
add ecx, edi
je near ptr loc_6a99c0
movsx eax, word ptr [ecx + 022h]
movzx edx, word ptr ds:[MI_GRASSHOUSE]
cmp eax, edx
je short loc_6a98be
movzx edx, word ptr ds:[_miGrassplant]
cmp eax, edx
jne near ptr loc_6a99c0
loc_6a98be:
mov eax, dword ptr [ecx + 01Ch]
test al, al
jns near ptr loc_6a99c0
test ah, 2
jne near ptr loc_6a99c0
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_6a98df
lea edx, [ebx + 4]
loc_6a98df:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_6a98eb
add eax, 030h
jmp short loc_6a98ee
loc_6a98eb:
lea eax, [ecx + 4]
loc_6a98ee:
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [eax]
fsub dword ptr [edx]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
fmul dword ptr [ebp + 014h]
fld dword ptr [esp + 014h]
fmul dword ptr [ebp + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ebp + 010h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 041h
jne near ptr loc_6a99be
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_6a99c0
fld dword ptr [esp + 018h]
fmul dword ptr [ebp + 4]
fld dword ptr [esp + 014h]
fmul dword ptr [ebp + 8]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ebp]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6a9969
fchs
loc_6a9969:
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_6a99c0
fld dword ptr [esp + 018h]
fmul dword ptr [ebp + 024h]
fld dword ptr [esp + 014h]
fmul dword ptr [ebp + 028h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [ebp + 020h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6a999e
fchs
loc_6a999e:
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_6a99c0
push 032h
push ebx
push 0
push 0
push 047C34F80h
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
jmp short loc_6a99c0
loc_6a99be:
fstp st(0)
loc_6a99c0:
test esi, esi
jne near ptr loc_6a9876
loc_6a99c8:
pop edi
loc_6a99c9:
mov al, byte ptr [ebx + 0980h]
test al, al
db 0Fh,084h,08Eh,02h,00h,00h ; je 0x6a9c65
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 038h]
push ebp
push ecx
or esi, 0FFFFFFFFh
mov dword ptr [esp + 034h], 0BF99999Ah
mov dword ptr [esp + 038h], 0C0733333h
mov dword ptr [esp + 03Ch], 03FC00000h
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [ebp + 018h]
fmul dword ptr ds:[unk_858ef4]
add esp, 0Ch
fld dword ptr [ebp + 014h]
fmul dword ptr ds:[unk_858ef4]
fld dword ptr [ebp + 010h]
fmul dword ptr ds:[unk_858ef4]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b1c]
fadd dword ptr [esp + 01Ch]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 01Ch]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
movzx eax, byte ptr [ebx + 0980h]
dec eax
cmp eax, 6
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b1c]
fadd dword ptr [esp + 020h]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 020h]
db 077h,029h ; ja 0x6a9ab0
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6a9c78]
dd offset jpt_6A9A87
loc_6a9a8e:
movzx esi, word ptr ds:[_miKmbDeadleg]
jmp short def_6A9A87
loc_6a9a97:
movzx esi, word ptr ds:[_miKmbDeadhead]
jmp short def_6A9A87
loc_6a9aa0:
movzx esi, word ptr ds:[_miKmbDeadtorso]
jmp short def_6A9A87
loc_6a9aa9:
movzx esi, word ptr ds:[_miKmbDeadarm]
def_6A9A87:
call near ptr _ZN13CLocalisation10ShootLimbsEv
test al, al
je near ptr loc_6a9bea
test esi, esi
jl near ptr loc_6a9bea
push 017Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 064h], 0
je short loc_6a9af0
push 1
push esi
mov ecx, eax
call near ptr _ZN7CObjectC2Eib
mov esi, eax
jmp short loc_6a9af2
loc_6a9af0:
xor esi, esi
loc_6a9af2:
push ebp
mov ecx, esi
mov dword ptr [esp + 068h], 0FFFFFFFFh
call near ptr _ZN10CPlaceable9SetMatrixERK7CMatrix
lea edx, [esp + 034h]
push edx
mov ecx, esi
call near ptr CPlaceable__SetPositionVector
mov ecx, dword ptr [esp + 01Ch]
lea eax, [esi + 044h]
mov dword ptr [eax], ecx
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 8], ecx
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 014h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
sub esp, 8
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_859018]
fsub dword ptr ds:[unk_858cec]
fstp dword ptr [esp + 4]
fmul dword ptr ds:[unk_859018]
fsub dword ptr ds:[unk_858cec]
fstp dword ptr [esp]
call near ptr _rand
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
push ecx
mov ecx, esi
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_859018]
fsub dword ptr ds:[unk_858cec]
fstp dword ptr [esp]
call near ptr _ZN9CPhysical12SetTurnSpeedEfff
mov eax, dword ptr [esi + 018h]
test eax, eax
mov byte ptr [esi + 013Ch], 3
je short loc_6a9bca
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_6a9bc2
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_6a9bca
loc_6a9bc2:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_6a9bca:
mov ecx, esi
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov edx, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [edx + 010h]
inc word ptr ds:[_ZN7CObject14nNoTempObjectsE]
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
loc_6a9bea:
dec byte ptr [ebx + 0980h]
call near ptr _ZN13CLocalisation5BloodEv
test al, al
je short loc_6a9c65
movzx eax, byte ptr [ebx + 0980h]
cdq
mov ecx, 3
idiv ecx
test edx, edx
jne short loc_6a9c65
lea ecx, [esp + 040h]
call near ptr _ZN11FxPrtMult_cC2Ev
push 03F800000h
push 0
push 03F800000h
push 03F800000h
push 0
push 0
push 03E19999Ah
lea ecx, [esp + 05Ch]
call near ptr sub_4ab2d0
push 0
push 03F19999Ah
push 03F99999Ah
push 0BF800000h
lea edx, [esp + 050h]
push edx
push 0
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 050h]
push ecx
mov ecx, dword ptr ds:[pSmokeII_3_expandFx]
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
loc_6a9c65:
pop esi
pop ebp
loc_6a9c67:
mov ecx, dword ptr [esp + 054h]
pop ebx
mov dword ptr fs:[0], ecx
add esp, 05Ch
ret
nop
jpt_6A9A87:
dd offset loc_6a9aa9
dd offset loc_6a9a8e
dd offset loc_6a9a97
dd offset loc_6a9a8e
dd offset def_6A9A87
dd offset loc_6a9aa0
dd offset loc_6a9aa9
nop
nop
nop
nop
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
