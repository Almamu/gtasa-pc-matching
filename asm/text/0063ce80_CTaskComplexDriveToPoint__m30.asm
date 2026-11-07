.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN29CTaskComplexGoToPointAnyMeansC2EiRK7CVectorfi:near
extern _ZN5CTasknwEj:near
extern _eh_handler_63ce80:near
extern unk_c18db4:byte
public CTaskComplexDriveToPoint__m30
public loc_63cedd
.text segment byte public use32 'CODE'
CTaskComplexDriveToPoint__m30:
push -1
push offset _eh_handler_63ce80
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push 034h
mov esi, ecx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_63cedd
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr ds:[unk_c18db4]
push ecx
push edx
add esi, 024h
push esi
push 6
mov ecx, eax
call near ptr _ZN29CTaskComplexGoToPointAnyMeansC2EiRK7CVectorfi
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_63cedd:
mov ecx, dword ptr [esp + 8]
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
