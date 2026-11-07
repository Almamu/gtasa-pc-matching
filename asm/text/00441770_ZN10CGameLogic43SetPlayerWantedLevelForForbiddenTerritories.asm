.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z16FindPlayerWantedi:near
extern _ZN10CGameLogic21IsPointWithinLineAreaEP7CVectoriS0_:near
extern _ZN10CPlayerPed14SetWantedLevelEi:near
extern _ZN6CStats12GetStatValueEt:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern fOne:byte
extern fZero:byte
extern AreaLasVegas:byte
extern AreaSanFran:byte
extern unk_858f4c:byte
public _ZN10CGameLogic43SetPlayerWantedLevelForForbiddenTerritoriesEb
public loc_44178c
public loc_4417e4
public loc_4417e6
public loc_441864
public loc_4418d8
.text segment byte public use32 'CODE'
_ZN10CGameLogic43SetPlayerWantedLevelForForbiddenTerritoriesEb:
sub esp, 0Ch
push ebx
mov bl, byte ptr [esp + 014h]
test bl, bl
jne short loc_44178c
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and eax, 01Fh
cmp al, 012h
jne near ptr loc_4418d8
loc_44178c:
lea ecx, [esp + 4]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 8]
fcomp dword ptr ds:[unk_858f4c]
add esp, 8
fnstsw ax
test ah, 041h
je near ptr loc_4418d8
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 047Ch]
add esp, 4
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
jne near ptr loc_4418d8
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 4
test eax, eax
je short loc_4417e4
mov eax, dword ptr [eax]
jmp short loc_4417e6
loc_4417e4:
xor eax, eax
loc_4417e6:
cmp dword ptr [eax + 02Ch], 4
jge near ptr loc_4418d8
push 0B5h
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr ds:[fOne]
add esp, 4
fnstsw ax
test ah, 041h
jp short loc_441864
lea edx, [esp + 4]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax]
push ecx
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
push 0Ah
push offset AreaLasVegas
mov dword ptr [ecx + 8], eax
call near ptr _ZN10CGameLogic21IsPointWithinLineAreaEP7CVectoriS0_
add esp, 014h
test al, al
je short loc_441864
push 4
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr _ZN10CPlayerPed14SetWantedLevelEi
test bl, bl
je short loc_441864
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov dword ptr [eax + 0Ch], 0
loc_441864:
push 0B5h
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 041h
jp short loc_4418d8
lea ecx, [esp + 4]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
push ecx
mov ecx, dword ptr [eax]
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
push 9
push offset AreaSanFran
mov dword ptr [edx + 8], eax
call near ptr _ZN10CGameLogic21IsPointWithinLineAreaEP7CVectoriS0_
add esp, 014h
test al, al
je short loc_4418d8
push 4
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr _ZN10CPlayerPed14SetWantedLevelEi
test bl, bl
je short loc_4418d8
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov dword ptr [eax + 0Ch], 0
loc_4418d8:
pop ebx
add esp, 0Ch
ret
db 090h,090h,090h
.text ends
end
