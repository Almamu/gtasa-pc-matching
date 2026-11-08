.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexUseEffect__ctor:near
extern _ZN5CTasknwEj:near
extern __vt__CTaskComplexUseEffectRunning:byte
extern _eh_handler_6367c0:near
public _ZNK28CTaskComplexUseEffectRunning5CloneEv
public loc_636812
.text segment byte public use32 'CODE'
_ZNK28CTaskComplexUseEffectRunning5CloneEv:
push -1
push offset _eh_handler_6367c0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push edi
push 024h
mov edi, ecx
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 8], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 014h], eax
je short loc_636812
mov eax, dword ptr [edi + 010h]
mov ecx, dword ptr [edi + 0Ch]
push eax
push ecx
mov ecx, esi
call near ptr CTaskComplexUseEffect__ctor
mov dword ptr [esi], offset __vt__CTaskComplexUseEffectRunning
mov dword ptr [esi + 01Ch], 6
mov eax, esi
loc_636812:
mov ecx, dword ptr [esp + 0Ch]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
