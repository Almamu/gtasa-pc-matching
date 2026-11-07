.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed8IsPlayerEv:near
extern _max:near
extern _ZN28CPedDamageResponseCalculator21ms_fStealthKillDamageE:byte
extern sub_5f7f40:near
extern sub_601d10:near
extern unk_858b1c:byte
extern unk_85ad74:byte
public sub_4ad430
public loc_4ad449
public loc_4ad44b
public loc_4ad465
public loc_4ad471
public loc_4ad4c1
public loc_4ad4ef
public loc_4ad524
public loc_4ad541
.text segment byte public use32 'CODE'
sub_4ad430:
push ebx
push esi
mov esi, ecx
fld dword ptr [esi + 4]
push edi
fcomp dword ptr ds:[_ZN28CPedDamageResponseCalculator21ms_fStealthKillDamageE]
fnstsw ax
test ah, 044h
jp short loc_4ad449
mov bl, 1
jmp short loc_4ad44b
loc_4ad449:
xor bl, bl
loc_4ad44b:
mov edi, dword ptr [esp + 010h]
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4ad465
fld dword ptr [esi + 4]
fmul dword ptr ds:[unk_85ad74]
jmp short loc_4ad471
loc_4ad465:
mov eax, dword ptr [edi + 059Ch]
fld dword ptr [eax + 02Ch]
fmul dword ptr [esi + 4]
loc_4ad471:
mov ecx, dword ptr [esi]
fstp dword ptr [esi + 4]
test ecx, ecx
je short loc_4ad4c1
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_4ad4c1
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4ad4c1
mov eax, dword ptr [esi]
push eax
push edi
call near ptr sub_5f7f40
add esp, 8
test al, al
je near ptr loc_4ad541
mov eax, dword ptr [esi + 0Ch]
cmp eax, 033h
je near ptr loc_4ad541
cmp eax, 025h
je near ptr loc_4ad541
test bl, bl
jne near ptr loc_4ad541
jmp short loc_4ad524
loc_4ad4c1:
test edi, edi
je short loc_4ad4ef
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4ad4ef
mov eax, dword ptr [esi]
test eax, eax
je short loc_4ad541
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne short loc_4ad4ef
push eax
push edi
call near ptr sub_601d10
add esp, 8
test al, al
jne short loc_4ad524
loc_4ad4ef:
mov eax, dword ptr [esi]
test eax, eax
je short loc_4ad541
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 3
jne short loc_4ad541
cmp byte ptr [edi + 0484h], 2
jne short loc_4ad541
push eax
push edi
call near ptr sub_5f7f40
add esp, 8
test al, al
je short loc_4ad541
mov eax, dword ptr [esi + 0Ch]
cmp eax, 033h
je short loc_4ad541
cmp eax, 025h
je short loc_4ad541
loc_4ad524:
fld dword ptr [esi + 4]
push ecx
fmul dword ptr ds:[unk_858b1c]
fstp dword ptr [esp]
push 041480000h
call near ptr _max
fstp dword ptr [esi + 4]
add esp, 8
loc_4ad541:
pop edi
pop esi
pop ebx
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
