.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN17CEntryExitManager17GetEntryExitIndexEPKctt:near
extern _ZN17CEntryExitManager17mp_poolEntryExitsE:byte
public _ZN17CEntryExitManager22PostEntryExitsCreationEv
public loc_43f0b6
public loc_43f0c0
public loc_43f107
public loc_43f10e
public loc_43f11b
public loc_43f123
public loc_43f129
.text segment byte public use32 'CODE'
_ZN17CEntryExitManager22PostEntryExitsCreationEv:
mov eax, dword ptr ds:[_ZN17CEntryExitManager17mp_poolEntryExitsE]
push edi
mov edi, dword ptr [eax + 8]
test edi, edi
je short loc_43f129
push ebp
mov ebp, edi
push esi
imul ebp, ebp, 03Ch
jmp short loc_43f0c0
loc_43f0b6:
mov eax, dword ptr ds:[_ZN17CEntryExitManager17mp_poolEntryExitsE]
jmp short loc_43f0c0
nop
nop
nop
loc_43f0c0:
mov ecx, dword ptr [eax + 4]
mov dl, byte ptr [ecx + edi*1 - 1]
dec edi
sub ebp, 03Ch
test dl, dl
js short loc_43f123
mov esi, dword ptr [eax]
add esi, ebp
je short loc_43f123
test byte ptr [esi + 030h], 4
je short loc_43f123
mov eax, dword ptr [esi + 038h]
test eax, eax
jne short loc_43f123
push 4
push 0
push esi
call near ptr _ZN17CEntryExitManager17GetEntryExitIndexEPKctt
add esp, 0Ch
cmp eax, -1
je short loc_43f123
mov ecx, dword ptr ds:[_ZN17CEntryExitManager17mp_poolEntryExitsE]
mov edx, dword ptr [ecx + 4]
test byte ptr [edx + eax*1], 080h
je short loc_43f107
xor eax, eax
jmp short loc_43f10e
loc_43f107:
mov edx, dword ptr [ecx]
imul eax, eax, 03Ch
add eax, edx
loc_43f10e:
mov dword ptr [esi + 038h], eax
mov ecx, dword ptr [eax + 038h]
test ecx, ecx
jne short loc_43f11b
mov dword ptr [eax + 038h], esi
loc_43f11b:
mov byte ptr [eax + 034h], 0
mov byte ptr [eax + 035h], 018h
loc_43f123:
test edi, edi
jne short loc_43f0b6
pop esi
pop ebp
loc_43f129:
pop edi
ret
db 090h,090h,090h,090h,090h
.text ends
end
