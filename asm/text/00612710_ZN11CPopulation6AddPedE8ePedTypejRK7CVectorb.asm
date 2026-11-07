.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CEventSexyPed__ctor:near
extern CEventSexyPed__dtor:near
extern _Z13FindPlayerPedi:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CCivilianPedC2E8ePedTypej:near
extern _ZN12CTaskManager7SetTaskEP5CTaskib:near
extern _ZN13CEmergencyPedC2Ejj:near
extern _ZN18CTaskComplexWanderC2Eih:near
extern _ZN21CEventAcquaintancePedC2EP4CPed:near
extern _ZN21CEventAcquaintancePedD2Ev:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN4CPed16SetCurrentWeaponEi:near
extern _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej:near
extern _ZN4CPednwEj:near
extern _ZN5CTasknwEj:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CCopPedC2E8eCopType:near
extern _ZTV25CEventAcquaintancePedHate:byte
extern _eh_handler_612710:near
extern _rand:near
extern random:near
extern sub_673d00:near
extern unk_96913e:byte
extern unk_969140:byte
extern unk_96915c:byte
extern unk_96915d:byte
extern unk_c091f4:byte
extern unk_c091f8:byte
extern unk_c091fc:byte
public _ZN11CPopulation6AddPedE8ePedTypejRK7CVectorb
public loc_612749
public loc_612777
public loc_612779
public loc_612797
public loc_6127b0
public loc_6127b7
public loc_6127be
public loc_6127c5
public loc_6127cc
public def_6127A9
public loc_6127df
public loc_612807
public loc_612843
public loc_612881
public loc_6128bf
public loc_6128ed
public loc_6128ef
public loc_61290c
public loc_61294f
public loc_61295e
public loc_612964
public loc_612968
public loc_61298d
public loc_6129c3
public def_612742
public loc_6129d5
public loc_6129f9
public loc_612a02
public loc_612a68
public loc_612a6a
public loc_612ab2
public loc_612ab4
public loc_612acd
public loc_612aec
public loc_612b5e
public loc_612b90
public loc_612bbf
public loc_612bcb
public loc_612bce
public loc_612c03
public loc_612c0b
public loc_612c0d
public loc_612c65
public loc_612c66
public jpt_612742
public loc_612c98
public jpt_6127A9
.text segment byte public use32 'CODE'
_ZN11CPopulation6AddPedE8ePedTypejRK7CVectorb:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_612710
push eax
mov dword ptr fs:[0], esp
sub esp, 030h
push ebx
mov ebx, dword ptr [esp + 044h]
lea eax, [ebx - 4]
cmp eax, 01Bh
push esi
push edi
db 0Fh,087h,096h,02h,00h,00h ; ja 0x6129d1
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x612c98]
dd offset loc_612c98
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x612c7c]
dd offset jpt_612742
loc_612749:
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 04Ch], eax
test eax, eax
mov dword ptr [esp + 044h], 0
je short loc_612777
mov ecx, dword ptr [esp + 050h]
push ecx
push ebx
mov ecx, eax
call near ptr _ZN12CCivilianPedC2E8ePedTypej
mov esi, eax
jmp short loc_612779
loc_612777:
xor esi, esi
loc_612779:
mov al, byte ptr ds:[unk_969140]
test al, al
mov dword ptr [esp + 044h], 0FFFFFFFFh
jne short loc_612797
mov al, byte ptr ds:[unk_96913e]
test al, al
db 0Fh,084h,03Eh,02h,00h,00h ; je 0x6129d5
loc_612797:
call near ptr _rand
cdq
mov ecx, 5
idiv ecx
cmp edx, 4
db 077h,02Ah ; ja 0x6127d3
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x612cb4]
dd offset jpt_6127A9
loc_6127b0:
mov edi, 016h
jmp short loc_6127df
loc_6127b7:
mov edi, 5
jmp short loc_6127df
loc_6127be:
mov edi, 019h
jmp short loc_6127df
loc_6127c5:
mov edi, 01Fh
jmp short loc_6127df
loc_6127cc:
mov edi, 023h
jmp short loc_6127df
def_6127A9:
mov edi, dword ptr [esp + 058h]
test edi, edi
je near ptr loc_6129d5
loc_6127df:
push 061A9h
push edi
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 1
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov edx, dword ptr [eax + 014h]
add esp, 8
push edx
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponEi
jmp near ptr loc_6129d5
loc_612807:
push 07C4h
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 04Ch], eax
test eax, eax
mov dword ptr [esp + 044h], 1
je near ptr loc_6129c3
mov ecx, dword ptr [esp + 050h]
push ecx
mov ecx, eax
call near ptr _ZN7CCopPedC2E8eCopType
mov dword ptr [esp + 044h], 0FFFFFFFFh
mov esi, eax
jmp near ptr loc_6129d5
loc_612843:
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 04Ch], eax
test eax, eax
mov dword ptr [esp + 044h], 2
je near ptr loc_6129c3
mov edx, dword ptr [esp + 050h]
push edx
push 012h
mov ecx, eax
call near ptr _ZN13CEmergencyPedC2Ejj
mov dword ptr [esp + 044h], 0FFFFFFFFh
mov esi, eax
jmp near ptr loc_6129d5
loc_612881:
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 04Ch], eax
test eax, eax
mov dword ptr [esp + 044h], 3
je near ptr loc_6129c3
mov ecx, dword ptr [esp + 050h]
push ecx
push 013h
mov ecx, eax
call near ptr _ZN13CEmergencyPedC2Ejj
mov dword ptr [esp + 044h], 0FFFFFFFFh
mov esi, eax
jmp near ptr loc_6129d5
loc_6128bf:
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 04Ch], eax
test eax, eax
mov dword ptr [esp + 044h], 4
je short loc_6128ed
mov edx, dword ptr [esp + 050h]
push edx
push ebx
mov ecx, eax
call near ptr _ZN12CCivilianPedC2E8ePedTypej
mov esi, eax
jmp short loc_6128ef
loc_6128ed:
xor esi, esi
loc_6128ef:
mov al, byte ptr ds:[unk_96915c]
test al, al
mov dword ptr [esp + 044h], 0FFFFFFFFh
je short loc_61290c
cmp ebx, 0Dh
jne short loc_61290c
mov edi, 8
jmp short loc_612968
loc_61290c:
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 021h
jge near ptr loc_6129d5
push 064h
push 0
call near ptr random
lea ecx, [ebx - 7]
shl ecx, 4
mov edi, dword ptr [ecx + unk_c091fc]
add esp, 8
test edi, edi
je short loc_61294f
cmp eax, 021h
jl short loc_61295e
cmp eax, 042h
jge short loc_612964
mov edi, dword ptr [ecx + unk_c091f8]
jmp short loc_612964
loc_61294f:
mov edi, dword ptr [ecx + unk_c091f8]
test edi, edi
je short loc_61295e
cmp eax, 032h
jge short loc_612964
loc_61295e:
mov edi, dword ptr [ecx + unk_c091f4]
loc_612964:
test edi, edi
je short loc_6129d5
loc_612968:
push 061A9h
push edi
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 1
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov eax, dword ptr [eax + 014h]
add esp, 8
push eax
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponEi
jmp short loc_6129d5
loc_61298d:
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 04Ch], eax
test eax, eax
mov dword ptr [esp + 044h], 5
je short loc_6129c3
mov ecx, dword ptr [esp + 050h]
push ecx
push ebx
mov ecx, eax
call near ptr _ZN12CCivilianPedC2E8ePedTypej
mov dword ptr [esp + 044h], 0FFFFFFFFh
mov esi, eax
jmp short loc_6129d5
loc_6129c3:
xor eax, eax
mov dword ptr [esp + 044h], 0FFFFFFFFh
mov esi, eax
jmp short loc_6129d5
def_612742:
mov esi, dword ptr [esp + 058h]
loc_6129d5:
mov eax, dword ptr [esp + 054h]
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
fld dword ptr [eax]
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6129f9
fstp dword ptr [eax + 030h]
mov edx, dword ptr [esi + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_612a02
loc_6129f9:
fstp dword ptr [esi + 4]
fstp dword ptr [esi + 8]
fstp dword ptr [esi + 0Ch]
loc_612a02:
push 0
push 0
push 0
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
mov al, byte ptr [esp + 05Ch]
add esp, 4
test al, al
je near ptr loc_612c66
mov eax, dword ptr [esi + 0598h]
cmp eax, 6
push ebp
jne near ptr loc_612acd
push 050h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 05Ch], edi
test edi, edi
mov dword ptr [esp + 048h], 6
je short loc_612a68
push 8
push 0
call near ptr random
add esp, 8
push eax
push 4
mov ecx, edi
call near ptr _ZN18CTaskComplexWanderC2Eih
jmp short loc_612a6a
loc_612a68:
xor eax, eax
loc_612a6a:
mov ecx, dword ptr [esi + 047Ch]
push 0
push 3
or ebp, 0FFFFFFFFh
push eax
add ecx, 4
mov dword ptr [esp + 054h], ebp
call near ptr _ZN12CTaskManager7SetTaskEP5CTaskib
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 05Ch], eax
test eax, eax
mov dword ptr [esp + 048h], 7
je short loc_612ab2
push 041000000h
push 0
push 1
push 0
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_612ab4
loc_612ab2:
db 033h,0C0h ; xor eax, eax
loc_612ab4:
db 08Bh,08Eh,07Ch,04h,00h,00h ; mov ecx, dword ptr [esi + 0x47c]
db 06Ah,00h ; push 0
db 06Ah,04h ; push 4
db 050h ; push eax
db 083h,0C1h,04h ; add ecx, 4
db 089h,06Ch,024h,054h ; mov dword ptr [esp + 0x54], ebp
call near ptr _ZN12CTaskManager7SetTaskEP5CTaskib
jmp short loc_612aec
loc_612acd:
db 08Bh,0BEh,07Ch,04h,00h,00h ; mov edi, dword ptr [esi + 0x47c]
db 056h ; push esi
call near ptr sub_673d00
db 083h,0C4h,04h ; add esp, 4
db 06Ah,00h ; push 0
db 06Ah,04h ; push 4
db 050h ; push eax
db 08Dh,04Fh,04h ; lea ecx, [edi + 4]
call near ptr _ZN12CTaskManager7SetTaskEP5CTaskib
db 083h,0CDh,0FFh ; or ebp, 0xffffffff
loc_612aec:
db 0A0h ; mov al, byte ptr [0x96915d]
dd offset unk_96915d
db 084h,0C0h ; test al, al
je short loc_612b5e
db 083h,0FBh,016h ; cmp ebx, 0x16
jne short loc_612b5e
db 055h ; push ebp
call near ptr _Z13FindPlayerPedi
db 083h,0C4h,04h ; add esp, 4
db 050h ; push eax
db 08Dh,04Ch,024h,02Ch ; lea ecx, [esp + 0x2c]
call near ptr CEventSexyPed__ctor
db 08Bh,086h,07Ch,04h,00h,00h ; mov eax, dword ptr [esi + 0x47c]
db 06Ah,00h ; push 0
db 08Dh,04Ch,024h,02Ch ; lea ecx, [esp + 0x2c]
db 051h ; push ecx
db 08Dh,048h,068h ; lea ecx, [eax + 0x68]
db 0C7h,044h,024h,050h,08h,00h,00h,00h ; mov dword ptr [esp + 0x50], 8
db 066h,0C7h,044h,024h,03Eh,0BCh,04h ; mov word ptr [esp + 0x3e], 0x4bc
call near ptr _ZN11CEventGroup3AddER6CEventb
db 06Ah,0Eh ; push 0xe
db 06Ah,0Ah ; push 0xa
call near ptr random
db 083h,0C4h,08h ; add esp, 8
db 08Bh,0F8h ; mov edi, eax
db 06Ah,00h ; push 0
db 057h ; push edi
db 08Bh,0CEh ; mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
db 057h ; push edi
db 08Bh,0CEh ; mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
db 08Dh,04Ch,024h,028h ; lea ecx, [esp + 0x28]
db 089h,06Ch,024h,048h ; mov dword ptr [esp + 0x48], ebp
call near ptr CEventSexyPed__dtor
loc_612b5e:
db 0A0h ; mov al, byte ptr [0x96913e]
dd offset unk_96913e
db 084h,0C0h ; test al, al
je near ptr loc_612c65
db 0A1h ; mov eax, dword ptr [0xb74490]
dd offset _ZN6CPools11ms_pPedPoolE
db 08Bh,078h,08h ; mov edi, dword ptr [eax + 8]
db 033h,0EDh ; xor ebp, ebp
db 085h,0FFh ; test edi, edi
je near ptr loc_612c65
db 08Bh,050h,04h ; mov edx, dword ptr [eax + 4]
db 08Bh,0DFh ; mov ebx, edi
db 069h,0DBh,0C4h,07h,00h,00h ; imul ebx, ebx, 0x7c4
db 089h,054h,024h,05Ch ; mov dword ptr [esp + 0x5c], edx
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_612b90:
db 08Bh,044h,024h,05Ch ; mov eax, dword ptr [esp + 0x5c]
db 08Ah,04Ch,038h,0FFh ; mov cl, byte ptr [eax + edi - 1]
db 04Fh ; dec edi
db 081h,0EBh,0C4h,07h,00h,00h ; sub ebx, 0x7c4
db 084h,0C9h ; test cl, cl
js short loc_612c0d
db 0A1h ; mov eax, dword ptr [0xb74490]
dd offset _ZN6CPools11ms_pPedPoolE
db 08Bh,010h ; mov edx, dword ptr [eax]
db 03h,0D3h ; add edx, ebx
je short loc_612c0d
db 03Bh,0D6h ; cmp edx, esi
je short loc_612c0d
db 08Bh,042h,014h ; mov eax, dword ptr [edx + 0x14]
db 085h,0C0h ; test eax, eax
db 08Dh,048h,030h ; lea ecx, [eax + 0x30]
jne short loc_612bbf
db 08Dh,04Ah,04h ; lea ecx, [edx + 4]
loc_612bbf:
db 08Bh,046h,014h ; mov eax, dword ptr [esi + 0x14]
db 085h,0C0h ; test eax, eax
je short loc_612bcb
db 083h,0C0h,030h ; add eax, 0x30
jmp short loc_612bce
loc_612bcb:
db 08Dh,046h,04h ; lea eax, [esi + 4]
loc_612bce:
db 085h,0EDh ; test ebp, ebp
db 0D9h,040h,08h ; fld dword ptr [eax + 8]
db 0D8h,061h,08h ; fsub dword ptr [ecx + 8]
db 0D9h,040h,04h ; fld dword ptr [eax + 4]
db 0D8h,061h,04h ; fsub dword ptr [ecx + 4]
db 0D9h,00h ; fld dword ptr [eax]
db 0D8h,021h ; fsub dword ptr [ecx]
db 0D9h,0C0h ; fld st(0)
db 0D8h,0C9h ; fmul st(1)
db 0D9h,0C2h ; fld st(2)
db 0D8h,0CBh ; fmul st(3)
db 0DEh,0C1h ; faddp st(1)
db 0D9h,0C3h ; fld st(3)
db 0D8h,0CCh ; fmul st(4)
db 0DEh,0C1h ; faddp st(1)
db 0DDh,0DBh ; fstp st(3)
fstp st(0)
db 0DDh,0D8h ; fstp st(0)
je short loc_612c03
db 0D8h,054h,024h,050h ; fcom dword ptr [esp + 0x50]
db 0DFh,0E0h ; fnstsw ax
db 0F6h,0C4h,05h ; test ah, 5
jp short loc_612c0b
loc_612c03:
db 0D9h,05Ch,024h,050h ; fstp dword ptr [esp + 0x50]
db 08Bh,0EAh ; mov ebp, edx
jmp short loc_612c0d
loc_612c0b:
db 0DDh,0D8h ; fstp st(0)
loc_612c0d:
db 085h,0FFh ; test edi, edi
jne near ptr loc_612b90
db 085h,0EDh ; test ebp, ebp
je short loc_612c65
db 055h ; push ebp
db 08Dh,04Ch,024h,014h ; lea ecx, [esp + 0x14]
call near ptr _ZN21CEventAcquaintancePedC2EP4CPed
db 0BFh ; mov edi, 0x858e68
dd offset _ZTV25CEventAcquaintancePedHate
db 089h,07Ch,024h,010h ; mov dword ptr [esp + 0x10], edi
db 08Bh,086h,07Ch,04h,00h,00h ; mov eax, dword ptr [esi + 0x47c]
db 06Ah,00h ; push 0
db 08Dh,04Ch,024h,014h ; lea ecx, [esp + 0x14]
db 051h ; push ecx
db 08Dh,048h,068h ; lea ecx, [eax + 0x68]
db 0C7h,044h,024h,050h,09h,00h,00h,00h ; mov dword ptr [esp + 0x50], 9
db 066h,0C7h,044h,024h,026h,0E8h,03h ; mov word ptr [esp + 0x26], 0x3e8
call near ptr _ZN11CEventGroup3AddER6CEventb
db 08Dh,04Ch,024h,010h ; lea ecx, [esp + 0x10]
db 0C7h,044h,024h,048h,0FFh,0FFh,0FFh,0FFh ; mov dword ptr [esp + 0x48], 0xffffffff
db 089h,07Ch,024h,010h ; mov dword ptr [esp + 0x10], edi
call near ptr _ZN21CEventAcquaintancePedD2Ev
loc_612c65:
db 05Dh ; pop ebp
loc_612c66:
db 08Bh,04Ch,024h,03Ch ; mov ecx, dword ptr [esp + 0x3c]
db 05Fh ; pop edi
db 08Bh,0C6h ; mov eax, esi
db 05Eh ; pop esi
db 05Bh ; pop ebx
db 064h,089h,0Dh,00h,00h,00h,00h ; mov dword ptr fs:[0], ecx
db 083h,0C4h,03Ch ; add esp, 0x3c
db 0C3h ; ret 
db 08Bh,0FFh ; mov edi, edi
jpt_612742:
dd offset loc_612749
dd offset loc_612807
dd offset loc_6128bf
dd offset loc_61298d
dd offset loc_612843
dd offset loc_612881
dd offset def_612742
loc_612c98:
db 00h,00h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,03h,04h,05h
db 03h,06h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
jpt_6127A9:
dd offset loc_6127b0
dd offset loc_6127b7
dd offset loc_6127be
dd offset loc_6127c5
dd offset loc_6127cc
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
