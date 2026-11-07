.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexHandsignalAnim@@QAE@II@Z:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern CTaskComplexGangHasslePed__ctor:near
extern CTaskSimpleShakeFist__ctor:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager22GetAnimationBlockIndexEPKc:near
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN16CTaskSimpleFight11FightHitCarEP4CPedP8CVehicleR7CVectorS5_sh:near
extern _ZN16CTaskSimpleFightC2EP7CEntityij:near
extern _ZN16CTaskSimpleFightD2Ev:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb:near
extern _ZN21CAEVehicleAudioEntity13AddAudioEventEif:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CEntity9IsVisibleEv:near
extern _ZN7CMatrixC2ERKS_:near
extern _ZN7CMatrixD2Ev:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern __ftol2:near
extern _eh_handler_6637c0:near
extern _rand:near
extern aGangs:byte
extern aTaskhasslevehic:byte
extern fVehicleLODDistance:byte
extern g_blendDistInv_:byte
extern g_ikChainMan:byte
extern random:near
extern sub_4185c0:near
extern sub_5e0460:near
extern sub_61d5f0:near
extern sub_65e7f0:near
extern sub_65fdd0:near
extern unk_858628:byte
extern unk_858a10:byte
extern unk_858b14:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858cb0:byte
extern unk_859000:byte
extern unk_859f80:byte
extern unk_86fc0c:byte
extern unk_86fc10:byte
extern unk_b9acd0:byte
extern unk_b9ace0:byte
extern unk_b9acf3:byte
extern unk_b9acf4:byte
extern unk_c17824:byte
public CTask_86F9D4__m28
public loc_663816
public loc_66381d
public loc_66385a
public loc_663869
public loc_663885
public loc_663888
public loc_66389e
public loc_663902
public loc_663996
public loc_6639d1
public loc_6639f2
public loc_663a83
public loc_663a85
public loc_663aaf
public loc_663ae2
public loc_663b37
public loc_663b39
public loc_663b55
public loc_663b6f
public loc_663b89
public loc_663bfb
public loc_663c31
public loc_663c5b
public loc_663c7a
public loc_663c8f
public loc_663ca2
public loc_663ca9
public loc_663d3a
public loc_663d85
public loc_663dd0
public loc_663e3e
public loc_663e8b
public loc_663e8d
public loc_663eae
public loc_663ec3
public loc_663ecb
public loc_663eed
public loc_663f4c
public loc_663fc3
public loc_663fd8
public loc_663fe5
public loc_663ff4
public loc_664010
public loc_66401c
public loc_664131
public loc_664176
public loc_664178
public loc_66417b
.text segment byte public use32 'CODE'
CTask_86F9D4__m28:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_6637c0
push eax
mov dword ptr fs:[0], esp
sub esp, 094h
push ebx
push ebp
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 8]
xor ebx, ebx
cmp ecx, ebx
push edi
je short loc_66381d
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 03E8h
je short loc_66381d
cmp dword ptr [esi + 010h], ebx
jne short loc_66381d
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [esp + 0B4h]
mov edx, dword ptr [ecx]
push ebx
push 1
push eax
call dword ptr [edx + 018h]
test al, al
je near ptr loc_664178
loc_663816:
xor eax, eax
jmp near ptr loc_66417b
loc_66381d:
cmp byte ptr [esi + 030h], bl
jne short loc_663869
call near ptr sub_65e7f0
test al, al
je short loc_663888
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
mov ecx, eax
shl ecx, 5
add ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
mov dl, byte ptr [ecx + 010h]
add esp, 4
cmp dl, 1
je short loc_66385a
add eax, 063E7h
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
jmp short loc_663885
loc_66385a:
push eax
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
add esp, 4
mov byte ptr [esi + 030h], 1
jmp short loc_663888
loc_663869:
call near ptr sub_65e7f0
test al, al
jne short loc_663888
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
push eax
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
mov byte ptr [esi + 030h], bl
loc_663885:
add esp, 8
loc_663888:
cmp byte ptr [esi + 040h], bl
je short loc_663902
cmp byte ptr [esi + 041h], bl
je short loc_66389e
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 038h], ecx
mov byte ptr [esi + 041h], bl
loc_66389e:
mov edx, dword ptr [esi + 03Ch]
mov ebp, dword ptr [esi + 038h]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, ebp
cmp edi, edx
sbb al, al
inc al
db 03Ah,0C3h ; cmp al, bl
je short loc_663902
cmp byte ptr [esi + 018h], bl
je short loc_663902
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 03E8h
je near ptr loc_664178
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0ACh], ebx
je near ptr loc_663816
mov ecx, dword ptr [esi + 034h]
push 1
push ebx
push ebx
push ebx
push -1
push ecx
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp near ptr loc_66417b
loc_663902:
mov eax, dword ptr [esi + 010h]
cmp eax, ebx
mov edi, dword ptr [esp + 0B4h]
je near ptr loc_6639d1
cmp dword ptr [eax + 0460h], ebx
jne near ptr loc_6639d1
cmp dword ptr [esi + 034h], ebx
je near ptr loc_6639d1
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 04BCh
je near ptr loc_6639d1
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_6639d1
cmp byte ptr [esi + 018h], bl
mov byte ptr [esi + 031h], 3
push 02Ch
je short loc_663996
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0ACh], 1
je near ptr loc_663816
mov ecx, dword ptr [esi + 034h]
push 04E20h
push 02EE0h
push 2
push ecx
mov ecx, eax
call near ptr CTaskComplexGangHasslePed__ctor
jmp near ptr loc_66417b
loc_663996:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0ACh], 2
je near ptr loc_663816
mov edx, dword ptr [esi + 034h]
push 04E20h
push 02EE0h
push 1
push edx
mov ecx, eax
call near ptr CTaskComplexGangHasslePed__ctor
jmp near ptr loc_66417b
loc_6639d1:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
mov dword ptr [esp + 014h], 042C80000h
call dword ptr [eax + 010h]
cmp eax, 039Dh
jne short loc_6639f2
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx + 050h]
mov dword ptr [esp + 014h], edx
loc_6639f2:
mov ecx, edi
call near ptr _ZN7CEntity9IsVisibleEv
test al, al
je near ptr loc_663a85
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_663a85
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_663a85
push 064h
push ebx
call near ptr random
add esp, 8
cmp eax, 03Ch
jle short loc_663a85
push 0BB8h
push 03E8h
call near ptr random
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
mov eax, dword ptr [esi + 010h]
mov ebp, dword ptr [eax + 0460h]
add esp, 8
cmp ebp, ebx
je short loc_663a83
push ebx
push 3
push 01F4h
push 03E19999Ah
push 1
push ebx
push 5
call near ptr __ftol2
push eax
push ebp
push edi
push offset aTaskhasslevehic
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
jmp short loc_663a85
loc_663a83:
fstp st(0)
loc_663a85:
mov ecx, dword ptr [esi + 8]
cmp ecx, ebx
je near ptr loc_664178
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 039Dh
je short loc_663aaf
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 038Ah
jne near ptr loc_664178
loc_663aaf:
db 08Bh,04Eh,010h ; mov ecx, dword ptr [esi + 0x10]
db 0D9h,081h,0C0h,04h,00h,00h ; fld dword ptr [ecx + 0x4c0]
db 0D8h,01Dh ; fcomp dword ptr [0x859f80]
dd offset unk_859f80
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,05h ; test ah, 5
jp short loc_663ae2
db 08Bh,04Eh,08h ; mov ecx, dword ptr [esi + 8]
db 08Bh,011h ; mov edx, dword ptr [ecx]
db 053h ; push ebx
db 06Ah,01h ; push 1
db 057h ; push edi
call dword ptr [edx + 018h]
db 084h,0C0h ; test al, al
je short loc_663ae2
db 08Bh,06h ; mov eax, dword ptr [esi]
db 057h ; push edi
db 08Bh,0CEh ; mov ecx, esi
call dword ptr [eax + 020h]
jmp near ptr loc_66417b
loc_663ae2:
db 08Ah,046h,031h ; mov al, byte ptr [esi + 0x31]
db 03Ah,0C3h ; cmp al, bl
jne near ptr loc_663b89
db 08Bh,087h,07Ch,04h,00h,00h ; mov eax, dword ptr [edi + 0x47c]
db 06Ah,04h ; push 4
db 08Dh,048h,04h ; lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
db 085h,0C0h ; test eax, eax
jne short loc_663b55
db 06Ah,064h ; push 0x64
db 053h ; push ebx
call near ptr random
db 083h,0C4h,08h ; add esp, 8
db 083h,0F8h,03Ch ; cmp eax, 0x3c
jle short loc_663b55
db 06Ah,010h ; push 0x10
call near ptr _ZN5CTasknwEj
db 083h,0C4h,04h ; add esp, 4
db 089h,044h,024h,010h ; mov dword ptr [esp + 0x10], eax
db 03Bh,0C3h ; cmp eax, ebx
db 0C7h,084h,024h,0ACh,00h,00h,00h,03h,00h,00h,00h ; mov dword ptr [esp + 0xac], 3
je short loc_663b37
db 08Bh,0C8h ; mov ecx, eax
call near ptr CTaskSimpleShakeFist__ctor
jmp short loc_663b39
loc_663b37:
db 033h,0C0h ; xor eax, eax
loc_663b39:
db 08Bh,08Fh,07Ch,04h,00h,00h ; mov ecx, dword ptr [edi + 0x47c]
db 06Ah,04h ; push 4
db 050h ; push eax
db 083h,0C1h,04h ; add ecx, 4
db 0C7h,084h,024h,0B4h,00h,00h,00h,0FFh,0FFh,0FFh,0FFh ; mov dword ptr [esp + 0xb4], 0xffffffff
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
loc_663b55:
db 0D9h,046h,01Ch ; fld dword ptr [esi + 0x1c]
db 0D9h,0C0h ; fld st(0)
db 0D8h,0C9h ; fmul st(1)
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0DEh,0D9h ; fcompp 
db 0DFh,0E0h ; fnstsw ax
db 0DDh,0D8h ; fstp st(0)
db 0F6h,0C4h,041h ; test ah, 0x41
jp short loc_663b6f
db 0C6h,046h,031h,01h ; mov byte ptr [esi + 0x31], 1
loc_663b6f:
push ebx
push ebx
db 053h ; push ebx
db 068h,00h,00h,080h,03Fh ; push 0x3f800000
db 053h ; push ebx
db 068h,01h,01h,00h,00h ; push 0x101
db 08Bh,0CFh ; mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
jmp near ptr loc_664178
loc_663b89:
db 03Ch,01h ; cmp al, 1
jne short loc_663bfb
db 057h ; push edi
db 08Bh,0CEh ; mov ecx, esi
call near ptr sub_65fdd0
db 0D9h,054h,024h,010h ; fst dword ptr [esp + 0x10]
db 08Bh,0CFh ; mov ecx, edi
db 0D9h,09Fh,05Ch,05h,00h,00h ; fstp dword ptr [edi + 0x55c]
call near ptr _ZNK10CPlaceable10GetHeadingEv
db 0D9h,05Ch,024h,018h ; fstp dword ptr [esp + 0x18]
db 08Bh,04Eh,08h ; mov ecx, dword ptr [esi + 8]
db 08Bh,011h ; mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
db 03Dh,09Dh,03h,00h,00h ; cmp eax, 0x39d
jne near ptr loc_664178
db 0D9h,046h,01Ch ; fld dword ptr [esi + 0x1c]
db 0D9h,0C0h ; fld st(0)
db 0D8h,0C9h ; fmul st(1)
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0DEh,0D9h ; fcompp 
db 0DFh,0E0h ; fnstsw ax
db 0DDh,0D8h ; fstp st(0)
db 0F6h,0C4h,041h ; test ah, 0x41
je near ptr loc_663ec3
db 0D9h,044h,024h,018h ; fld dword ptr [esp + 0x18]
db 0D8h,064h,024h,010h ; fsub dword ptr [esp + 0x10]
db 0D9h,0E1h ; fabs 
db 0D8h,01Dh ; fcomp dword ptr [0x858c28]
dd offset g_blendDistInv_
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,05h ; test ah, 5
jp near ptr loc_664178
db 0C6h,046h,031h,02h ; mov byte ptr [esi + 0x31], 2
jmp near ptr loc_664178
loc_663bfb:
db 03Ch,02h ; cmp al, 2
jne near ptr loc_664178
db 08Bh,04Eh,08h ; mov ecx, dword ptr [esi + 8]
db 08Bh,01h ; mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
db 03Dh,09Dh,03h,00h,00h ; cmp eax, 0x39d
jne short loc_663c31
db 0D9h,046h,01Ch ; fld dword ptr [esi + 0x1c]
db 0D9h,0C0h ; fld st(0)
db 0D8h,0C9h ; fmul st(1)
db 0D8h,05h ; fadd dword ptr [0x858c28]
dd offset g_blendDistInv_
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0DEh,0D9h ; fcompp 
db 0DFh,0E0h ; fnstsw ax
db 0DDh,0D8h ; fstp st(0)
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663c31
db 088h,05Eh,031h ; mov byte ptr [esi + 0x31], bl
loc_663c31:
db 057h ; push edi
db 08Bh,0CEh ; mov ecx, esi
call near ptr sub_65fdd0
db 0D9h,05Ch,024h,010h ; fstp dword ptr [esp + 0x10]
db 08Bh,0CFh ; mov ecx, edi
call near ptr _ZNK10CPlaceable10GetHeadingEv
db 0D8h,064h,024h,010h ; fsub dword ptr [esp + 0x10]
db 0D9h,0E1h ; fabs 
db 0D8h,01Dh ; fcomp dword ptr [0x858b1c]
dd offset unk_858b1c
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,01h ; test ah, 1
jne short loc_663c5b
db 0C6h,046h,031h,01h ; mov byte ptr [esi + 0x31], 1
loc_663c5b:
db 06Ah,03h ; push 3
db 053h ; push ebx
call near ptr random
db 083h,0C4h,08h ; add esp, 8
db 03Bh,0C3h ; cmp eax, ebx
jne short loc_663c7a
push ebx
push ebx
db 053h ; push ebx
db 068h,00h,00h,080h,03Fh ; push 0x3f800000
db 053h ; push ebx
db 068h,0FEh,00h,00h,00h ; push 0xfe
jmp short loc_663ca2
loc_663c7a:
db 083h,0F8h,01h ; cmp eax, 1
jne short loc_663c8f
push ebx
push ebx
db 053h ; push ebx
db 068h,00h,00h,080h,03Fh ; push 0x3f800000
db 053h ; push ebx
db 068h,0FFh,00h,00h,00h ; push 0xff
jmp short loc_663ca2
loc_663c8f:
db 083h,0F8h,02h ; cmp eax, 2
jne short loc_663ca9
push ebx
push ebx
db 053h ; push ebx
db 068h,00h,00h,080h,03Fh ; push 0x3f800000
db 053h ; push ebx
db 068h,00h,01h,00h,00h ; push 0x100
loc_663ca2:
db 08Bh,0CFh ; mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
loc_663ca9:
db 038h,05Eh,030h ; cmp byte ptr [esi + 0x30], bl
je near ptr loc_664178
db 08Bh,087h,034h,05h,00h,00h ; mov eax, dword ptr [edi + 0x534]
db 083h,0F8h,06h ; cmp eax, 6
jge near ptr loc_664178
db 08Bh,087h,07Ch,04h,00h,00h ; mov eax, dword ptr [edi + 0x47c]
db 06Ah,04h ; push 4
db 08Dh,048h,04h ; lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
db 085h,0C0h ; test eax, eax
jne near ptr loc_663ecb
db 068h,0C8h,00h,00h,00h ; push 0xc8
db 053h ; push ebx
call near ptr random
db 089h,044h,024h,018h ; mov dword ptr [esp + 0x18], eax
db 0DBh,044h,024h,018h ; fild dword ptr [esp + 0x18]
db 083h,0C4h,08h ; add esp, 8
db 0D9h,054h,024h,014h ; fst dword ptr [esp + 0x14]
db 0D8h,01Dh ; fcomp dword ptr [0x86fc10]
dd offset unk_86fc10
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663d3a
db 06Ah,020h ; push 0x20
call near ptr _ZN5CTasknwEj
db 083h,0C4h,04h ; add esp, 4
db 089h,044h,024h,010h ; mov dword ptr [esp + 0x10], eax
db 03Bh,0C3h ; cmp eax, ebx
db 0C7h,084h,024h,0ACh,00h,00h,00h,04h,00h,00h,00h ; mov dword ptr [esp + 0xac], 4
je near ptr loc_663e8b
db 053h ; push ebx
db 068h,00h,00h,080h,040h ; push 0x40800000
db 068h,028h,01h,00h,00h ; push 0x128
db 06Ah,034h ; push 0x34
db 08Bh,0C8h ; mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_663e8d
loc_663d3a:
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0D8h,01Dh ; fcomp dword ptr [0x86fc0c]
dd offset unk_86fc0c
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663d85
db 06Ah,020h ; push 0x20
call near ptr _ZN5CTasknwEj
db 083h,0C4h,04h ; add esp, 4
db 089h,044h,024h,010h ; mov dword ptr [esp + 0x10], eax
db 03Bh,0C3h ; cmp eax, ebx
db 0C7h,084h,024h,0ACh,00h,00h,00h,05h,00h,00h,00h ; mov dword ptr [esp + 0xac], 5
je near ptr loc_663e8b
db 053h ; push ebx
db 068h,00h,00h,080h,040h ; push 0x40800000
db 068h,029h,01h,00h,00h ; push 0x129
db 06Ah,034h ; push 0x34
db 08Bh,0C8h ; mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_663e8d
loc_663d85:
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0D8h,01Dh ; fcomp dword ptr [0x858628]
dd offset unk_858628
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663dd0
db 06Ah,020h ; push 0x20
call near ptr _ZN5CTasknwEj
db 083h,0C4h,04h ; add esp, 4
db 089h,044h,024h,010h ; mov dword ptr [esp + 0x10], eax
db 03Bh,0C3h ; cmp eax, ebx
db 0C7h,084h,024h,0ACh,00h,00h,00h,06h,00h,00h,00h ; mov dword ptr [esp + 0xac], 6
je near ptr loc_663e8b
db 053h ; push ebx
db 068h,00h,00h,080h,040h ; push 0x40800000
db 068h,02Ah,01h,00h,00h ; push 0x12a
db 06Ah,034h ; push 0x34
db 08Bh,0C8h ; mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_663e8d
loc_663dd0:
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0D8h,01Dh ; fcomp dword ptr [0x858ce0]
dd offset fVehicleLODDistance
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663e3e
db 06Ah,020h ; push 0x20
call near ptr _ZN5CTasknwEj
db 08Bh,0E8h ; mov ebp, eax
db 083h,0C4h,04h ; add esp, 4
db 089h,06Ch,024h,018h ; mov dword ptr [esp + 0x18], ebp
db 03Bh,0EBh ; cmp ebp, ebx
db 0C7h,084h,024h,0ACh,00h,00h,00h,07h,00h,00h,00h ; mov dword ptr [esp + 0xac], 7
je near ptr loc_663e8b
call near ptr _rand
db 025h,0FFh,0FFh,00h,00h ; and eax, 0xffff
db 089h,044h,024h,010h ; mov dword ptr [esp + 0x10], eax
db 0DBh,044h,024h,010h ; fild dword ptr [esp + 0x10]
fmul dword ptr ds:[unk_858b14]
db 0D8h,0Dh ; fmul dword ptr [0x859000]
dd offset unk_859000
call near ptr __ftol2
db 053h ; push ebx
db 068h,00h,00h,080h,040h ; push 0x40800000
db 05h,017h,01h,00h,00h ; add eax, 0x117
db 050h ; push eax
db 06Ah,034h ; push 0x34
db 08Bh,0CDh ; mov ecx, ebp
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_663e8d
loc_663e3e:
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0D8h,01Dh ; fcomp dword ptr [0x858b34]
dd offset unk_858b34
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663eae
db 08Bh,0CFh ; mov ecx, edi
call near ptr sub_5e0460
db 084h,0C0h ; test al, al
jne near ptr loc_664178
db 06Ah,018h ; push 0x18
call near ptr _ZN5CTasknwEj
db 083h,0C4h,04h ; add esp, 4
db 089h,044h,024h,010h ; mov dword ptr [esp + 0x10], eax
db 03Bh,0C3h ; cmp eax, ebx
db 0C7h,084h,024h,0ACh,00h,00h,00h,08h,00h,00h,00h ; mov dword ptr [esp + 0xac], 8
je short loc_663e8b
db 068h,00h,00h,080h,040h ; push 0x40800000
db 06Ah,0FFh ; push -1
db 08Bh,0C8h ; mov ecx, eax
call near ptr ??0CTaskComplexHandsignalAnim@@QAE@II@Z
jmp short loc_663e8d
loc_663e8b:
db 033h,0C0h ; xor eax, eax
loc_663e8d:
db 08Bh,08Fh,07Ch,04h,00h,00h ; mov ecx, dword ptr [edi + 0x47c]
db 06Ah,04h ; push 4
db 050h ; push eax
db 083h,0C1h,04h ; add ecx, 4
db 0C7h,084h,024h,0B4h,00h,00h,00h,0FFh,0FFh,0FFh,0FFh ; mov dword ptr [esp + 0xb4], 0xffffffff
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
jmp near ptr loc_664178
loc_663eae:
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0D8h,01Dh ; fcomp dword ptr [0x858a10]
dd offset unk_858a10
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,041h ; test ah, 0x41
jne near ptr loc_664178
loc_663ec3:
db 088h,05Eh,031h ; mov byte ptr [esi + 0x31], bl
jmp near ptr loc_664178
loc_663ecb:
db 0D9h,046h,01Ch ; fld dword ptr [esi + 0x1c]
db 0D9h,0C0h ; fld st(0)
db 0D8h,0C9h ; fmul st(1)
db 0D9h,044h,024h,014h ; fld dword ptr [esp + 0x14]
db 0DEh,0D9h ; fcompp 
db 0DFh,0E0h ; fnstsw ax
db 0DDh,0D8h ; fstp st(0)
db 0F6h,0C4h,041h ; test ah, 0x41
jne short loc_663eed
db 08Bh,04Eh,08h ; mov ecx, dword ptr [esi + 8]
db 08Bh,011h ; mov edx, dword ptr [ecx]
db 053h ; push ebx
db 06Ah,01h ; push 1
db 057h ; push edi
call dword ptr [edx + 018h]
loc_663eed:
db 08Bh,047h,018h ; mov eax, dword ptr [edi + 0x18]
db 068h,028h,01h,00h,00h ; push 0x128
db 050h ; push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
db 0D9h,05h ; fld dword ptr [0x858b8c]
dd offset unk_858b8c
db 08Bh,0C8h ; mov ecx, eax
db 083h,0C4h,08h ; add esp, 8
db 03Bh,0CBh ; cmp ecx, ebx
jne short loc_663f4c
db 08Bh,04Fh,018h ; mov ecx, dword ptr [edi + 0x18]
db 0DDh,0D8h ; fstp st(0)
db 068h,029h,01h,00h,00h ; push 0x129
db 051h ; push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
db 0D9h,05h ; fld dword ptr [0x858cb0]
dd offset unk_858cb0
db 08Bh,0C8h ; mov ecx, eax
db 083h,0C4h,08h ; add esp, 8
db 03Bh,0CBh ; cmp ecx, ebx
jne short loc_663f4c
db 08Bh,057h,018h ; mov edx, dword ptr [edi + 0x18]
db 0DDh,0D8h ; fstp st(0)
db 068h,02Ah,01h,00h,00h ; push 0x12a
db 052h ; push edx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
db 0D9h,05h ; fld dword ptr [0x858b8c]
dd offset unk_858b8c
db 08Bh,0C8h ; mov ecx, eax
db 083h,0C4h,08h ; add esp, 8
db 03Bh,0CBh ; cmp ecx, ebx
je near ptr loc_664176
loc_663f4c:
db 0D8h,051h,020h ; fcom dword ptr [ecx + 0x20]
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,05h ; test ah, 5
jp near ptr loc_664176
db 0D9h,041h,028h ; fld dword ptr [ecx + 0x28]
db 0D9h,041h,020h ; fld dword ptr [ecx + 0x20]
db 0D8h,0E1h ; fsub st(1)
db 0D8h,0DAh ; fcomp st(2)
db 0DFh,0E0h ; fnstsw ax
db 0DDh,0D8h ; fstp st(0)
db 0F6h,0C4h,041h ; test ah, 0x41
db 0DDh,0D8h ; fstp st(0)
jp near ptr loc_664178
db 08Bh,04Eh,010h ; mov ecx, dword ptr [esi + 0x10]
db 0D9h,081h,08Ch,00h,00h,00h ; fld dword ptr [ecx + 0x8c]
db 08Bh,046h,014h ; mov eax, dword ptr [esi + 0x14]
db 03Bh,0C3h ; cmp eax, ebx
db 0D8h,0Dh ; fmul dword ptr [0x858b38]
dd offset unk_858b38
db 0C7h,044h,024h,028h,00h,00h,00h,00h ; mov dword ptr [esp + 0x28], 0
db 0C7h,044h,024h,02Ch,00h,00h,00h,00h ; mov dword ptr [esp + 0x2c], 0
db 0D9h,05Ch,024h,030h ; fstp dword ptr [esp + 0x30]
je short loc_663fe5
db 083h,0F8h,02h ; cmp eax, 2
je short loc_663fe5
db 083h,0F8h,01h ; cmp eax, 1
je short loc_663fd8
db 083h,0F8h,03h ; cmp eax, 3
je short loc_663fd8
db 083h,0F8h,04h ; cmp eax, 4
jne short loc_663fc3
db 08Bh,041h,014h ; mov eax, dword ptr [ecx + 0x14]
db 0D9h,040h,018h ; fld dword ptr [eax + 0x18]
db 0D9h,0E0h ; fchs 
db 0D9h,040h,014h ; fld dword ptr [eax + 0x14]
db 0D9h,0E0h ; fchs 
db 0D9h,040h,010h ; fld dword ptr [eax + 0x10]
jmp short loc_663ff4
loc_663fc3:
db 083h,0F8h,05h ; cmp eax, 5
jne short loc_664010
db 08Bh,041h,014h ; mov eax, dword ptr [ecx + 0x14]
db 083h,0C0h,010h ; add eax, 0x10
db 08Bh,018h ; mov ebx, dword ptr [eax]
db 08Bh,050h,04h ; mov edx, dword ptr [eax + 4]
db 08Bh,040h,08h ; mov eax, dword ptr [eax + 8]
jmp short loc_66401c
loc_663fd8:
db 08Bh,041h,014h ; mov eax, dword ptr [ecx + 0x14]
db 08Bh,018h ; mov ebx, dword ptr [eax]
db 08Bh,050h,04h ; mov edx, dword ptr [eax + 4]
db 08Bh,040h,08h ; mov eax, dword ptr [eax + 8]
jmp short loc_66401c
loc_663fe5:
db 08Bh,041h,014h ; mov eax, dword ptr [ecx + 0x14]
db 0D9h,040h,08h ; fld dword ptr [eax + 8]
fchs
db 0D9h,040h,04h ; fld dword ptr [eax + 4]
db 0D9h,0E0h ; fchs 
db 0D9h,00h ; fld dword ptr [eax]
loc_663ff4:
db 0D9h,0E0h ; fchs 
db 0D9h,05Ch,024h,01Ch ; fstp dword ptr [esp + 0x1c]
db 08Bh,05Ch,024h,01Ch ; mov ebx, dword ptr [esp + 0x1c]
db 0D9h,05Ch,024h,020h ; fstp dword ptr [esp + 0x20]
db 08Bh,054h,024h,020h ; mov edx, dword ptr [esp + 0x20]
db 0D9h,05Ch,024h,024h ; fstp dword ptr [esp + 0x24]
db 08Bh,044h,024h,024h ; mov eax, dword ptr [esp + 0x24]
jmp short loc_66401c
loc_664010:
db 08Bh,044h,024h,030h ; mov eax, dword ptr [esp + 0x30]
db 08Bh,054h,024h,02Ch ; mov edx, dword ptr [esp + 0x2c]
db 08Bh,05Ch,024h,028h ; mov ebx, dword ptr [esp + 0x28]
loc_66401c:
db 083h,0ECh,0Ch ; sub esp, 0xc
db 08Bh,0ECh ; mov ebp, esp
db 089h,05Dh,00h ; mov dword ptr [ebp], ebx
db 089h,055h,04h ; mov dword ptr [ebp + 4], edx
db 08Bh,054h,024h,034h ; mov edx, dword ptr [esp + 0x34]
db 089h,045h,08h ; mov dword ptr [ebp + 8], eax
db 083h,0ECh,0Ch ; sub esp, 0xc
db 08Bh,0C4h ; mov eax, esp
db 089h,010h ; mov dword ptr [eax], edx
db 08Bh,054h,024h,044h ; mov edx, dword ptr [esp + 0x44]
db 089h,050h,04h ; mov dword ptr [eax + 4], edx
db 08Bh,054h,024h,048h ; mov edx, dword ptr [esp + 0x48]
db 089h,050h,08h ; mov dword ptr [eax + 8], edx
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
db 08Bh,046h,010h ; mov eax, dword ptr [esi + 0x10]
db 08Bh,088h,0C0h,04h,00h,00h ; mov ecx, dword ptr [eax + 0x4c0]
db 068h,020h,04Eh,00h,00h ; push 0x4e20
db 06Ah,0Bh ; push 0xb
db 089h,04Ch,024h,018h ; mov dword ptr [esp + 0x18], ecx
db 050h ; push eax
db 08Dh,04Ch,024h,040h ; lea ecx, [esp + 0x40]
call near ptr _ZN16CTaskSimpleFightC2EP7CEntityij
db 08Bh,047h,014h ; mov eax, dword ptr [edi + 0x14]
db 0BBh,09h,00h,00h,00h ; mov ebx, 9
db 050h ; push eax
db 08Dh,04Ch,024h,060h ; lea ecx, [esp + 0x60]
db 089h,09Ch,024h,0B0h,00h,00h,00h ; mov dword ptr [esp + 0xb0], ebx
call near ptr _ZN7CMatrixC2ERKS_
db 0D9h,084h,024h,08Ch,00h,00h,00h ; fld dword ptr [esp + 0x8c]
db 08Bh,047h,014h ; mov eax, dword ptr [edi + 0x14]
db 0D8h,040h,010h ; fadd dword ptr [eax + 0x10]
db 068h,00h,00h,00h,03Fh ; push 0x3f000000
db 08Dh,04Ch,024h,038h ; lea ecx, [esp + 0x38]
db 0C6h,084h,024h,0B0h,00h,00h,00h,0Ah ; mov byte ptr [esp + 0xb0], 0xa
db 0D9h,09Ch,024h,090h,00h,00h,00h ; fstp dword ptr [esp + 0x90]
db 0D9h,084h,024h,094h,00h,00h,00h ; fld dword ptr [esp + 0x94]
db 0D8h,040h,014h ; fadd dword ptr [eax + 0x14]
db 0D9h,09Ch,024h,094h,00h,00h,00h ; fstp dword ptr [esp + 0x94]
db 0D9h,084h,024h,098h,00h,00h,00h ; fld dword ptr [esp + 0x98]
db 0D8h,040h,018h ; fadd dword ptr [eax + 0x18]
db 0D9h,09Ch,024h,098h,00h,00h,00h ; fstp dword ptr [esp + 0x98]
call near ptr sub_61d5f0
db 08Bh,04Eh,010h ; mov ecx, dword ptr [esi + 0x10]
push 0
db 06Ah,00h ; push 0
db 06Ah,00h ; push 0
db 0C6h,044h,024h,064h,04h ; mov byte ptr [esp + 0x64], 4
db 0C6h,044h,024h,065h,01h ; mov byte ptr [esp + 0x65], 1
db 0C6h,044h,024h,067h,0Bh ; mov byte ptr [esp + 0x67], 0xb
db 08Bh,069h,014h ; mov ebp, dword ptr [ecx + 0x14]
db 068h ; push 0xb9acd0
dd offset unk_b9acd0
call near ptr _ZN7CEntity11GetColModelEv
db 050h ; push eax
db 055h ; push ebp
db 08Dh,054h,024h,074h ; lea edx, [esp + 0x74]
db 068h ; push 0xc17824
dd offset unk_c17824
db 052h ; push edx
call near ptr sub_4185c0
db 083h,0C4h,020h ; add esp, 0x20
db 085h,0C0h ; test eax, eax
jle short loc_664131
db 066h,0Fh,0B6h,0Dh ; movzx cx, byte ptr [0xb9acf4]
dd offset unk_b9acf4
db 08Bh,056h,010h ; mov edx, dword ptr [esi + 0x10]
db 033h,0C0h ; xor eax, eax
db 0A0h ; mov al, byte ptr [0xb9acf3]
dd offset unk_b9acf3
db 050h ; push eax
db 051h ; push ecx
db 068h ; push 0xb9ace0
dd offset unk_b9ace0
db 068h ; push 0xb9acd0
dd offset unk_b9acd0
db 052h ; push edx
db 057h ; push edi
db 08Dh,04Ch,024h,04Ch ; lea ecx, [esp + 0x4c]
call near ptr _ZN16CTaskSimpleFight11FightHitCarEP4CPedP8CVehicleR7CVectorS5_sh
loc_664131:
db 08Bh,046h,010h ; mov eax, dword ptr [esi + 0x10]
db 08Bh,04Ch,024h,010h ; mov ecx, dword ptr [esp + 0x10]
db 089h,088h,0C0h,04h,00h,00h ; mov dword ptr [eax + 0x4c0], ecx
db 08Bh,04Eh,010h ; mov ecx, dword ptr [esi + 0x10]
db 06Ah,00h ; push 0
db 06Ah,06Ch ; push 0x6c
db 081h,0C1h,038h,01h,00h,00h ; add ecx, 0x138
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
db 08Dh,04Ch,024h,05Ch ; lea ecx, [esp + 0x5c]
db 088h,09Ch,024h,0ACh,00h,00h,00h ; mov byte ptr [esp + 0xac], bl
call near ptr _ZN7CMatrixD2Ev
db 08Dh,04Ch,024h,034h ; lea ecx, [esp + 0x34]
db 0C7h,084h,024h,0ACh,00h,00h,00h,0FFh,0FFh,0FFh,0FFh ; mov dword ptr [esp + 0xac], 0xffffffff
call near ptr _ZN16CTaskSimpleFightD2Ev
jmp short loc_664178
loc_664176:
db 0DDh,0D8h ; fstp st(0)
loc_664178:
db 08Bh,046h,08h ; mov eax, dword ptr [esi + 8]
loc_66417b:
db 08Bh,08Ch,024h,0A4h,00h,00h,00h ; mov ecx, dword ptr [esp + 0xa4]
db 05Fh ; pop edi
db 05Eh ; pop esi
db 05Dh ; pop ebp
db 064h,089h,0Dh,00h,00h,00h,00h ; mov dword ptr fs:[0], ecx
db 05Bh ; pop ebx
db 081h,0C4h,0A0h,00h,00h,00h ; add esp, 0xa0
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
