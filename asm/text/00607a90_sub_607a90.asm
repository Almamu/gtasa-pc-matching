.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?getInstance@CDecisionMakerMgr@@SAPAV1@@Z:near
extern _ZN10CGameLogic17LaRiotsActiveHereEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CPedType10GetPedFlagEi:near
extern _ZNK13CAcquaintance16GetAcquaintancesEi:near
extern _ZNK4CPed7IsAliveEv:near
extern sub_5f1c40:near
extern sub_603af0:near
extern sub_6042b0:near
extern sub_607560:near
extern unk_c0b034:byte
public sub_607a90
public loc_607ac0
public loc_607af9
public loc_607afc
public loc_607b08
public loc_607b0b
public loc_607b76
public loc_607b8f
public loc_607b9a
public loc_607ba1
public loc_607bae
public loc_607bd8
public loc_607bdf
public loc_607bfa
public loc_607c3a
public loc_607c52
public loc_607c5f
public loc_607c63
public loc_607c70
public loc_607c80
public loc_607cab
public loc_607cad
public loc_607ce2
public loc_607ceb
.text segment byte public use32 'CODE'
sub_607a90:
sub esp, 06Ch
mov eax, dword ptr [esp + 080h]
push ebx
push ebp
push esi
xor esi, esi
mov dword ptr [eax], esi
cmp dword ptr [esp + 088h], esi
push edi
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 010h], esi
jle near ptr loc_607c70
jmp short loc_607ac0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_607ac0:
mov ecx, dword ptr [esp + 088h]
mov ebp, dword ptr [ecx + esi*4]
inc esi
test ebp, ebp
mov dword ptr [esp + 014h], esi
je near ptr loc_607c63
mov ecx, ebp
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_607c63
mov edi, dword ptr [esp + 080h]
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
je short loc_607af9
add ecx, 030h
jmp short loc_607afc
loc_607af9:
lea ecx, [edi + 4]
loc_607afc:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_607b08
add eax, 030h
jmp short loc_607b0b
loc_607b08:
lea eax, [ebp + 4]
loc_607b0b:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 024h]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [esp + 020h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_c0b034]
fnstsw ax
test ah, 041h
je short loc_607b76
mov ecx, dword ptr [edi + 046Ch]
mov eax, 0100h
db 085h,0C8h ; test eax, ecx
jne short loc_607b76
test dword ptr [ebp + 046Ch], eax
je near ptr loc_607c63
loc_607b76:
mov eax, dword ptr [esp + 084h]
xor bl, bl
cmp eax, -1
jne short loc_607b8f
cmp dword ptr [ebp + 0598h], 6
jne short loc_607b8f
mov bl, 1
loc_607b8f:
test bl, bl
mov esi, 4
jne short loc_607bfa
jmp short loc_607ba1
loc_607b9a:
mov eax, dword ptr [esp + 084h]
loc_607ba1:
test esi, esi
jl short loc_607bdf
cmp eax, -1
je short loc_607bae
cmp eax, esi
jne short loc_607bd8
loc_607bae:
push esi
lea ecx, [edi + 04E0h]
call near ptr _ZNK13CAcquaintance16GetAcquaintancesEi
mov edi, eax
mov eax, dword ptr [ebp + 0598h]
push eax
call near ptr _ZN8CPedType10GetPedFlagEi
add esp, 4
db 085h,0C7h ; test edi, eax
mov edi, dword ptr [esp + 080h]
je short loc_607bd8
mov bl, 1
loc_607bd8:
dec esi
test bl, bl
je short loc_607b9a
jmp short loc_607bfa
loc_607bdf:
test bl, bl
jne short loc_607bfa
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je short loc_607c5f
push ebp
push edi
call near ptr sub_603af0
add esp, 8
test al, al
je short loc_607c5f
loc_607bfa:
cmp dword ptr [ebp + 0598h], 6
je short loc_607c52
mov dword ptr [esp + 028h], 024h
mov dword ptr [esp + 02Ch], 025h
mov dword ptr [esp + 030h], 027h
mov dword ptr [esp + 034h], 028h
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je short loc_607c3a
push ebp
push edi
call near ptr sub_603af0
add esp, 8
test al, al
jne short loc_607c52
loc_607c3a:
push 5
lea edx, [esp + 02Ch]
push edx
push edi
call near ptr ?getInstance@CDecisionMakerMgr@@SAPAV1@@Z
mov ecx, eax
call near ptr sub_6042b0
test al, al
je short loc_607c5f
loc_607c52:
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + eax*4 + 03Ch], ebp
inc eax
mov dword ptr [esp + 010h], eax
loc_607c5f:
mov esi, dword ptr [esp + 014h]
loc_607c63:
cmp esi, dword ptr [esp + 08Ch]
jl near ptr loc_607ac0
loc_607c70:
mov eax, dword ptr [esp + 010h]
or edi, 0FFFFFFFFh
xor ebp, ebp
test eax, eax
jle short loc_607ceb
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_607c80:
cmp edi, 4
je short loc_607ce2
mov ebx, dword ptr [esp + 080h]
mov ecx, dword ptr [ebx + 046Ch]
mov esi, dword ptr [esp + ebp*4 + 03Ch]
mov eax, 0100h
db 085h,0C8h ; test eax, ecx
jne short loc_607cab
test dword ptr [esi + 046Ch], eax
jne short loc_607cab
mov al, 1
jmp short loc_607cad
loc_607cab:
xor al, al
loc_607cad:
push eax
push esi
push ebx
call near ptr sub_5f1c40
add esp, 0Ch
test al, al
je short loc_607ce2
mov eax, dword ptr [esp + 094h]
mov ecx, dword ptr [esp + 090h]
mov edx, dword ptr [esp + 084h]
push eax
push ecx
mov ecx, dword ptr [esp + 020h]
push esi
push edi
push edx
push ebx
call near ptr sub_607560
mov edi, eax
loc_607ce2:
mov eax, dword ptr [esp + 010h]
inc ebp
cmp ebp, eax
jl short loc_607c80
loc_607ceb:
pop edi
pop esi
pop ebp
pop ebx
add esp, 06Ch
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
