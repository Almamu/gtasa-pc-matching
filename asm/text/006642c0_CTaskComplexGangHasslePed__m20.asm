.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexMoveSeekEntity__ctor:near
extern _ZN5CTasknwEj:near
extern _eh_handler_6642c0:near
extern _rand:near
extern unk_858b3c:byte
extern unk_858c7c:byte
extern unk_86fc28:byte
extern unk_86fc2c:byte
extern unk_86fc30:byte
public _ZN18CTaskGangHasslePed17CreateNextSubTaskEP4CPed
public loc_66436a
.text segment byte public use32 'CODE'
_ZN18CTaskGangHasslePed17CreateNextSubTaskEP4CPed:
push -1
push offset _eh_handler_6642c0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 8
push esi
mov esi, ecx
call near ptr _rand
mov ecx, dword ptr [esi + 8]
mov dword ptr [esp + 4], eax
fild dword ptr [esp + 4]
mov eax, dword ptr [ecx]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fadd dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 4]
call dword ptr [eax + 010h]
cmp eax, 03E8h
je short loc_66436a
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 8], eax
test eax, eax
mov dword ptr [esp + 014h], 0
je short loc_66436a
mov ecx, dword ptr ds:[unk_86fc30]
fld dword ptr ds:[unk_86fc2c]
mov edx, dword ptr ds:[unk_86fc28]
fmul dword ptr [esp + 4]
push 1
push 0
push ecx
push edx
push ecx
mov ecx, dword ptr [esi + 0Ch]
fstp dword ptr [esp]
push 03E8h
push 0F423Fh
push ecx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
pop esi
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
add esp, 014h
ret 4
loc_66436a:
mov ecx, dword ptr [esp + 0Ch]
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 014h
ret 4
db 090h,090h
.text ends
end
