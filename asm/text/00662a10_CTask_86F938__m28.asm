.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexHandsignalAnim@@QAE@II@Z:near
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CTask_86FB18__constructor:near
extern CVector__Add:near
extern CVector__MagnitudeSqr:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _CEvent_86F8B8__constructor:near
extern _CEvent_86F8B8__destructor:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10FxSystem_c11PlayAndKillEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager22GetAnimationBlockIndexEPKc:near
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN4CPed29GetEntityThatThisPedIsHoldingEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity9IsVisibleEv:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern __ftol2:near
extern _eh_handler_662a10:near
extern _max_0:near
extern _miCjBearBottle:byte
extern _miCjCiggy:byte
extern _rand:near
extern _vectorOpPlus:near
extern aExhale:byte
extern aGangs:byte
extern aTaskgangfollowe:byte
extern dotProduct:near
extern dummy_4EEA80:near
extern dummy_691720:near
extern fOne:byte
extern fZero:byte
extern g_fxMan:byte
extern g_ikChainMan:byte
extern random:near
extern sub_4aa400:near
extern sub_5dec10:near
extern sub_5e0460:near
extern sub_5f6a50:near
extern sub_601d70:near
extern sub_645700:near
extern sub_65e730:near
extern sub_65e7f0:near
extern sub_65ea50:near
extern sub_65ed40:near
extern unk_858b14:byte
extern unk_858b8c:byte
extern unk_859000:byte
extern unk_85a5c4:byte
extern unk_86f82c:byte
extern unk_86fc78:byte
public CTask_86F938__m28
public loc_662a71
public loc_662a7d
public loc_662a93
public loc_662ac7
public loc_662acc
public loc_662ae9
public loc_662aec
public loc_662afb
public loc_662afe
public loc_662bf0
public loc_662bf3
public loc_662c13
public loc_662c68
public loc_662c6b
public loc_662d0e
public loc_662d65
public loc_662d6b
public loc_662d72
public loc_662d76
public loc_662d8f
public loc_662d93
public loc_662e09
public loc_662e10
public loc_662e6f
public loc_662e7f
public loc_662ea0
public loc_662ea3
public loc_662edd
public loc_662f47
public loc_662f4b
public loc_662fc7
public loc_662ffa
public loc_663086
public loc_6630a5
public loc_6630cb
public loc_6630df
public loc_6630fa
public loc_6631cc
public loc_6631d5
public loc_66320c
public loc_663216
public loc_663218
public loc_66321d
public loc_66326b
public loc_66326d
public loc_663285
public loc_6632d4
public loc_663372
public loc_663374
public loc_6633bd
public loc_6633fd
public loc_6633ff
public loc_663437
public loc_663448
public loc_66345c
public loc_66346d
public loc_66347f
public def_6633B6
public loc_663489
public jpt_6633B6
public loc_6634b0
public jpt_663430
public loc_6634cc
.text segment byte public use32 'CODE'
CTask_86F938__m28:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_662a10
push eax
mov dword ptr fs:[0], esp
sub esp, 040h
push ebp
mov ebp, ecx
push esi
mov esi, dword ptr [esp + 058h]
and dword ptr [esi + 0474h], 0FFBFFFFFh
mov eax, dword ptr [ebp + 010h]
test eax, eax
mov ecx, dword ptr [ebp + 8]
jne short loc_662a71
mov eax, dword ptr [ecx]
push 0
push 1
push esi
call dword ptr [eax + 018h]
test al, al
je short loc_662a7d
and dword ptr [esi + 0478h], 0FFFEFFFFh
pop esi
xor eax, eax
pop ebp
mov ecx, dword ptr [esp + 040h]
mov dword ptr fs:[0], ecx
add esp, 04Ch
ret 4
loc_662a71:
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 02C5h
jne short loc_662a93
loc_662a7d:
mov eax, dword ptr [ebp + 8]
pop esi
pop ebp
mov ecx, dword ptr [esp + 040h]
mov dword ptr fs:[0], ecx
add esp, 04Ch
ret 4
loc_662a93:
mov eax, dword ptr [esi + 018h]
push 0
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov ecx, dword ptr [ebp + 010h]
mov ecx, dword ptr [ecx + 047Ch]
add esp, 8
mov dword ptr [esp + 010h], eax
call near ptr sub_601d70
cmp eax, 4
je short loc_662ac7
cmp eax, 6
je short loc_662ac7
cmp eax, 7
mov byte ptr [esp + 058h], 0
jne short loc_662acc
loc_662ac7:
mov byte ptr [esp + 058h], 1
loc_662acc:
push ebx
push edi
lea edi, [ebp + 020h]
push edi
mov ecx, ebp
mov dword ptr [esp + 018h], edi
call near ptr sub_65ed40
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_662ae9
add ecx, 030h
jmp short loc_662aec
loc_662ae9:
lea ecx, [esi + 4]
loc_662aec:
mov eax, dword ptr [ebp + 010h]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_662afb
lea eax, [edx + 030h]
jmp short loc_662afe
loc_662afb:
add eax, 4
loc_662afe:
fld dword ptr [eax + 8]
xor bl, bl
fsub dword ptr [ecx + 8]
mov byte ptr [esp + 012h], bl
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], edx
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
fld dword ptr [esp + 028h]
mov dword ptr [esp + 02Ch], ecx
fmul dword ptr [esp + 028h]
mov ecx, dword ptr [ebp + 8]
fld dword ptr [esp + 024h]
mov edx, dword ptr [ecx]
fmul dword ptr [esp + 024h]
mov dword ptr [esp + 02Ch], 0
faddp st(1), st(0)
fstp dword ptr [esp + 020h]
call dword ptr [edx + 010h]
cmp eax, 038Bh
jne near ptr loc_662e10
mov eax, dword ptr [esi + 047Ch]
mov ecx, dword ptr [eax + 0274h]
mov al, byte ptr [ebp + 03Dh]
cmp ecx, 8
setg byte ptr [esp + 013h]
test al, 4
je near ptr loc_662e10
mov ecx, dword ptr [edi]
mov eax, dword ptr [ebp + 8]
mov edx, dword ptr [edi + 4]
mov edi, dword ptr [edi + 8]
lea ebx, [eax + 044h]
mov dword ptr [ebx], ecx
mov dword ptr [ebx + 4], edx
mov dword ptr [ebx + 8], edi
mov dword ptr [eax + 020h], 040000000h
mov eax, dword ptr [esi + 047Ch]
push 0384h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov ebx, eax
mov eax, dword ptr [esi + 047Ch]
push 038Ah
lea ecx, [eax + 4]
mov dword ptr [esp + 020h], ebx
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test ebx, ebx
je near ptr loc_662d8f
test eax, eax
jne near ptr loc_662d8f
mov eax, dword ptr [ebp + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_662bf0
lea eax, [ecx + 030h]
jmp short loc_662bf3
loc_662bf0:
add eax, 4
loc_662bf3:
mov ecx, dword ptr [esp + 014h]
push ecx
push eax
lea edx, [esp + 038h]
push edx
call near ptr CVector__Add
mov edi, dword ptr [esi + 014h]
add esp, 0Ch
test edi, edi
lea eax, [edi + 030h]
jne short loc_662c13
lea eax, [esi + 4]
loc_662c13:
push eax
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 044h]
push ecx
call near ptr CVector__Sub
mov al, byte ptr [esp + 06Ch]
add esp, 0Ch
test al, al
mov dword ptr [esp + 044h], 0
je near ptr loc_662d72
test edi, edi
fld dword ptr [esp + 034h]
mov eax, dword ptr [ebp + 010h]
mov eax, dword ptr [eax + 014h]
fmul dword ptr [eax + 014h]
fld dword ptr [esp + 038h]
fmul dword ptr [eax + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fchs
fstp dword ptr [esp + 060h]
je short loc_662c68
add edi, 030h
jmp short loc_662c6b
loc_662c68:
lea edi, [esi + 4]
loc_662c6b:
add eax, 010h
push eax
push edi
call near ptr dotProduct
fadd dword ptr [esp + 068h]
add esp, 8
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp near ptr loc_662d72
lea ecx, [esp + 03Ch]
call near ptr CVector__MagnitudeSqr
fld dword ptr [ebx + 018h]
fld dword ptr [ebx + 018h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fxch st(2)
fadd dword ptr ds:[fOne]
fmulp st(2), st(0)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jp short loc_662d0e
mov eax, dword ptr [ebp + 010h]
mov eax, dword ptr [eax + 014h]
push 040000000h
add eax, 010h
push eax
lea edx, [esp + 044h]
push edx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [esp + 034h]
call near ptr _vectorOpPlus
mov edi, dword ptr [esp + 018h]
test edi, edi
je near ptr loc_662d72
fld dword ptr [edi + 024h]
push ecx
fsub dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp]
push 03F59999Ah
call near ptr _max_0
fstp dword ptr [edi + 024h]
add esp, 8
mov bl, 1
jmp short loc_662d76
loc_662d0e:
mov edi, dword ptr [esp + 018h]
test edi, edi
je short loc_662d72
mov eax, dword ptr [edi + 024h]
push edi
mov ecx, esi
mov dword ptr [esp + 064h], eax
call near ptr sub_5dec10
mov ecx, dword ptr [edi + 024h]
mov eax, dword ptr [esp + 060h]
push 03C54FDF4h
mov edx, ecx
push edx
push eax
mov dword ptr [esp + 024h], ecx
call near ptr dummy_4EEA80
fld dword ptr [esp + 06Ch]
add esp, 0Ch
test al, al
jne short loc_662d6b
fcomp dword ptr [esp + 018h]
fld dword ptr [esp + 060h]
fnstsw ax
test ah, 041h
jne short loc_662d65
fsub dword ptr ds:[unk_85a5c4]
mov bl, 1
fstp dword ptr [edi + 024h]
jmp short loc_662d76
loc_662d65:
fadd dword ptr ds:[unk_85a5c4]
loc_662d6b:
fstp dword ptr [edi + 024h]
mov bl, 1
jmp short loc_662d76
loc_662d72:
mov bl, byte ptr [esp + 012h]
loc_662d76:
mov ecx, dword ptr ds:[unk_86fc78]
push 0
push ecx
mov ecx, dword ptr [esp + 024h]
lea edx, [esp + 038h]
push edx
call near ptr sub_645700
jmp short loc_662d93
loc_662d8f:
mov bl, byte ptr [esp + 012h]
loc_662d93:
mov al, byte ptr [esp + 013h]
test al, al
mov edi, dword ptr [esp + 014h]
je short loc_662e10
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_86f82c]
fnstsw ax
test ah, 5
jp short loc_662e10
mov ecx, dword ptr [ebp + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push esi
call dword ptr [eax + 018h]
test al, al
je short loc_662e10
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [edi], ecx
mov dword ptr [edi + 4], edx
push 020h
mov dword ptr [edi + 8], eax
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 060h], eax
test eax, eax
mov dword ptr [esp + 058h], 0
je short loc_662e09
push 041000000h
push 0
push 0
push 01F4h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
db 0E9h,080h,06h,00h,00h ; jmp 0x663489
loc_662e09:
xor eax, eax
db 0E9h,079h,06h,00h,00h ; jmp 0x663489
loc_662e10:
movzx ecx, bl
mov ebx, dword ptr [esi + 0478h]
shl ecx, 010h
xor ecx, ebx
and ecx, 010000h
mov edx, ebx
xor edx, ecx
mov dword ptr [esi + 0478h], edx
test byte ptr [ebp + 03Dh], 1
jne short loc_662e7f
call near ptr sub_65e7f0
test al, al
je short loc_662ea3
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
mov ecx, eax
shl ecx, 5
add ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
mov dl, byte ptr [ecx + 010h]
add esp, 4
cmp dl, 1
je short loc_662e6f
add eax, 063E7h
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
jmp short loc_662ea3
loc_662e6f:
push eax
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
mov al, byte ptr [ebp + 03Dh]
add esp, 4
or al, 1
jmp short loc_662ea0
loc_662e7f:
call near ptr sub_65e7f0
test al, al
jne short loc_662ea3
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
push eax
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
mov al, byte ptr [ebp + 03Dh]
add esp, 8
and al, 0FEh
loc_662ea0:
mov byte ptr [ebp + 03Dh], al
loc_662ea3:
mov eax, dword ptr [ebp + 0Ch]
mov cl, byte ptr [eax + 02D0h]
test cl, cl
jne short loc_662edd
test byte ptr [ebp + 03Dh], 8
jne short loc_662edd
lea ecx, [eax + 8]
call near ptr sub_5f6a50
cmp eax, 3
jle short loc_662edd
push 07D0h
push 0
call near ptr random
add esp, 8
cmp eax, 01F4h
jne short loc_662edd
or byte ptr [ebp + 03Dh], 2
loc_662edd:
mov al, byte ptr [ebp + 048h]
test al, al
je short loc_662f4b
lea ecx, [ebp + 040h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_662f4b
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_662f4b
mov eax, dword ptr [eax + 4]
add eax, 010h
test eax, eax
je short loc_662f4b
push 0
push eax
lea edx, [esp + 038h]
push edx
push offset aExhale
mov ecx, offset g_fxMan
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 044h], 03DCCCCCDh
mov dword ptr [esp + 048h], 0
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
mov edi, eax
test edi, edi
je short loc_662f47
push 5
push esi
mov ecx, edi
call near ptr sub_4aa400
mov ecx, edi
call near ptr _ZN10FxSystem_c11PlayAndKillEv
loc_662f47:
mov byte ptr [ebp + 048h], 0
loc_662f4b:
mov ecx, esi
call near ptr _ZN7CEntity9IsVisibleEv
test al, al
db 0Fh,084h,02Ch,05h,00h,00h ; je 0x663486
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne near ptr loc_662ffa
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 05Fh
jle short loc_662ffa
push 01388h
push 0BB8h
call near ptr random
mov dword ptr [esp + 068h], eax
fild dword ptr [esp + 068h]
push 8
push 0
fstp dword ptr [esp + 030h]
call near ptr random
mov dword ptr [esp + 070h], eax
fild dword ptr [esp + 070h]
add esp, 010h
call near ptr __ftol2
mov ecx, dword ptr [ebp + 0Ch]
push eax
add ecx, 8
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
mov edi, eax
cmp edi, esi
jne short loc_662fc7
mov edi, dword ptr [ebp + 010h]
loc_662fc7:
test edi, edi
je short loc_662ffa
fld dword ptr [esp + 020h]
push 0
push 3
push 01F4h
push 03E19999Ah
push 1
push 0
push 5
call near ptr __ftol2
push eax
push edi
push esi
push offset aTaskgangfollowe
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_662ffa:
test byte ptr [ebp + 03Dh], 1
db 0Fh,084h,082h,04h,00h,00h ; je 0x663486
cmp dword ptr [esi + 0534h], 6
db 0Fh,08Dh,075h,04h,00h,00h ; jge 0x663486
mov ecx, esi
call near ptr _ZN4CPed29GetEntityThatThisPedIsHoldingEv
test eax, eax
mov dword ptr [esp + 014h], eax
je near ptr loc_6632d4
mov eax, dword ptr [esi + 018h]
push 012Bh
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov ecx, dword ptr [esi + 018h]
push 012Ch
push ecx
mov dword ptr [esp + 070h], eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov edx, dword ptr [esi + 018h]
push 012Dh
push edx
mov edi, eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov dword ptr [esp + 030h], eax
mov eax, dword ptr [esi + 018h]
push 012Eh
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov ebx, eax
mov eax, dword ptr [esp + 080h]
add esp, 020h
test eax, eax
jne short loc_663086
test edi, edi
jne short loc_663086
mov eax, dword ptr [esp + 018h]
test eax, eax
jne short loc_663086
test ebx, ebx
je short loc_6630fa
loc_663086:
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_6630a5
push 0FAh
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_6630a5:
mov ecx, dword ptr [esi + 0474h]
or ecx, 0400000h
test edi, edi
mov dword ptr [esi + 0474h], ecx
je short loc_6630cb
fld dword ptr [edi + 020h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jnp short loc_6630df
loc_6630cb:
test ebx, ebx
je short loc_6630fa
fld dword ptr [ebx + 020h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jp short loc_6630fa
loc_6630df:
mov al, byte ptr [ebp + 048h]
test al, al
jne short loc_6630fa
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ebp + 040h], ecx
mov dword ptr [ebp + 044h], 0A8Ch
mov byte ptr [ebp + 048h], 1
loc_6630fa:
mov eax, dword ptr [esi + 047Ch]
push 04BBh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
db 0Fh,085h,071h,03h,00h,00h ; jne 0x663486
push 01F4h
push eax
call near ptr random
add esp, 8
cmp eax, 0C8h
jne near ptr loc_663285
mov eax, dword ptr [esp + 060h]
test eax, eax
db 0Fh,085h,04Ch,03h,00h,00h ; jne 0x663486
test edi, edi
db 0Fh,085h,044h,03h,00h,00h ; jne 0x663486
mov eax, dword ptr [esp + 018h]
test eax, eax
db 0Fh,085h,038h,03h,00h,00h ; jne 0x663486
test ebx, ebx
db 0Fh,085h,030h,03h,00h,00h ; jne 0x663486
mov edx, dword ptr [ebp + 0Ch]
push edx
push esi
call near ptr sub_65ea50
mov edi, eax
add esp, 8
test edi, edi
db 0Fh,084h,019h,03h,00h,00h ; je 0x663486
mov ecx, edi
call near ptr _ZN4CPed29GetEntityThatThisPedIsHoldingEv
test eax, eax
db 0Fh,085h,0Ah,03h,00h,00h ; jne 0x663486
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov ecx, dword ptr [eax + edi*1 + 05A0h]
test ecx, ecx
db 0Fh,085h,0F1h,02h,00h,00h ; jne 0x663486
mov ecx, dword ptr [esp + 014h]
movsx eax, word ptr [ecx + 022h]
movzx edx, word ptr ds:[_miCjBearBottle]
cmp eax, edx
jne short loc_6631d5
push 01F4h
push ebx
call near ptr random
add esp, 8
cmp eax, 0FAh
push ebx
push ebx
push ebx
push 03F800000h
jge short loc_6631cc
push ebx
push 018h
mov ecx, edi
jmp short loc_663218
loc_6631cc:
push 05DCh
push 017h
jmp short loc_663216
loc_6631d5:
movzx ecx, word ptr ds:[_miCjCiggy]
cmp eax, ecx
jne short loc_66321d
push 01F4h
push 0
call near ptr random
add esp, 8
cmp eax, 0FAh
push 0
push 0
push 0
push 03F800000h
jge short loc_66320c
push 0
push 0C9h
mov ecx, edi
jmp short loc_663218
loc_66320c:
push 05DCh
push 0C8h
loc_663216:
mov ecx, esi
loc_663218:
call near ptr _ZN4CPed3SayEtjfhhh
loc_66321d:
push 0
push esi
lea ecx, [esp + 044h]
call near ptr _CEvent_86F8B8__constructor
mov eax, dword ptr [edi + 047Ch]
push 0
lea edx, [esp + 040h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 060h], 1
call near ptr _ZN11CEventGroup3AddER6CEventb
push 030h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 060h], eax
test eax, eax
mov byte ptr [esp + 058h], 2
je short loc_66326b
push 1
push edi
mov ecx, eax
call near ptr CTask_86FB18__constructor
mov esi, eax
jmp short loc_66326d
loc_66326b:
xor esi, esi
loc_66326d:
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 058h], 0FFFFFFFFh
call near ptr _CEvent_86F8B8__destructor
mov eax, esi
db 0E9h,04h,02h,00h,00h ; jmp 0x663489
loc_663285:
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 032h
db 0Fh,085h,0ECh,01h,00h,00h ; jne 0x663486
mov eax, dword ptr [esi + 047Ch]
push 0133h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edi, eax
test edi, edi
db 0Fh,084h,0CFh,01h,00h,00h ; je 0x663486
mov eax, dword ptr [esp + 014h]
push 034h
push eax
push esi
call near ptr sub_65e730
add esp, 8
push eax
mov ecx, edi
call near ptr dummy_691720
db 0E9h,0B2h,01h,00h,00h ; jmp 0x663486
loc_6632d4:
mov ecx, esi
call near ptr sub_5e0460
test al, al
db 0Fh,085h,0A3h,01h,00h,00h ; jne 0x663486
mov eax, dword ptr [esi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
db 0Fh,085h,08Bh,01h,00h,00h ; jne 0x663486
push 01F4h
push eax
call near ptr random
add esp, 8
cmp eax, 032h
db 0Fh,08Eh,0ABh,00h,00h,00h ; jle 0x6633bd
cmp eax, 038h
db 0Fh,08Dh,0A2h,00h,00h,00h ; jge 0x6633bd
push 020h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 020h], edi
test edi, edi
mov dword ptr [esp + 058h], 3
je short loc_663372
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 060h], eax
fild dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
push 0
push 040800000h
add eax, 0117h
push eax
push 034h
mov ecx, edi
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_663374
loc_663372:
xor eax, eax
loc_663374:
mov ecx, dword ptr [esi + 047Ch]
push 4
push eax
add ecx, 4
mov dword ptr [esp + 060h], 0FFFFFFFFh
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
cmp dword ptr [esi + 0534h], 1
db 0Fh,085h,0ECh,00h,00h,00h ; jne 0x663486
push 0Ah
push 0
call near ptr random
add esp, 8
cmp eax, 9
db 0Fh,087h,0D7h,00h,00h,00h ; ja 0x663486
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x6634b0]
dd offset loc_6634b0
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x6634a0]
dd offset jpt_6633B6
loc_6633bd:
cmp eax, 064h
db 0Fh,085h,0C0h,00h,00h,00h ; jne 0x663486
cmp dword ptr [esi + 0534h], 1
db 0Fh,085h,0B3h,00h,00h,00h ; jne 0x663486
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 060h], eax
test eax, eax
mov dword ptr [esp + 058h], 4
je short loc_6633fd
push 040800000h
push -1
mov ecx, eax
call near ptr ??0CTaskComplexHandsignalAnim@@QAE@II@Z
jmp short loc_6633ff
loc_6633fd:
xor eax, eax
loc_6633ff:
mov ecx, dword ptr [esi + 047Ch]
push 4
push eax
add ecx, 4
mov dword ptr [esp + 060h], 0FFFFFFFFh
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
push 0Ah
push 0
call near ptr random
add esp, 8
cmp eax, 9
db 077h,05Dh ; ja 0x663486
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x6634cc]
dd offset loc_6634cc
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x6634bc]
dd offset jpt_663430
loc_663437:
push 0
push 0
push 0
push 03F800000h
push 0
push 02Dh
jmp short loc_66347f
loc_663448:
push 0
push 0
push 0
push 03F800000h
push 0
push 0A6h
jmp short loc_66347f
loc_66345c:
push 0
push 0
push 0
push 03F800000h
push 0
push 018h
jmp short loc_66347f
loc_66346d:
push 0
push 0
push 0
push 03F800000h
push 0
push 0C9h
loc_66347f:
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
def_6633B6:
mov eax, dword ptr [ebp + 8]
loc_663489:
mov ecx, dword ptr [esp + 050h]
pop edi
pop ebx
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 04Ch
ret 4
mov edi, edi
jpt_6633B6:
dd offset loc_663437
dd offset loc_663448
dd offset loc_66345c
dd offset loc_66346d
loc_6634b0:
db 00h,00h,00h,01h,01h,01h,01h,01h,02h,03h,08Bh,0FFh
jpt_663430:
dd offset loc_663437
dd offset loc_663448
dd offset loc_66345c
dd offset loc_66346d
loc_6634cc:
db 00h,00h,00h,01h,01h,01h,01h,01h,02h,03h,090h,090h,090h,090h,090h,090h
db 090h,090h,090h,090h
.text ends
end
