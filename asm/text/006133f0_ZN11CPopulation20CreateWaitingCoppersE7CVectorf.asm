.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPathFind__FindNthNodeClosestToCoors:near
extern ThePaths:byte
extern _Z13FindPlayerPedi:near
extern _ZN10CStreaming21GetDefaultCopCarModelEj:near
extern _ZN11CAutomobile19PlaceOnRoadProperlyEv:near
extern _ZN11CAutomobileC2Eihh:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN16CPedIntelligence7ProcessEv:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN4CPed10GiveWeaponE11eWeaponTypejb:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN4CPednwEj:near
extern _ZN5CTasknwEj:near
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CCopPedC2E8eCopType:near
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle:near
extern _ZN8CVehiclenwEj:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK8CVehicle9UsesSirenEv:near
extern _eh_handler_6133f0:near
extern _rand:near
extern dummy_4241A0:near
extern fOne:byte
extern unk_858c48:byte
extern unk_858c7c:byte
extern unk_858cc4:byte
extern unk_859000:byte
extern unk_96f854:byte
extern vector_constructor_403D60:near
public _ZN11CPopulation20CreateWaitingCoppersE7CVectorf
public loc_613434
public loc_613436
public loc_61344a
public loc_613457
public loc_613464
public loc_613473
public loc_613482
public loc_61348c
public loc_613494
public loc_613499
public loc_613510
public loc_613551
public loc_6135cf
public loc_6135d8
public loc_6135e4
public loc_6135e7
public loc_61368a
public loc_613692
public loc_6136b6
public loc_6136c0
public loc_6136ca
public def_613443
public loc_6136d8
public loc_613839
public loc_61383b
public loc_613869
public loc_613872
public loc_6138d7
public loc_6138de
public loc_6138fb
public loc_6138fd
public loc_61391a
public loc_613952
public loc_613954
public loc_6139ae
public jpt_613443
.text segment byte public use32 'CODE'
_ZN11CPopulation20CreateWaitingCoppersE7CVectorf:
mov eax, dword ptr fs:[0]
fld dword ptr [esp + 0Ch]
fadd dword ptr ds:[fOne]
push -1
push offset _eh_handler_6133f0
push eax
mov dword ptr fs:[0], esp
fstp dword ptr [esp + 018h]
sub esp, 074h
push ebx
push ebp
push esi
push edi
push -1
xor ebx, ebx
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 4
test eax, eax
je short loc_613434
mov eax, dword ptr [eax]
jmp short loc_613436
loc_613434:
xor eax, eax
loc_613436:
mov eax, dword ptr [eax + 02Ch]
dec eax
cmp eax, 5
db 0Fh,087h,08Bh,02h,00h,00h ; ja 0x6136ce
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6139e4]
dd offset jpt_613443
loc_61344a:
mov dword ptr [esp + 014h], 1
jmp near ptr loc_6136ca
loc_613457:
mov dword ptr [esp + 014h], 2
jmp near ptr loc_6136ca
loc_613464:
mov dword ptr [esp + 014h], 4
mov ebp, 1
jmp short loc_613499
loc_613473:
mov dword ptr [esp + 014h], 5
mov ebp, 1
jmp short loc_613499
loc_613482:
mov dword ptr [esp + 014h], 6
jmp short loc_613494
loc_61348c:
mov dword ptr [esp + 014h], 7
loc_613494:
mov ebp, 2
loc_613499:
push 1
call near ptr _ZN10CStreaming21GetDefaultCopCarModelEj
mov ebx, eax
add esp, 4
test ebx, ebx
jle near ptr loc_6136ca
push offset dummy_4241A0
push 3
push 4
lea eax, [esp + 06Ch]
push eax
call near ptr vector_constructor_403D60
mov eax, dword ptr [esp + 094h]
lea ecx, [esp + 064h]
push ecx
mov ecx, dword ptr [esp + 09Ch]
push 1
push 0
push 3
push 0
push 0
push 041F00000h
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0C8h]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 054h]
push ecx
mov ecx, offset ThePaths
mov dword ptr [edx + 8], eax
call near ptr CPathFind__FindNthNodeClosestToCoors
mov edx, dword ptr [eax]
mov dword ptr [esp + 060h], edx
xor edi, edi
nop
loc_613510:
xor esi, esi
cmp ebp, esi
je near ptr loc_6136c0
db 066h,081h,07Ch,0BCh,060h,0FFh,0FFh ; cmp word ptr [esp + edi*4 + 0x60], 0xffff
je near ptr loc_6136c0
push 0988h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 028h], eax
cmp eax, esi
mov dword ptr [esp + 08Ch], esi
je short loc_613551
push 1
push 1
push ebx
mov ecx, eax
call near ptr _ZN11CAutomobileC2Eihh
mov esi, eax
loc_613551:
mov al, byte ptr [esi + 036h]
and al, 7
or al, 020h
mov byte ptr [esi + 036h], al
mov eax, dword ptr [esp + edi*4 + 060h]
movzx ecx, ax
mov edx, dword ptr [ecx*4 + unk_96f854]
mov dword ptr [esp + 024h], eax
shr eax, 010h
imul eax, eax, 01Ch
movsx ecx, word ptr [eax + edx*1 + 0Ah]
add eax, edx
movsx edx, word ptr [eax + 0Ch]
mov dword ptr [esp + 024h], edx
movsx edx, word ptr [eax + 8]
fild dword ptr [esp + 024h]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 08Ch], 0FFFFFFFFh
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c48]
je short loc_6135cf
fstp dword ptr [eax + 030h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 034h]
mov ecx, dword ptr [esi + 014h]
fstp dword ptr [ecx + 038h]
jmp short loc_6135d8
loc_6135cf:
fstp dword ptr [esi + 4]
fstp dword ptr [esi + 8]
fstp dword ptr [esi + 0Ch]
loc_6135d8:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6135e4
add eax, 030h
jmp short loc_6135e7
loc_6135e4:
lea eax, [esi + 4]
loc_6135e7:
fld dword ptr [esp + 098h]
lea ecx, [esp + 03Ch]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 094h]
fsub dword ptr [eax]
mov dword ptr [esp + 044h], 0
fstp dword ptr [esp + 03Ch]
fstp dword ptr [esp + 040h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 03Ch]
add eax, 010h
mov dword ptr [eax], edx
mov ecx, dword ptr [esp + 040h]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [esp + 044h]
mov dword ptr [eax + 8], edx
fld dword ptr [esp + 040h]
mov eax, dword ptr [esp + 03Ch]
fchs
mov dword ptr [esp + 04Ch], eax
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 048h]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax], ecx
mov dword ptr [esp + 050h], 0
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN11CAutomobile19PlaceOnRoadProperlyEv
mov edx, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [edx + 010h]
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_613692
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_61368a
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_613692
loc_61368a:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_613692:
push esi
call near ptr _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle
add esp, 4
mov ecx, esi
call near ptr _ZNK8CVehicle9UsesSirenEv
test al, al
je short loc_6136b6
call near ptr _rand
test al, 1
je short loc_6136b6
or byte ptr [esi + 042Dh], 080h
loc_6136b6:
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
dec ebp
loc_6136c0:
inc edi
cmp edi, 3
jl near ptr loc_613510
loc_6136ca:
mov ebx, dword ptr [esp + 014h]
def_613443:
xor eax, eax
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], eax
loc_6136d8:
test ebx, ebx
je near ptr loc_6139ae
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 024h]
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 020h]
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
mov eax, dword ptr [esp + 094h]
mov dword ptr [esp + 030h], eax
fmul dword ptr ds:[unk_858c7c]
mov ecx, dword ptr [esp + 098h]
fild dword ptr [esp + 018h]
mov edx, dword ptr [esp + 09Ch]
push 0
push 0
fmul dword ptr ds:[unk_858cc4]
push 0
mov edi, 1
push edi
fsub dword ptr [esp + 030h]
push 0
push edi
mov dword ptr [esp + 04Ch], ecx
fmulp st(1), st(0)
push edi
lea eax, [esp + 04Ch]
fadd dword ptr [esp + 03Ch]
push eax
lea ecx, [esp + 0B4h]
fadd dword ptr [esp + 0C0h]
push ecx
mov dword ptr [esp + 05Ch], edx
fld st(0)
fsin
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 0B8h]
fstp dword ptr [esp + 054h]
fcos
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 058h]
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_6139ae
push 0
push 0
push edi
push edi
push 0
lea edx, [esp + 040h]
push edx
push edi
lea eax, [esp + 030h]
push eax
push edi
lea ecx, [esp + 054h]
push 03F800000h
push ecx
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 014h], 0
jne near ptr loc_6139ae
mov eax, dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 034h]
push 0
lea edx, [esp + 017h]
push edx
mov edx, dword ptr [esp + 038h]
push eax
push ecx
push edx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fadd dword ptr ds:[fOne]
mov al, byte ptr [esp + 027h]
add esp, 014h
test al, al
fstp dword ptr [esp + 038h]
je near ptr loc_6139ae
push 07C4h
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 08Ch], edi
je short loc_613839
push 0
mov ecx, eax
call near ptr _ZN7CCopPedC2E8eCopType
mov esi, eax
jmp short loc_61383b
loc_613839:
xor esi, esi
loc_61383b:
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 038h]
fld dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 030h]
or ebp, 0FFFFFFFFh
test eax, eax
mov dword ptr [esp + 08Ch], ebp
je short loc_613869
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_613872
loc_613869:
fstp dword ptr [esi + 8]
mov dword ptr [esi + 4], ecx
fstp dword ptr [esi + 0Ch]
loc_613872:
fld dword ptr [esp + 09Ch]
lea ecx, [esp + 054h]
fsub dword ptr [esp + 038h]
fld dword ptr [esp + 098h]
fsub dword ptr [esp + 034h]
fld dword ptr [esp + 094h]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 054h]
fstp dword ptr [esp + 058h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 054h]
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
fchs
fld dword ptr [esp + 058h]
fpatan
fst dword ptr [esi + 055Ch]
fst dword ptr [esi + 0558h]
fstp dword ptr [esp + 024h]
je short loc_6138d7
mov edx, dword ptr [esp + 024h]
push edx
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_6138de
loc_6138d7:
mov eax, dword ptr [esp + 024h]
mov dword ptr [esi + 010h], eax
loc_6138de:
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
push ebp
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 8
test eax, eax
je short loc_6138fb
mov eax, dword ptr [eax]
jmp short loc_6138fd
loc_6138fb:
xor eax, eax
loc_6138fd:
cmp dword ptr [eax + 02Ch], edi
jle short loc_61391a
push edi
push 07530h
push 016h
mov ecx, esi
call near ptr _ZN4CPed10GiveWeaponE11eWeaponTypejb
push 016h
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
loc_61391a:
push ebp
call near ptr _Z13FindPlayerPedi
push 038h
mov edi, eax
call near ptr _ZN5CTasknwEj
add esp, 8
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 08Ch], 2
je short loc_613952
push 2
push 0
push 0
push 0
push ebp
push edi
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_613954
loc_613952:
xor eax, eax
loc_613954:
mov cl, byte ptr [eax + 0Ch]
push 0
or cl, 030h
push eax
mov byte ptr [eax + 0Ch], cl
push 3
lea ecx, [esp + 078h]
mov dword ptr [esp + 098h], ebp
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 070h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 094h], 3
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZN16CPedIntelligence7ProcessEv
lea ecx, [esp + 06Ch]
dec ebx
mov dword ptr [esp + 08Ch], ebp
call near ptr _ZN19CEventScriptCommandD2Ev
loc_6139ae:
mov esi, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
inc esi
dec eax
cmp eax, -014h
mov dword ptr [esp + 018h], esi
mov dword ptr [esp + 01Ch], eax
jg near ptr loc_6136d8
mov ecx, dword ptr [esp + 084h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 080h
ret
mov edi, edi
jpt_613443:
dd offset loc_61344a
dd offset loc_613457
dd offset loc_613464
dd offset loc_613473
dd offset loc_613482
dd offset loc_61348c
nop
nop
nop
nop
.text ends
end
