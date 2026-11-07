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
extern _eh_handler_65c780:near
extern sub_65c3c0:near
public _ZN27CTaskComplexSmartFleeEntity14ControlSubTaskEP4CPed
public loc_65c7b8
public loc_65c7ee
public loc_65c818
public loc_65c81b
public loc_65c877
public loc_65c87a
public loc_65c8de
public loc_65c8df
.text segment byte public use32 'CODE'
_ZN27CTaskComplexSmartFleeEntity14ControlSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_65c780
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [esi + 8]
test eax, eax
mov eax, dword ptr [ecx]
jne short loc_65c7b8
mov edx, dword ptr [esp + 02Ch]
push 0
push 0
push edx
call dword ptr [eax + 018h]
jmp near ptr loc_65c8df
loc_65c7b8:
call dword ptr [eax + 010h]
cmp eax, 038Eh
jne near ptr loc_65c8df
mov eax, dword ptr [esi + 030h]
mov ecx, dword ptr [esi + 8]
mov dword ptr [ecx + 030h], eax
mov al, byte ptr [esi + 03Ch]
test al, al
je near ptr loc_65c8df
mov al, byte ptr [esi + 03Dh]
test al, al
je short loc_65c7ee
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 034h], edx
mov byte ptr [esi + 03Dh], 0
loc_65c7ee:
mov eax, dword ptr [esi + 038h]
push edi
add eax, dword ptr [esi + 034h]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edi, eax
sbb al, al
inc al
test al, al
je near ptr loc_65c8de
mov eax, dword ptr [esi + 0Ch]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_65c818
lea eax, [edx + 030h]
jmp short loc_65c81b
loc_65c818:
add eax, 4
loc_65c81b:
fld dword ptr [esi + 010h]
lea edx, [esi + 010h]
fsub dword ptr [eax]
fld dword ptr [edx + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edx + 8]
fsub dword ptr [eax + 8]
fld dword ptr [esi + 02Ch]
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
jp near ptr loc_65c8de
mov eax, dword ptr [esi + 028h]
mov dword ptr [esi + 034h], edi
mov dword ptr [esi + 038h], eax
mov byte ptr [esi + 03Ch], 1
mov eax, dword ptr [esi + 0Ch]
mov edi, dword ptr [eax + 014h]
test edi, edi
je short loc_65c877
lea eax, [edi + 030h]
jmp short loc_65c87a
loc_65c877:
add eax, 4
loc_65c87a:
push ebp
mov ebp, dword ptr [eax]
mov edi, edx
mov dword ptr [edi], ebp
mov ebp, dword ptr [eax + 4]
mov dword ptr [edi + 4], ebp
mov eax, dword ptr [eax + 8]
mov dword ptr [edi + 8], eax
xor eax, eax
mov al, byte ptr [esi + 024h]
push eax
mov eax, dword ptr [esi + 020h]
push eax
push edx
call near ptr sub_65c3c0
cmp dword ptr [esi + 030h], 4
pop ebp
jle short loc_65c8de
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
loc_65c8de:
pop edi
loc_65c8df:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 01Ch]
pop esi
mov dword ptr fs:[0], ecx
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
