.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEventSeenPanickedPed__ctor:near
extern CEventSeenPanickedPed__dtor:near
extern _Z19GetEventGlobalGroupv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _eh_handler_65bbb0:near
extern sub_65b7b0:near
public _ZN22CTaskComplexFleeEntity14ControlSubTaskEP4CPed
public loc_65bbe8
public loc_65bc15
public loc_65bc3f
public loc_65bc42
public loc_65bc9a
public loc_65bc9d
public loc_65bcfc
public loc_65bcfd
.text segment byte public use32 'CODE'
_ZN22CTaskComplexFleeEntity14ControlSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_65bbb0
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [esi + 8]
test eax, eax
mov eax, dword ptr [ecx]
jne short loc_65bbe8
mov edx, dword ptr [esp + 02Ch]
push 0
push 0
push edx
call dword ptr [eax + 018h]
jmp near ptr loc_65bcfd
loc_65bbe8:
call dword ptr [eax + 010h]
cmp eax, 038Ch
jne near ptr loc_65bcfd
mov al, byte ptr [esi + 028h]
test al, al
je near ptr loc_65bcfd
mov al, byte ptr [esi + 029h]
test al, al
je short loc_65bc15
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 020h], ecx
mov byte ptr [esi + 029h], 0
loc_65bc15:
mov edx, dword ptr [esi + 024h]
add edx, dword ptr [esi + 020h]
push edi
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edi, edx
sbb al, al
inc al
test al, al
je near ptr loc_65bcfc
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_65bc3f
lea eax, [ecx + 030h]
jmp short loc_65bc42
loc_65bc3f:
add eax, 4
loc_65bc42:
fld dword ptr [esi + 010h]
lea edx, [esi + 010h]
fsub dword ptr [eax]
fld dword ptr [edx + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edx + 8]
fsub dword ptr [eax + 8]
fld dword ptr [esi + 038h]
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(4)
fmul st(0), st(5)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_65bcfc
mov eax, dword ptr [esi + 034h]
mov dword ptr [esi + 020h], edi
mov dword ptr [esi + 024h], eax
mov byte ptr [esi + 028h], 1
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_65bc9a
lea eax, [ecx + 030h]
jmp short loc_65bc9d
loc_65bc9a:
add eax, 4
loc_65bc9d:
mov edi, dword ptr [eax]
mov ecx, edx
mov dword ptr [ecx], edi
mov edi, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edi
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr [esi + 8]
xor eax, eax
mov al, byte ptr [esi + 030h]
push eax
mov eax, dword ptr [esi + 02Ch]
push eax
push edx
call near ptr sub_65b7b0
mov ecx, dword ptr [esp + 030h]
push ecx
lea ecx, [esp + 0Ch]
call near ptr CEventSeenPanickedPed__ctor
lea edx, [esp + 8]
push 0
push edx
mov dword ptr [esp + 030h], 0
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 8]
mov dword ptr [esp + 028h], 0FFFFFFFFh
call near ptr CEventSeenPanickedPed__dtor
loc_65bcfc:
pop edi
loc_65bcfd:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 01Ch]
pop esi
mov dword ptr fs:[0], ecx
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
