.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
public _ZN16CTaskSimplePause10ProcessPedEP4CPed
public loc_48e851
public loc_48e864
public loc_48e879
.text segment byte public use32 'CODE'
_ZN16CTaskSimplePause10ProcessPedEP4CPed:
mov al, byte ptr [ecx + 010h]
test al, al
jne short loc_48e851
mov eax, dword ptr [ecx + 014h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
mov byte ptr [ecx + 010h], 1
mov al, byte ptr [ecx + 010h]
test al, al
je short loc_48e879
loc_48e851:
mov al, byte ptr [ecx + 011h]
test al, al
je short loc_48e864
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ecx + 8], eax
mov byte ptr [ecx + 011h], 0
loc_48e864:
mov eax, dword ptr [ecx + 8]
mov edx, dword ptr [ecx + 0Ch]
add edx, eax
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], edx
sbb al, al
inc al
ret 4
loc_48e879:
xor al, al
ret 4
db 090h,090h
.text ends
end
