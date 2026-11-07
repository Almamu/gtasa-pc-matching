.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexMoveSeekEntity__ctor:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern __ftol2:near
extern _eh_handler_664380:near
extern _rand:near
extern unk_858b14:byte
extern unk_858b3c:byte
extern unk_858c7c:byte
extern unk_86fc28:byte
extern unk_86fc2c:byte
extern unk_86fc30:byte
public _ZN18CTaskGangHasslePed18CreateFirstSubTaskEP4CPed
public loc_66446c
.text segment byte public use32 'CODE'
_ZN18CTaskGangHasslePed18CreateFirstSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_664380
push eax
mov dword ptr fs:[0], esp
sub esp, 8
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
test eax, eax
je near ptr loc_66446c
push ebx
push edi
call near ptr _rand
mov edi, dword ptr [esi + 018h]
mov ebx, dword ptr [esi + 014h]
mov dword ptr [esp + 0Ch], eax
fild dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fadd dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 010h]
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 0Ch], eax
fild dword ptr [esp + 0Ch]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub edi, ebx
fmul dword ptr ds:[unk_858b14]
mov dword ptr [esp + 0Ch], edi
fild dword ptr [esp + 0Ch]
mov dword ptr [esi + 020h], eax
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
add eax, ebx
push 04Ch
mov dword ptr [esi + 024h], eax
mov byte ptr [esi + 028h], 1
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
pop edi
mov dword ptr [esp + 018h], 0
pop ebx
je short loc_66446c
mov ecx, dword ptr ds:[unk_86fc30]
fld dword ptr ds:[unk_86fc2c]
mov edx, dword ptr ds:[unk_86fc28]
fmul dword ptr [esp + 8]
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
loc_66446c:
mov ecx, dword ptr [esp + 0Ch]
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 014h
ret 4
.text ends
end
