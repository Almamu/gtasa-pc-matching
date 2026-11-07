.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
public _ZNK10CTaskTimer11IsOutOfTimeEv
public loc_420e49
public loc_420e5a
.text segment byte public use32 'CODE'
_ZNK10CTaskTimer11IsOutOfTimeEv:
mov al, byte ptr [ecx + 8]
test al, al
je short loc_420e5a
mov al, byte ptr [ecx + 9]
test al, al
je short loc_420e49
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ecx], eax
mov byte ptr [ecx + 9], 0
loc_420e49:
mov eax, dword ptr [ecx]
mov edx, dword ptr [ecx + 4]
add edx, eax
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], edx
sbb eax, eax
inc eax
ret
loc_420e5a:
xor al, al
ret
db 090h,090h,090h
.text ends
end
