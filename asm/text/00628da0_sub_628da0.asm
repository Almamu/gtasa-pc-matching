.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleGunCtrl@@QAE@PAVCEntity@@PAURwV3D@@PAU3@EGH@Z:near
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern CTaskComplexMoveGoToPointAndStandStill__ctor:near
extern CTaskComplexMoveSeekEntity__ctor:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN23CTaskSimpleThrowControlC2EP7CEntityPK7CVector:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN5CTasknwEj:near
extern _eh_handler_628da0:near
extern unk_859e30:byte
extern unk_859e34:byte
extern unk_85bacc:byte
extern unk_86fc84:byte
extern unk_86fc88:byte
public sub_628da0
public loc_628e30
public loc_628e6a
public loc_628ec9
public loc_628f44
public loc_628f89
.text segment byte public use32 'CODE'
sub_628da0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_628da0
push eax
mov eax, dword ptr [esp + 010h]
cmp eax, 038Bh
mov dword ptr fs:[0], esp
push esi
push edi
mov edi, ecx
jg near ptr loc_628ec9
je near ptr loc_628e6a
cmp eax, 0CAh
je short loc_628e30
cmp eax, 0387h
jne near ptr loc_628f89
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 3
je near ptr loc_628f89
mov ecx, dword ptr ds:[unk_86fc88]
mov edx, dword ptr ds:[unk_86fc84]
push 0
push 0
push ecx
push edx
add edi, 020h
push edi
push 6
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 8
loc_628e30:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 2
je near ptr loc_628f89
push 064h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 8
loc_628e6a:
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 4
je near ptr loc_628f89
mov ecx, dword ptr ds:[unk_859e34]
mov edx, dword ptr ds:[unk_859e30]
push 1
push 1
push ecx
mov ecx, dword ptr ds:[unk_85bacc]
push edx
mov edx, dword ptr [edi + 010h]
push ecx
push 03E8h
push 0C350h
push edx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 8
loc_628ec9:
cmp eax, 03FCh
jne near ptr loc_628f89
mov ecx, dword ptr [esp + 01Ch]
movsx eax, byte ptr [ecx + 0718h]
imul eax, eax, 01Ch
mov esi, dword ptr [eax + ecx*1 + 05A0h]
lea eax, [eax + ecx*1 + 05A0h]
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push esi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax + 018h]
shr ecx, 8
add esp, 8
test cl, 1
je short loc_628f44
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_628f89
mov edx, dword ptr [edi + 010h]
push 0
push edx
mov ecx, eax
call near ptr _ZN23CTaskSimpleThrowControlC2EP7CEntityPK7CVector
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 8
loc_628f44:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 1
je short loc_628f89
mov ecx, dword ptr [edi + 010h]
push 01388h
push 5
push 3
push 0
push 0
push ecx
mov ecx, eax
call near ptr ??0CTaskSimpleGunCtrl@@QAE@PAVCEntity@@PAURwV3D@@PAU3@EGH@Z
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 8
loc_628f89:
mov ecx, dword ptr [esp + 8]
pop edi
xor eax, eax
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
db 090h,090h
.text ends
end
