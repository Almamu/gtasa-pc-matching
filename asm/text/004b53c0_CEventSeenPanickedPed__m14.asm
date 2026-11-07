.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__OperatorMinus:near
extern _ZNK4CPed8IsPlayerEv:near
extern dummy_4B8CA0:near
extern unk_858628:byte
public CEventSeenPanickedPed__m14
public _ZNK21CEventSeenPanickedPed10AffectsPedEv
public loc_4b5411
public loc_4b5414
public loc_4b5420
public loc_4b5423
public loc_4b5451
public loc_4b545b
.text segment byte public use32 'CODE'
CEventSeenPanickedPed__m14:
_ZNK21CEventSeenPanickedPed10AffectsPedEv:
sub esp, 0Ch
push esi
push edi
mov edi, dword ptr [esp + 018h]
mov esi, ecx
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_4b545b
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_4b545b
cmp eax, edi
je short loc_4b545b
mov eax, dword ptr [eax + 047Ch]
lea ecx, [eax + 038h]
call near ptr dummy_4B8CA0
test eax, eax
je short loc_4b545b
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 028h]
test eax, eax
je short loc_4b545b
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4b5411
add ecx, 030h
jmp short loc_4b5414
loc_4b5411:
lea ecx, [eax + 4]
loc_4b5414:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4b5420
add eax, 030h
jmp short loc_4b5423
loc_4b5420:
lea eax, [edi + 4]
loc_4b5423:
push ecx
push eax
lea ecx, [esp + 010h]
call near ptr CVector__OperatorMinus
lea ecx, [esp + 8]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 5
jp short loc_4b5451
pop edi
mov eax, 1
pop esi
add esp, 0Ch
ret 4
loc_4b5451:
pop edi
xor eax, eax
pop esi
add esp, 0Ch
ret 4
loc_4b545b:
pop edi
xor al, al
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
