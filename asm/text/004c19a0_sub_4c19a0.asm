.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexCarDriveMissionFleeScene@@QAE@PAVCVehicle@@@Z:near
extern ??0CTaskComplexUseClosestFreeScriptedAttractor@@QAE@XZ:near
extern ??0CTaskComplexUseClosestFreeScriptedAttractorRun@@QAE@XZ:near
extern ??0CTaskComplexUseClosestFreeScriptedAttractorSprint@@QAE@XZ:near
extern ??0CTaskSimpleCower@@QAE@XZ:near
extern _ZN21CTaskSimpleGunControlC2EP7CEntityPK7CVectorS4_asi:near
extern ??0CTaskSimpleHandsUp@@QAE@H@Z:near
extern CTaskComplexFleeEntity__ctor:near
extern CTaskComplexSeekEntityAiming__ctor:near
extern CTaskComplexSmartFleeEntity__ctor:near
extern CTask_86E518__constructor:near
extern CTask_86F7F0__constructor:near
extern CVector__Magnitude:near
extern CVector__Sub:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN15CTaskSimpleDuckC2Ehts:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab:near
extern _ZN24CTaskComplexKillCriminalC2EP4CPedb:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN26CTaskComplexCarDriveWanderC2EP8CVehicleif:near
extern _ZN32CTaskComplexKillPedOnFootStealthC2EP4CPed:near
extern _ZN5CTasknwEj:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence11GetTaskDuckEb:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK8CVehicle8IsDriverEPK4CPed:near
extern _eh_handler_4c19a0:near
extern sub_4abea0:near
extern sub_4bc3e0:near
extern unk_858c80:byte
extern unk_86f660:byte
extern unk_86f664:byte
extern unk_86f668:byte
extern unk_86f674:byte
extern unk_86f678:byte
extern unk_86f684:byte
extern unk_86f688:byte
extern unk_86f68c:byte
extern unk_c17900:byte
extern unk_c18ce4:byte
extern unk_c18cec:byte
extern unk_c18cf0:byte
public sub_4c19a0
public loc_4c1a13
public loc_4c1a1b
public loc_4c1a41
public loc_4c1a6c
public loc_4c1a96
public loc_4c1ac0
public loc_4c1b14
public loc_4c1b43
public loc_4c1b96
public loc_4c1be0
public loc_4c1c37
public loc_4c1c7d
public loc_4c1cbe
public loc_4c1cc0
public loc_4c1cea
public loc_4c1d32
public loc_4c1d4d
public loc_4c1d6b
public loc_4c1d98
public loc_4c1dca
public loc_4c1e1d
public loc_4c1e38
public loc_4c1e74
public loc_4c1ebb
public loc_4c1eed
public loc_4c1f40
public loc_4c1f5b
public loc_4c1f9d
public loc_4c1fcc
public loc_4c1fe7
public loc_4c2024
public loc_4c2040
public loc_4c206a
public loc_4c20b2
public loc_4c20c8
public loc_4c20fa
public loc_4c212f
public loc_4c2164
public loc_4c2228
public loc_4c222c
public loc_4c2239
public loc_4c2245
public loc_4c2248
public loc_4c22a5
public loc_4c22d0
public loc_4c231e
public loc_4c232f
public loc_4c2363
public loc_4c2365
public loc_4c2399
public loc_4c239b
public loc_4c23ea
public loc_4c23fd
public loc_4c2418
public loc_4c241a
public def_4C1A0C
public jpt_4C1A0C
public loc_4c2450
public jpt_4C1D64
public loc_4c2558
.text segment byte public use32 'CODE'
sub_4c19a0:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_4c19a0
push eax
mov dword ptr fs:[0], esp
sub esp, 010h
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 030h]
mov esi, dword ptr [edi + 014h]
xor ebx, ebx
cmp esi, ebx
mov ebp, ecx
db 0Fh,084h,04Eh,0Ah,00h,00h ; je 0x4c241d
movsx eax, word ptr [edi + 0Eh]
cmp eax, 039Fh
db 0Fh,08Fh,06Fh,03h,00h,00h ; jg 0x4c1d4d
db 0Fh,084h,04Eh,03h,00h,00h ; je 0x4c1d32
cmp eax, 019Dh
db 0Fh,08Fh,054h,01h,00h,00h ; jg 0x4c1b43
db 0Fh,084h,01Fh,01h,00h,00h ; je 0x4c1b14
sub eax, 0C8h
cmp eax, 0D4h
db 0Fh,087h,018h,0Ah,00h,00h ; ja 0x4c241d
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x4c2450]
dd offset loc_4c2450
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4c2434]
dd offset jpt_4C1A0C
loc_4c1a13:
mov dword ptr [ebp + 024h], ebx
db 0E9h,02h,0Ah,00h,00h ; jmp 0x4c241d
loc_4c1a1b:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], ebx
db 0Fh,084h,0E3h,09h,00h,00h ; je 0x4c2418
mov ecx, eax
call near ptr ??0CTaskSimpleCower@@QAE@XZ
db 0E9h,0D9h,09h,00h,00h ; jmp 0x4c241a
loc_4c1a41:
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 016h
db 0Fh,084h,0B9h,09h,00h,00h ; je 0x4c2418
push ebx
mov ecx, eax
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractor@@QAE@XZ
db 0E9h,0AEh,09h,00h,00h ; jmp 0x4c241a
loc_4c1a6c:
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 017h
db 0Fh,084h,08Eh,09h,00h,00h ; je 0x4c2418
mov ecx, eax
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractorRun@@QAE@XZ
db 0E9h,084h,09h,00h,00h ; jmp 0x4c241a
loc_4c1a96:
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 018h
db 0Fh,084h,064h,09h,00h,00h ; je 0x4c2418
mov ecx, eax
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractorSprint@@QAE@XZ
db 0E9h,05Ah,09h,00h,00h ; jmp 0x4c241a
loc_4c1ac0:
mov ecx, dword ptr [ebp]
mov eax, dword ptr [ecx + 047Ch]
movsx esi, byte ptr [eax + 0D0h]
cmp esi, ebx
db 0Fh,08Ch,045h,09h,00h,00h ; jl 0x4c241d
mov edx, esi
shl edx, 6
cmp dword ptr [edx + unk_c17900], ebx
db 0Fh,084h,034h,09h,00h,00h ; je 0x4c241d
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 01Ah
db 0Fh,084h,011h,09h,00h,00h ; je 0x4c2418
push esi
mov ecx, eax
call near ptr CTask_86E518__constructor
db 0E9h,06h,09h,00h,00h ; jmp 0x4c241a
loc_4c1b14:
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 2
db 0Fh,084h,0E6h,08h,00h,00h ; je 0x4c2418
push 01388h
mov ecx, eax
call near ptr ??0CTaskSimpleHandsUp@@QAE@H@Z
db 0E9h,0D7h,08h,00h,00h ; jmp 0x4c241a
loc_4c1b43:
cmp eax, 02C0h
jg near ptr loc_4c1c37
je near ptr loc_4c1be0
sub eax, 019Fh
je short loc_4c1b96
sub eax, 0Ch
db 0Fh,085h,0B9h,08h,00h,00h ; jne 0x4c241d
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 1
db 0Fh,084h,096h,08h,00h,00h ; je 0x4c2418
push -1
push 0967Fh
push ebx
mov ecx, eax
call near ptr _ZN15CTaskSimpleDuckC2Ehts
db 0E9h,084h,08h,00h,00h ; jmp 0x4c241a
loc_4c1b96:
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax + 047Ch]
push 1
call near ptr _ZNK16CPedIntelligence11GetTaskDuckEb
test eax, eax
db 0Fh,085h,06Fh,08h,00h,00h ; jne 0x4c241d
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 3
db 0Fh,084h,04Ch,08h,00h,00h ; je 0x4c2418
push -1
push 01388h
push ebx
mov ecx, eax
call near ptr _ZN15CTaskSimpleDuckC2Ehts
db 0E9h,03Ah,08h,00h,00h ; jmp 0x4c241a
loc_4c1be0:
mov eax, dword ptr [ebp]
cmp dword ptr [eax + 058Ch], ebx
db 0Fh,084h,02Eh,08h,00h,00h ; je 0x4c241d
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
db 0Fh,084h,01Fh,08h,00h,00h ; je 0x4c241d
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 024h
db 0Fh,084h,0FCh,07h,00h,00h ; je 0x4c2418
mov ecx, dword ptr [ebp]
mov edx, dword ptr [ecx + 058Ch]
push 1
push ebx
push ebx
push ebx
push edx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
db 0E9h,0E3h,07h,00h,00h ; jmp 0x4c241a
loc_4c1c37:
sub eax, 038Dh
je near ptr loc_4c1cea
sub eax, 2
db 0Fh,085h,0D2h,07h,00h,00h ; jne 0x4c241d
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax + 0478h]
test ch, 8
je short loc_4c1c7d
cmp dword ptr [esi + 0598h], 6
jne short loc_4c1c7d
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 014h
db 0E9h,0EDh,03h,00h,00h ; jmp 0x4c206a
loc_4c1c7d:
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 015h
je short loc_4c1cbe
mov edx, dword ptr ds:[unk_c18cf0]
mov ecx, dword ptr ds:[unk_86f678]
push edx
mov edx, dword ptr ds:[unk_86f674]
push ecx
mov ecx, dword ptr ds:[unk_c18cec]
push edx
push ecx
push ebx
push esi
mov ecx, eax
call near ptr CTaskComplexSmartFleeEntity__ctor
jmp short loc_4c1cc0
loc_4c1cbe:
xor eax, eax
loc_4c1cc0:
mov dword ptr [ebp + 024h], eax
mov edx, dword ptr [edi]
mov ecx, edi
mov dword ptr [esp + 028h], 0FFFFFFFFh
call dword ptr [edx + 4]
cmp eax, 025h
db 0Fh,085h,042h,07h,00h,00h ; jne 0x4c241d
mov eax, dword ptr [ebp + 024h]
mov dword ptr [eax + 030h], 4
db 0E9h,033h,07h,00h,00h ; jmp 0x4c241d
loc_4c1cea:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 013h
db 0Fh,084h,010h,07h,00h,00h ; je 0x4c2418
mov ecx, dword ptr ds:[unk_86f668]
mov edx, dword ptr ds:[unk_86f664]
push ecx
mov ecx, dword ptr ds:[unk_86f660]
push edx
mov edx, dword ptr ds:[unk_c18ce4]
push ecx
push edx
push ebx
push esi
mov ecx, eax
call near ptr CTaskComplexFleeEntity__ctor
db 0E9h,0E8h,06h,00h,00h ; jmp 0x4c241a
loc_4c1d32:
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 01Eh
db 0E9h,01Dh,03h,00h,00h ; jmp 0x4c206a
loc_4c1d4d:
sub eax, 03A5h
cmp eax, 0ACh
db 0Fh,087h,0C0h,06h,00h,00h ; ja 0x4c241d
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x4c2558]
dd offset loc_4c2558
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x4c2528]
dd offset jpt_4C1D64
loc_4c1d6b:
mov eax, dword ptr [ebp]
push edi
push esi
push eax
call near ptr sub_4bc3e0
add esp, 0Ch
test al, al
je short loc_4c1d98
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 4
jmp near ptr loc_4c2024
loc_4c1d98:
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax + 0478h]
test ch, 8
je short loc_4c1dca
cmp dword ptr [esi + 0598h], 6
jne short loc_4c1dca
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 5
jmp near ptr loc_4c206a
loc_4c1dca:
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_4c1e1d
mov ecx, dword ptr [eax + 058Ch]
cmp ecx, ebx
je short loc_4c1e1d
push eax
call near ptr _ZNK8CVehicle8IsDriverEPK4CPed
test al, al
je short loc_4c1e1d
push 02Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 6
je near ptr loc_4c2418
mov edx, dword ptr [ebp]
mov ecx, dword ptr [edx + 058Ch]
push ecx
mov ecx, eax
call near ptr ??0CTaskComplexCarDriveMissionFleeScene@@QAE@PAVCVehicle@@@Z
jmp near ptr loc_4c241a
loc_4c1e1d:
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 7
jmp near ptr loc_4c20c8
loc_4c1e38:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
db 0Fh,085h,0CCh,0FBh,0FFh,0FFh ; jne 0x4c1a13
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 8
je near ptr loc_4c2418
push 1
push esi
mov ecx, eax
call near ptr _ZN24CTaskComplexKillCriminalC2EP4CPedb
jmp near ptr loc_4c241a
loc_4c1e74:
mov edx, dword ptr [ebp]
push edi
push esi
push edx
call near ptr sub_4bc3e0
add esp, 0Ch
test al, al
je short loc_4c1ebb
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 9
je near ptr loc_4c2418
push 1
push ebx
push ebx
push ebx
push 02710h
push esi
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp near ptr loc_4c241a
loc_4c1ebb:
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax + 0478h]
test ch, 8
je short loc_4c1eed
cmp dword ptr [esi + 0598h], 6
jne short loc_4c1eed
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 0Ah
jmp near ptr loc_4c206a
loc_4c1eed:
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_4c1f40
mov ecx, dword ptr [eax + 058Ch]
cmp ecx, ebx
je short loc_4c1f40
push eax
call near ptr _ZNK8CVehicle8IsDriverEPK4CPed
test al, al
je short loc_4c1f40
push 02Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 0Bh
je near ptr loc_4c2418
mov edx, dword ptr [ebp]
mov ecx, dword ptr [edx + 058Ch]
push ecx
mov ecx, eax
call near ptr ??0CTaskComplexCarDriveMissionFleeScene@@QAE@PAVCVehicle@@@Z
jmp near ptr loc_4c241a
loc_4c1f40:
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 0Ch
jmp near ptr loc_4c20c8
loc_4c1f5b:
mov edx, dword ptr [ebp]
push edi
push esi
push edx
call near ptr sub_4bc3e0
add esp, 0Ch
test al, al
mov eax, dword ptr [ebp]
je short loc_4c1f9d
mov ecx, dword ptr [eax + 046Ch]
or ecx, 0200000h
push 038h
mov dword ptr [eax + 046Ch], ecx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 0Dh
jmp near ptr loc_4c2024
loc_4c1f9d:
mov ecx, dword ptr [eax + 0478h]
test ch, 8
je short loc_4c1fcc
cmp dword ptr [esi + 0598h], 6
jne short loc_4c1fcc
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 0Eh
jmp near ptr loc_4c206a
loc_4c1fcc:
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 0Fh
jmp near ptr loc_4c20c8
loc_4c1fe7:
mov edx, dword ptr [ebp]
push edi
push esi
push edx
call near ptr sub_4bc3e0
add esp, 0Ch
test al, al
mov eax, dword ptr [ebp]
je short loc_4c2040
mov ecx, dword ptr [eax + 046Ch]
or ecx, 0400000h
push 038h
mov dword ptr [eax + 046Ch], ecx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 010h
loc_4c2024:
cmp eax, ebx
je near ptr loc_4c2418
push 1
push ebx
push ebx
push ebx
push -1
push esi
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp near ptr loc_4c241a
loc_4c2040:
mov ecx, dword ptr [eax + 0478h]
test ch, 8
je short loc_4c20b2
cmp dword ptr [esi + 0598h], 6
jne short loc_4c20b2
push 054h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 011h
loc_4c206a:
cmp eax, ebx
je near ptr loc_4c2418
mov ecx, dword ptr ds:[unk_c18cf0]
mov edx, dword ptr ds:[unk_86f678]
push ecx
mov ecx, dword ptr ds:[unk_86f68c]
push edx
mov edx, dword ptr ds:[unk_86f688]
push ecx
mov ecx, dword ptr ds:[unk_86f684]
push edx
mov edx, dword ptr ds:[unk_86f674]
push ecx
mov ecx, dword ptr ds:[unk_c18cec]
push edx
push ecx
push 1
push esi
mov ecx, eax
call near ptr CTask_86F7F0__constructor
jmp near ptr loc_4c241a
loc_4c20b2:
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 012h
loc_4c20c8:
cmp eax, ebx
je near ptr loc_4c2418
mov edx, dword ptr ds:[unk_c18cf0]
mov ecx, dword ptr ds:[unk_86f678]
push edx
mov edx, dword ptr ds:[unk_86f674]
push ecx
mov ecx, dword ptr ds:[unk_c18cec]
push edx
push ecx
push ebx
push esi
mov ecx, eax
call near ptr CTaskComplexSmartFleeEntity__ctor
jmp near ptr loc_4c241a
loc_4c20fa:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 019h
je near ptr loc_4c2418
push 02710h
push 1
push ebx
push ebx
push ebx
push esi
mov ecx, eax
call near ptr _ZN21CTaskSimpleGunControlC2EP7CEntityPK7CVectorS4_asi
jmp near ptr loc_4c241a
loc_4c212f:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 01Bh
je near ptr loc_4c2418
push 040A00000h
push 041200000h
push esi
mov ecx, eax
call near ptr CTaskComplexSeekEntityAiming__ctor
jmp near ptr loc_4c241a
loc_4c2164:
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je near ptr def_4C1A0C
mov ecx, dword ptr [eax + 058Ch]
cmp ecx, ebx
je near ptr def_4C1A0C
cmp eax, dword ptr [ecx + 0460h]
je near ptr def_4C1A0C
mov eax, dword ptr [eax + 047Ch]
push 02C5h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je near ptr def_4C1A0C
mov eax, dword ptr [ebp]
movsx edx, byte ptr [eax + 0718h]
imul edx, edx, 01Ch
mov eax, dword ptr [edx + eax*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
add esp, 8
cmp ecx, 1
jne near ptr def_4C1A0C
mov eax, dword ptr [ebp]
movsx ecx, byte ptr [eax + 0718h]
imul ecx, ecx, 01Ch
mov eax, dword ptr [ecx + eax*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov edx, dword ptr [eax + 4]
mov edi, dword ptr [ebp]
mov ecx, dword ptr [edi + 047Ch]
add esp, 8
mov dword ptr [esp + 030h], edx
call near ptr sub_4abea0
fadd dword ptr ds:[unk_858c80]
fld dword ptr [esp + 030h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4c2228
mov eax, dword ptr [esp + 030h]
fstp st(0)
mov dword ptr [esp + 030h], eax
jmp short loc_4c222c
loc_4c2228:
fstp dword ptr [esp + 030h]
loc_4c222c:
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_4c2239
lea ecx, [edi + 4]
loc_4c2239:
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_4c2245
add eax, 030h
jmp short loc_4c2248
loc_4c2245:
lea eax, [esi + 4]
loc_4c2248:
push ecx
push eax
lea ecx, [esp + 01Ch]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 014h]
call near ptr CVector__Magnitude
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 5
db 0Fh,08Ah,0A4h,0F7h,0FFh,0FFh ; jp 0x4c1a13
push 044h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 01Ch
je near ptr loc_4c2418
mov edx, dword ptr [esp + 030h]
push ebx
push 8
push 05Ah
push edx
push ebx
push esi
mov ecx, eax
call near ptr _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab
jmp near ptr loc_4c241a
loc_4c22a5:
push 048h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 01Dh
je near ptr loc_4c2418
push esi
mov ecx, eax
call near ptr _ZN32CTaskComplexKillPedOnFootStealthC2EP4CPed
jmp near ptr loc_4c241a
loc_4c22d0:
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 01Fh
je short loc_4c231e
mov ecx, dword ptr ds:[unk_c18cf0]
mov edx, dword ptr ds:[unk_86f678]
push ecx
mov ecx, dword ptr ds:[unk_86f674]
push edx
mov edx, dword ptr ds:[unk_c18cec]
push ecx
push edx
push ebx
push esi
mov ecx, eax
call near ptr CTaskComplexSmartFleeEntity__ctor
mov dword ptr [ebp + 024h], eax
mov dword ptr [eax + 030h], 4
jmp near ptr def_4C1A0C
loc_4c231e:
xor eax, eax
mov dword ptr [ebp + 024h], eax
mov dword ptr [eax + 030h], 4
jmp near ptr def_4C1A0C
loc_4c232f:
mov eax, dword ptr [ebp]
cmp dword ptr [eax + 058Ch], ebx
je near ptr loc_4c23fd
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
cmp eax, ebx
mov dword ptr [esp + 028h], 020h
je short loc_4c2363
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov edi, eax
jmp short loc_4c2365
loc_4c2363:
xor edi, edi
loc_4c2365:
or ebx, 0FFFFFFFFh
push 038h
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 028h], 021h
je short loc_4c2399
push 1
push 0
push 0
push 0
push ebx
push esi
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_4c239b
loc_4c2399:
xor eax, eax
loc_4c239b:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 024h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 028h], 022h
je short loc_4c23ea
mov ecx, dword ptr [ebp]
mov edx, dword ptr [ecx + 058Ch]
push 041200000h
push 0
push edx
mov ecx, eax
call near ptr _ZN26CTaskComplexCarDriveWanderC2EP8CVehicleif
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov dword ptr [ebp + 024h], edi
jmp short def_4C1A0C
loc_4c23ea:
xor eax, eax
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov dword ptr [ebp + 024h], edi
jmp short def_4C1A0C
loc_4c23fd:
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 028h], 023h
jmp near ptr loc_4c2024
loc_4c2418:
xor eax, eax
loc_4c241a:
mov dword ptr [ebp + 024h], eax
def_4C1A0C:
mov ecx, dword ptr [esp + 020h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 01Ch
ret 0Ch
mov edi, edi
jpt_4C1A0C:
dd offset loc_4c1a13
dd offset loc_4c1ac0
dd offset loc_4c1a41
dd offset loc_4c1a6c
dd offset loc_4c1a96
dd offset loc_4c1a1b
dd offset def_4C1A0C
loc_4c2450:
db 00h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,01h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,02h,06h,06h,03h,04h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h,06h
db 06h,06h,06h,06h,05h,08Dh,049h,00h
jpt_4C1D64:
dd offset loc_4c212f
dd offset loc_4c22d0
dd offset loc_4c1d6b
dd offset loc_4c20fa
dd offset loc_4c2164
dd offset loc_4c1e74
dd offset loc_4c1f5b
dd offset loc_4c22a5
dd offset loc_4c1fe7
dd offset loc_4c232f
dd offset loc_4c1e38
dd offset def_4C1A0C
loc_4c2558:
db 00h,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,01h,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,02h,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,03h,0Bh,04h,05h,06h,0Bh,0Bh,0Bh,07h
db 08h,09h,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh
db 0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Bh,0Ah,090h,090h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
