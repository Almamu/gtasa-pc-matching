.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__OperatorMinus:near
extern _Z13FindPlayerPedi:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern fZero:byte
extern sub_5448b0:near
extern sub_5f7f40:near
extern sub_605550:near
extern unk_b7cee6:byte
extern unk_c0b034:byte
public _ZNK12CEventDamage10AffectsPedEP4CPed
public loc_4b35bd
public loc_4b35ce
public loc_4b35d9
public loc_4b35ff
public loc_4b3611
public loc_4b3668
public loc_4b36a2
public loc_4b36e8
public loc_4b371b
public loc_4b375e
public loc_4b37c6
public loc_4b37d5
public loc_4b37d8
public loc_4b383d
public loc_4b3873
public loc_4b38c2
public loc_4b38c4
.text segment byte public use32 'CODE'
_ZNK12CEventDamage10AffectsPedEP4CPed:
sub esp, 0Ch
push esi
mov esi, ecx
mov al, byte ptr [esi + 042h]
test al, al
je short loc_4b35bd
mov al, byte ptr [esi + 043h]
test al, al
jne short loc_4b35bd
mov al, 1
pop esi
add esp, 0Ch
ret 4
loc_4b35bd:
push ebx
push edi
mov edi, dword ptr [esp + 01Ch]
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
jne short loc_4b35d9
loc_4b35ce:
pop edi
pop ebx
xor al, al
pop esi
add esp, 0Ch
ret 4
loc_4b35d9:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
jne short loc_4b35ff
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov cl, byte ptr [eax + 034h]
add esp, 4
test cl, 010h
je short loc_4b35ce
loc_4b35ff:
cmp dword ptr [esi + 01Ch], 035h
jne short loc_4b3611
test dword ptr [edi + 0470h], 0100000h
je short loc_4b35ce
loc_4b3611:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
mov ebx, 8
jne short loc_4b3668
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_4b3668
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne short loc_4b3668
cmp dword ptr [eax + 0598h], ebx
jne short loc_4b3668
cmp dword ptr [esi + 01Ch], 010h
jl short loc_4b3668
mov eax, dword ptr [eax + 047Ch]
push 03E8h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je near ptr loc_4b35ce
cmp dword ptr [eax + 010h], edi
jne near ptr loc_4b35ce
loc_4b3668:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
jne short loc_4b36a2
movzx edx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul edx, edx, 0190h
mov al, byte ptr [edx + unk_b7cee6]
test al, al
je short loc_4b36a2
mov eax, dword ptr [esi + 01Ch]
cmp eax, 012h
je near ptr loc_4b35ce
cmp eax, 025h
je near ptr loc_4b35ce
loc_4b36a2:
test dword ptr [edi + 040h], 0400000h
je short loc_4b36e8
mov eax, dword ptr [esi]
push ebp
mov ecx, esi
call dword ptr [eax + 028h]
push -1
mov ebp, eax
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp ebp, eax
pop ebp
je short loc_4b36e8
mov eax, dword ptr [esi + 01Ch]
cmp eax, 035h
je short loc_4b36e8
cmp eax, 033h
je short loc_4b36e8
fld dword ptr [edi + 0540h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_4b35ce
loc_4b36e8:
test byte ptr [edi + 0478h], 1
je short loc_4b371b
mov ecx, dword ptr [esi + 01Ch]
push 1
push ecx
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
add esp, 8
cmp ecx, 1
jne short loc_4b371b
mov eax, dword ptr [esi + 020h]
cmp eax, 3
je near ptr loc_4b35ce
cmp eax, 4
je near ptr loc_4b35ce
loc_4b371b:
mov cl, byte ptr [esi + 0Ch]
test cl, cl
jne near ptr loc_4b383d
cmp dword ptr [esi + 01Ch], 017h
jne short loc_4b375e
mov eax, dword ptr [esi + 014h]
test eax, eax
je near ptr loc_4b35ce
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_4b35ce
test byte ptr [esi + 025h], bl
je near ptr loc_4b35ce
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je near ptr loc_4b35ce
loc_4b375e:
test cl, cl
jne near ptr loc_4b383d
mov eax, dword ptr [esi + 014h]
test eax, eax
je near ptr loc_4b383d
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_4b383d
mov eax, dword ptr [eax + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je near ptr loc_4b383d
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [edx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0403h
jne near ptr loc_4b383d
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4b37c6
lea edx, [edi + 4]
loc_4b37c6:
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4b37d5
lea eax, [ecx + 030h]
jmp short loc_4b37d8
loc_4b37d5:
add eax, 4
loc_4b37d8:
push edx
push eax
lea ecx, [esp + 014h]
call near ptr CVector__OperatorMinus
lea ecx, [esp + 0Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [edi + 047Ch]
push 0
push eax
call near ptr sub_605550
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jnp near ptr loc_4b35ce
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 014h]
add eax, 010h
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_c0b034]
fnstsw ax
test ah, 5
jnp near ptr loc_4b35ce
loc_4b383d:
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_4b3873
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_4b3873
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4b3873
mov eax, dword ptr [esi + 014h]
push eax
push edi
call near ptr sub_5f7f40
add esp, 8
test al, al
je short loc_4b3873
cmp dword ptr [esi + 01Ch], 033h
jne near ptr loc_4b35ce
loc_4b3873:
mov ecx, dword ptr [esi + 01Ch]
push 0
push ecx
mov ecx, edi
call near ptr sub_5448b0
test al, al
mov eax, dword ptr [esi + 01Ch]
setne bl
cmp eax, 036h
jne short loc_4b38c4
test dword ptr [edi + 040h], 0100000h
jne short loc_4b38c2
mov eax, dword ptr [edi + 0FCh]
test eax, eax
jne short loc_4b38c2
fld dword ptr [edi + 0540h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4b38c4
mov ecx, dword ptr [edi + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_4b38c4
loc_4b38c2:
xor bl, bl
loc_4b38c4:
pop edi
mov al, bl
pop ebx
pop esi
add esp, 0Ch
ret 4
db 090h
.text ends
end
