.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN5CTasknwEj:near
extern _ZTV15CTaskSimpleNone:byte
extern _eh_handler_63bce0:near
public _ZN23CTaskComplexLeaveAnyCar18CreateFirstSubTaskEP4CPed
public loc_63bd5f
public loc_63bd9d
.text segment byte public use32 'CODE'
_ZN23CTaskComplexLeaveAnyCar18CreateFirstSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_63bce0
push eax
mov dword ptr fs:[0], esp
push esi
push edi
mov edi, dword ptr [esp + 018h]
mov eax, dword ptr [edi + 058Ch]
test eax, eax
mov esi, ecx
je short loc_63bd5f
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_63bd5f
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_63bd9d
xor ecx, ecx
mov cl, byte ptr [esi + 011h]
xor edx, edx
mov dl, byte ptr [esi + 010h]
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
mov edx, dword ptr [edi + 058Ch]
push ecx
push 0
push edx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 4
loc_63bd5f:
push 8
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 1
je short loc_63bd9d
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
loc_63bd9d:
mov ecx, dword ptr [esp + 8]
pop edi
xor eax, eax
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
