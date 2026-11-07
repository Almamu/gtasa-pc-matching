.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
public CEventCarUndriveable__m14
public _ZNK19CEventCarUpsideDown10AffectsPedEv
public loc_4b1df3
public loc_4b1e19
.text segment byte public use32 'CODE'
CEventCarUndriveable__m14:
_ZNK19CEventCarUpsideDown10AffectsPedEv:
push esi
mov esi, dword ptr [esp + 8]
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4b1e19
test dword ptr [esi + 0478h], 020000h
je short loc_4b1e19
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_4b1e19
cmp byte ptr [esi + 0484h], 2
jne short loc_4b1df3
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je short loc_4b1e19
cmp dword ptr [eax + 0590h], 5
je short loc_4b1e19
loc_4b1df3:
mov eax, dword ptr [esi + 058Ch]
mov eax, dword ptr [eax + 0590h]
cmp eax, 9
je short loc_4b1e19
cmp eax, 2
je short loc_4b1e19
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
setne al
pop esi
ret 4
loc_4b1e19:
xor al, al
pop esi
ret 4
db 090h
.text ends
end
