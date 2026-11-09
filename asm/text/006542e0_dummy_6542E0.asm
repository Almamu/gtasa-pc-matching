.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb:near
extern _ZN5CTasknwEj:near
extern _eh_handler_6542e0:near
extern unk_86fc98:byte
public dummy_6542E0
public loc_65434f
.text segment byte public use32 'CODE'
dummy_6542E0:
push -1
push offset _eh_handler_6542e0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 020h]
mov eax, dword ptr [eax]
test eax, eax
je short loc_65434f
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_65434f
mov ecx, dword ptr ds:[unk_86fc98]
mov edx, dword ptr [esi + 020h]
push 0
push 0
push 1
push 0
push ecx
movsx ecx, byte ptr [esi + 0Ch]
push 0
push edx
push ecx
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_65434f:
mov ecx, dword ptr [esp + 8]
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
