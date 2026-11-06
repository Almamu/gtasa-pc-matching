.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__OperatorMinus:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _ZNK16CPedIntelligence15GetTaskFightingEv:near
extern unk_863c1c:byte
public ?makeAbortable@CTaskSimpleFightCtrl@@QAE_NPAVCPed@@IPAVCEvent@@@Z
public loc_61dd19
public loc_61dd28
public loc_61dda7
public loc_61ddbf
public loc_61ddcb
public loc_61ddce
public loc_61de0a
public loc_61de16
public loc_61de49
.text segment byte public use32 'CODE'
?makeAbortable@CTaskSimpleFightCtrl@@QAE_NPAVCPed@@IPAVCEvent@@@Z:
sub esp, 0Ch
push ebp
mov ebp, dword ptr [esp + 018h]
test ebp, ebp
push edi
mov edi, ecx
jne short loc_61dd19
pop edi
xor al, al
pop ebp
add esp, 0Ch
ret 0Ch
loc_61dd19:
cmp ebp, 2
jne short loc_61dd28
pop edi
mov al, 1
pop ebp
add esp, 0Ch
ret 0Ch
loc_61dd28:
cmp ebp, 1
push ebx
mov ebx, dword ptr [esp + 01Ch]
push esi
mov esi, dword ptr [esp + 028h]
jne near ptr loc_61de16
test esi, esi
je near ptr loc_61de16
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 8]
cmp eax, 016h
jl near ptr loc_61de0a
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 4]
cmp eax, 2
je near ptr loc_61de0a
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 4]
cmp eax, 3
je near ptr loc_61de0a
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 4]
cmp eax, 4
je near ptr loc_61de0a
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 4]
cmp eax, 1
je short loc_61dda7
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 4]
cmp eax, 5
je short loc_61dda7
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 4]
cmp eax, 6
jne short loc_61de16
loc_61dda7:
mov ecx, dword ptr [edi + 0Ch]
test ecx, ecx
je near ptr loc_61de49
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_61ddbf
lea edx, [ebx + 4]
loc_61ddbf:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_61ddcb
add eax, 030h
jmp short loc_61ddce
loc_61ddcb:
lea eax, [ecx + 4]
loc_61ddce:
push edx
push eax
lea ecx, [esp + 018h]
call near ptr CVector__OperatorMinus
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 01Ch]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 018h]
faddp st(1), st(0)
fchs
fcomp dword ptr ds:[unk_863c1c]
fnstsw ax
test ah, 5
jp short loc_61de16
loc_61de0a:
pop esi
pop ebx
pop edi
xor al, al
pop ebp
add esp, 0Ch
ret 0Ch
loc_61de16:
mov ecx, dword ptr [ebx + 047Ch]
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
test eax, eax
je short loc_61de49
mov eax, dword ptr [ebx + 047Ch]
push 0
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edx, dword ptr [eax]
push esi
push ebp
push ebx
mov ecx, eax
call dword ptr [edx + 018h]
pop esi
pop ebx
pop edi
pop ebp
add esp, 0Ch
ret 0Ch
loc_61de49:
pop esi
pop ebx
pop edi
mov al, 1
pop ebp
add esp, 0Ch
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
