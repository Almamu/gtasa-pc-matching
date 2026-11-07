.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern dummy_4B8CA0:near
extern sub_4b8cc0:near
extern unk_858f40:byte
extern unk_85ad28:byte
extern unk_86c8f4:byte
public CEventBuildingCollision__m14
public _ZNK23CEventBuildingCollision10AffectsPedEv
public loc_4ad086
public loc_4ad090
public loc_4ad0be
public loc_4ad161
public loc_4ad19f
.text segment byte public use32 'CODE'
CEventBuildingCollision__m14:
_ZNK23CEventBuildingCollision10AffectsPedEv:
sub esp, 0Ch
push esi
mov esi, dword ptr [esp + 014h]
push edi
mov edi, ecx
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4ad090
loc_4ad086:
pop edi
xor al, al
pop esi
add esp, 0Ch
ret 4
loc_4ad090:
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4ad086
cmp word ptr [edi + 0Eh], 1
je short loc_4ad086
fld dword ptr [edi + 020h]
fcomp dword ptr ds:[unk_86c8f4]
fnstsw ax
test ah, 041h
jne short loc_4ad0be
mov eax, dword ptr [edi + 014h]
test dword ptr [eax + 01Ch], 0400000h
je short loc_4ad086
loc_4ad0be:
mov eax, dword ptr [esi + 0FCh]
test eax, eax
jne short loc_4ad086
lea ecx, [edi + 018h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 010h], ecx
lea ecx, [esp + 8]
mov dword ptr [esp + 8], edx
mov dword ptr [esp + 0Ch], eax
mov dword ptr [esp + 010h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
mov eax, dword ptr [esi + 014h]
fmul dword ptr [eax + 014h]
add eax, 010h
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fst dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_85ad28]
fnstsw ax
test ah, 041h
je near ptr loc_4ad086
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 034h]
call near ptr sub_4b8cc0
cmp eax, 6
jne short loc_4ad161
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 038h]
call near ptr dummy_4B8CA0
mov edx, dword ptr [eax + 014h]
cmp edx, dword ptr [edi + 014h]
jne short loc_4ad161
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858f40]
fnstsw ax
test ah, 041h
je near ptr loc_4ad086
loc_4ad161:
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 034h]
call near ptr sub_4b8cc0
cmp eax, 03Ch
jne short loc_4ad19f
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 038h]
call near ptr dummy_4B8CA0
mov eax, dword ptr [eax + 014h]
cmp eax, dword ptr [edi + 014h]
jne short loc_4ad19f
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858f40]
fnstsw ax
test ah, 041h
je near ptr loc_4ad086
loc_4ad19f:
mov eax, dword ptr [esi + 047Ch]
push 010Bh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne near ptr loc_4ad086
mov esi, dword ptr [esi + 047Ch]
lea ecx, [esi + 034h]
call near ptr sub_4b8cc0
cmp eax, 01Fh
pop edi
setne al
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
