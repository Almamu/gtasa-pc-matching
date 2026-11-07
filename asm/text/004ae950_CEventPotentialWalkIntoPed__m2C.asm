.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN13CEventHandler16IsTemporaryEventERK6CEvent:near
public CEventPotentialWalkIntoPed__m2C
public _ZNK26CEventPotentialWalkIntoPed17TakesPriorityOverEv
public loc_4ae96c
.text segment byte public use32 'CODE'
CEventPotentialWalkIntoPed__m2C:
_ZNK26CEventPotentialWalkIntoPed17TakesPriorityOverEv:
push esi
push edi
mov edi, dword ptr [esp + 0Ch]
push edi
mov esi, ecx
call near ptr _ZN13CEventHandler16IsTemporaryEventERK6CEvent
add esp, 4
test al, al
je short loc_4ae96c
pop edi
mov al, 1
pop esi
ret 4
loc_4ae96c:
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 8]
mov edx, dword ptr [esi]
mov ecx, esi
mov edi, eax
call dword ptr [edx + 8]
xor ecx, ecx
cmp eax, edi
setge cl
pop edi
mov al, cl
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
