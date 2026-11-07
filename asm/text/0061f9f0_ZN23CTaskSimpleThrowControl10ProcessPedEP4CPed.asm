.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN26CTaskSimpleThrowProjectileC2EP7CEntity7CVector:near
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN5CTasknwEj:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _eh_handler_61f9f0:near
extern sub_509760:near
extern sub_600fb0:near
public _ZN23CTaskSimpleThrowControl10ProcessPedEP4CPed
public loc_61fa85
public loc_61fa87
public loc_61faa3
public loc_61fae1
public loc_61faf8
public loc_61fb05
public loc_61fb11
public loc_61fb4c
public loc_61fb4e
public loc_61fb63
public loc_61fb66
public loc_61fb80
public loc_61fb8c
public loc_61fb8f
public loc_61fba7
public loc_61fbd5
public loc_61fc0c
.text segment byte public use32 'CODE'
_ZN23CTaskSimpleThrowControl10ProcessPedEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_61f9f0
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push ebx
push ebp
mov ebx, ecx
mov al, byte ptr [ebx + 8]
test al, al
push esi
push edi
jne near ptr loc_61fc0c
mov esi, dword ptr [esp + 038h]
push 1
mov ecx, esi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov eax, dword ptr [esi + 047Ch]
xor ebp, ebp
push ebp
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
jne near ptr loc_61fb11
mov al, byte ptr [ebx + 9]
test al, al
jne near ptr loc_61fc0c
push 024h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
cmp eax, ebp
mov dword ptr [esp + 030h], ebp
je short loc_61fa85
sub esp, 0Ch
lea ecx, [ebx + 010h]
mov edi, dword ptr [ecx]
mov edx, esp
mov dword ptr [edx], edi
mov edi, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], edi
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [ebx + 0Ch]
push edx
mov ecx, eax
call near ptr _ZN26CTaskSimpleThrowProjectileC2EP7CEntity7CVector
jmp short loc_61fa87
loc_61fa85:
xor eax, eax
loc_61fa87:
mov ecx, dword ptr [esi + 047Ch]
push ebp
push eax
add ecx, 4
mov dword ptr [esp + 038h], 0FFFFFFFFh
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
mov byte ptr [ebx + 9], 1
loc_61faa3:
mov ecx, dword ptr [esi + 047Ch]
call near ptr sub_600fb0
mov dword ptr [esp + 038h], eax
lea eax, [esp + 01Ch]
push eax
lea edi, [ebx + 010h]
push edi
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
call near ptr sub_509760
add esp, 8
test al, al
je short loc_61fae1
mov ebp, edi
loc_61fae1:
mov eax, dword ptr [ebx + 0Ch]
test eax, eax
jne short loc_61faf8
test ebp, ebp
je near ptr loc_61fbd5
test eax, eax
je near ptr loc_61fb80
loc_61faf8:
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_61fb05
lea edx, [esi + 4]
loc_61fb05:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_61fb63
lea eax, [ecx + 030h]
jmp short loc_61fb66
loc_61fb11:
mov eax, dword ptr [esi + 047Ch]
push ebp
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 03FAh
je near ptr loc_61faa3
mov eax, dword ptr [esi + 047Ch]
push ebp
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edx, dword ptr [eax]
push ebp
push 1
push esi
mov ecx, eax
call dword ptr [edx + 018h]
loc_61fb4c:
xor al, al
loc_61fb4e:
mov ecx, dword ptr [esp + 028h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 024h
ret 4
loc_61fb63:
add eax, 4
loc_61fb66:
fld dword ptr [eax]
fsub dword ptr [edx]
fstp dword ptr [esp + 01Ch]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
jmp short loc_61fba7
loc_61fb80:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_61fb8c
add eax, 030h
jmp short loc_61fb8f
loc_61fb8c:
lea eax, [esi + 4]
loc_61fb8f:
fld dword ptr [edi]
fsub dword ptr [eax]
fstp dword ptr [esp + 01Ch]
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
loc_61fba7:
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
fchs
mov dword ptr [esp + 014h], edx
fld dword ptr [esp + 014h]
fpatan
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esi + 055Ch]
loc_61fbd5:
mov al, byte ptr [ebx + 9]
test al, al
je near ptr loc_61fb4c
mov eax, dword ptr [esp + 038h]
mov cl, byte ptr [eax + 8]
test cl, cl
jne short loc_61fc0c
test ebp, ebp
je near ptr loc_61fb4c
mov ecx, dword ptr [ebp]
add eax, 014h
mov dword ptr [eax], ecx
mov edx, dword ptr [ebp + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ebp + 8]
mov dword ptr [eax + 8], ecx
jmp near ptr loc_61fb4c
loc_61fc0c:
mov al, 1
jmp near ptr loc_61fb4e
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
