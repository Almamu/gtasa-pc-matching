.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
public _ZN14CTaskSimpleSay10ProcessPedEP4CPed
public loc_48e45d
public loc_48e494
public loc_48e4ac
.text segment byte public use32 'CODE'
_ZN14CTaskSimpleSay10ProcessPedEP4CPed:
push esi
mov esi, ecx
mov al, byte ptr [esi + 018h]
test al, al
jne short loc_48e45d
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 010h], ecx
mov dword ptr [esi + 014h], eax
mov byte ptr [esi + 018h], 1
loc_48e45d:
mov ecx, dword ptr [esp + 8]
push 0
push 0
xor edx, edx
mov dx, word ptr [esi + 8]
push 0
push 03F800000h
push 0
push edx
call near ptr _ZN4CPed3SayEtjfhhh
mov al, byte ptr [esi + 018h]
test al, al
je short loc_48e4ac
mov al, byte ptr [esi + 019h]
test al, al
je short loc_48e494
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 010h], eax
mov byte ptr [esi + 019h], 0
loc_48e494:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, eax
cmp edx, ecx
sbb al, al
inc al
pop esi
ret 4
loc_48e4ac:
xor al, al
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
