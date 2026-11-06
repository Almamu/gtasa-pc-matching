.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CPedIntelligence11GetTaskHoldEb:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CEntity14GetBoundCentreEv:near
extern fZero:byte
extern sub_50d590:near
extern unk_8ccb8c:byte
extern unk_9655a0:byte
extern unk_9655dc:byte
extern unk_b992bc:byte
public sub_415320
public loc_415390
public loc_41547f
public loc_415488
public loc_415494
.text segment byte public use32 'CODE'
sub_415320:
sub esp, 018h
mov eax, dword ptr [esp + 020h]
fld dword ptr ds:[unk_8ccb8c]
mov ecx, dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_8ccb8c]
mov edx, dword ptr [esp + 028h]
and eax, 0Fh
shl eax, 4
fstp dword ptr [esp + 020h]
and ecx, 0Fh
add eax, ecx
lea eax, [eax + eax*2]
push ebx
lea eax, [eax*4 + unk_b992bc]
push edi
mov edi, dword ptr [eax]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 0Ch], ecx
mov dword ptr [esp + 010h], edx
lea ecx, [esp + 8]
xor bl, bl
mov dword ptr [esp + 8], eax
mov dword ptr [esp + 010h], 0
call near ptr _ZN7CVector9NormaliseEv
test edi, edi
je near ptr loc_415494
push esi
jmp short loc_415390
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_415390:
mov esi, dword ptr [edi]
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
cmp word ptr [esi + 02Ch], ax
je near ptr loc_415488
mov word ptr [esi + 02Ch], ax
mov eax, dword ptr [esi + 01Ch]
shr eax, 7
test al, 1
je near ptr loc_415488
cmp dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], esi
je near ptr loc_415488
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_415488
lea ecx, [esp + 018h]
push ecx
mov ecx, esi
call near ptr _ZNK7CEntity14GetBoundCentreEv
mov ecx, dword ptr [esp + 030h]
fld dword ptr [ecx]
fsub dword ptr [eax]
fld dword ptr [ecx + 4]
fsub dword ptr [eax + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fcomp dword ptr [esp + 02Ch]
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp near ptr loc_415488
push esi
call near ptr sub_50d590
fcomp dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 041h
jp short loc_415488
mov eax, dword ptr ds:[unk_9655dc]
lea eax, [eax*4 + unk_9655a0]
push eax
mov ecx, esi
mov dword ptr [eax], esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
inc dword ptr ds:[unk_9655dc]
mov ecx, dword ptr [esi + 047Ch]
push 0
call near ptr _ZNK16CPedIntelligence11GetTaskHoldEb
test eax, eax
je short loc_41547f
mov ecx, dword ptr [eax + 8]
test ecx, ecx
je short loc_41547f
mov eax, dword ptr [ecx + 01Ch]
mov edx, eax
shr edx, 7
test dl, 1
je short loc_41547f
and eax, 0FFFFFF7Fh
mov dword ptr [ecx + 01Ch], eax
mov eax, dword ptr ds:[unk_9655dc]
lea eax, [eax*4 + unk_9655a0]
push eax
mov dword ptr [eax], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
inc dword ptr ds:[unk_9655dc]
loc_41547f:
and dword ptr [esi + 01Ch], 0FFFFFF7Fh
mov bl, 1
loc_415488:
mov edi, dword ptr [edi + 4]
test edi, edi
jne near ptr loc_415390
pop esi
loc_415494:
pop edi
mov al, bl
pop ebx
add esp, 018h
ret
db 090h,090h,090h,090h
.text ends
end
