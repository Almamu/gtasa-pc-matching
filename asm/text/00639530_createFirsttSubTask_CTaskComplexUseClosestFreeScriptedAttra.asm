.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexUseEffect__ctor:near
extern CTask_86E594__constructor:near
extern CTask_86E5C0__constructor:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN5CTasknwEj:near
extern _eh_handler_639530:near
extern g_InterestingEvents:byte
extern sub_634740:near
public _ZN43CTaskComplexUseClosestFreeScriptedAttractor18CreateFirstSubTaskEP4CPed
public loc_63959a
public loc_6395d4
public loc_63960a
public loc_63961e
public loc_639640
.text segment byte public use32 'CODE'
_ZN43CTaskComplexUseClosestFreeScriptedAttractor18CreateFirstSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_639530
push eax
mov dword ptr fs:[0], esp
push ebx
mov ebx, dword ptr [esp + 014h]
push esi
push edi
push ebx
mov edi, ecx
call near ptr sub_634740
mov esi, eax
test esi, esi
je near ptr loc_639640
push ebx
push 3
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
mov eax, dword ptr [edi + 0Ch]
sub eax, 4
push 024h
je near ptr loc_63960a
sub eax, 2
je short loc_6395d4
dec eax
je short loc_63959a
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 014h], 3
jmp near ptr loc_63961e
loc_63959a:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 2
je near ptr loc_639640
push 0
push esi
mov ecx, eax
call near ptr CTask_86E5C0__constructor
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_6395d4:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 1
je short loc_639640
push 0
push esi
mov ecx, eax
call near ptr CTask_86E594__constructor
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_63960a:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 014h], 0
loc_63961e:
test eax, eax
je short loc_639640
push 0
push esi
mov ecx, eax
call near ptr CTaskComplexUseEffect__ctor
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_639640:
mov ecx, dword ptr [esp + 0Ch]
pop edi
pop esi
xor eax, eax
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
