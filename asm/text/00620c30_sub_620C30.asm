.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexFallAndGetUp__ctor:near
extern _ZN16CTaskSimpleBeHitC2EP4CPed14ePedPieceTypesii:near
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN5CTasknwEj:near
extern _ZTV15CTaskSimpleNone:byte
extern __ftol2:near
extern _eh_handler_620c30:near
public _sub_620C30
public loc_620cb9
public loc_620cf8
public loc_620d3a
public loc_620d95
public loc_620dde
.text segment byte public use32 'CODE'
_sub_620C30:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_620c30
push eax
mov eax, dword ptr [esp + 010h]
cmp eax, 03F0h
mov dword ptr fs:[0], esp
push esi
push edi
mov esi, ecx
jg near ptr loc_620dde
je near ptr loc_620d3a
sub eax, 0C8h
je near ptr loc_620cf8
sub eax, 8
jne near ptr loc_620dde
cmp dword ptr [esi + 01Ch], 2
push 018h
jne short loc_620cb9
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je near ptr loc_620dde
push 03E8h
push 0
push 01Ah
mov ecx, eax
call near ptr CTaskComplexFallAndGetUp__ctor
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 4
loc_620cb9:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 1
je near ptr loc_620dde
push 03E8h
push 0
push 014h
mov ecx, eax
call near ptr CTaskComplexFallAndGetUp__ctor
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 4
loc_620cf8:
push 8
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 4
je near ptr loc_620dde
mov ecx, esi
call near ptr _ZN11CTaskSimpleC2Ev
mov dword ptr [esi], offset _ZTV15CTaskSimpleNone
mov eax, esi
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 4
loc_620d3a:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_620d95
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 3
jne short loc_620d95
push 028h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 018h], edi
test edi, edi
mov dword ptr [esp + 010h], 2
je short loc_620dde
fld dword ptr [esi + 018h]
call near ptr __ftol2
mov ecx, dword ptr [esi + 01Ch]
mov edx, dword ptr [esi + 020h]
push eax
mov eax, dword ptr [esi + 014h]
push ecx
push edx
push eax
mov ecx, edi
call near ptr _ZN16CTaskSimpleBeHitC2EP4CPed14ePedPieceTypesii
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 4
loc_620d95:
push 028h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 018h], edi
test edi, edi
mov dword ptr [esp + 010h], 3
je short loc_620dde
fld dword ptr [esi + 018h]
call near ptr __ftol2
mov ecx, dword ptr [esi + 01Ch]
mov edx, dword ptr [esi + 020h]
push eax
push ecx
push edx
push 0
mov ecx, edi
call near ptr _ZN16CTaskSimpleBeHitC2EP4CPed14ePedPieceTypesii
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 4
loc_620dde:
mov ecx, dword ptr [esp + 8]
pop edi
xor eax, eax
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
