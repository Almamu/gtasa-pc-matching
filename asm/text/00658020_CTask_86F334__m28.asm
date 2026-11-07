.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN7CVector12FromMultiplyERK7CMatrixRKS_:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern sub_654c80:near
extern sub_657ba0:near
extern unk_86c938:byte
extern unk_86f150:byte
public _ZN36CTaskComplexWalkRoundBuildingAttempt14ControlSubTaskEP4CPed
public loc_658037
public loc_658061
public loc_65807b
public loc_6580e3
public loc_6580f6
public loc_658146
public loc_658151
public loc_65818c
.text segment byte public use32 'CODE'
_ZN36CTaskComplexWalkRoundBuildingAttempt14ControlSubTaskEP4CPed:
sub esp, 0Ch
push esi
mov esi, ecx
mov al, byte ptr [esi + 049h]
test al, 010h
je short loc_658037
mov eax, dword ptr [esi + 8]
pop esi
add esp, 0Ch
ret 4
loc_658037:
test al, 4
push edi
je near ptr loc_6580e3
mov edi, dword ptr [esi + 038h]
test edi, edi
jne short loc_658061
push edi
or al, 010h
push 0CBh
mov ecx, esi
mov byte ptr [esi + 049h], al
call near ptr sub_654c80
pop edi
pop esi
add esp, 0Ch
ret 4
loc_658061:
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_65807b
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_65807b:
mov edx, dword ptr [edi + 014h]
lea ecx, [esi + 03Ch]
push ecx
push edx
lea ecx, [esp + 010h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
fld dword ptr [esp + 8]
fsub dword ptr [esi + 014h]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esi + 018h]
fld dword ptr [esp + 010h]
fsub dword ptr [esi + 01Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_86f150]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_6580e3
mov dl, byte ptr [esi + 049h]
push 0
or dl, 010h
push 0CBh
mov ecx, esi
mov byte ptr [esi + 049h], dl
call near ptr sub_654c80
pop edi
pop esi
add esp, 0Ch
ret 4
loc_6580e3:
mov al, byte ptr [esi + 049h]
test al, 2
mov edi, dword ptr [esp + 018h]
jne short loc_658151
push edi
mov ecx, esi
call near ptr sub_657ba0
loc_6580f6:
push ebp
mov ebp, dword ptr [esi + 8]
mov edx, dword ptr [ebp]
mov ecx, ebp
call dword ptr [edx + 010h]
cmp eax, 0389h
jne short loc_658146
mov eax, dword ptr [edi + 047Ch]
mov ecx, dword ptr [eax + 0274h]
cmp ecx, dword ptr ds:[unk_86c938]
jle short loc_658146
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_658146
mov dl, byte ptr [esi + 049h]
push edi
or dl, 010h
push 019Bh
mov ecx, esi
mov byte ptr [esi + 049h], dl
call near ptr sub_654c80
mov ebp, eax
loc_658146:
mov eax, ebp
pop ebp
pop edi
pop esi
add esp, 0Ch
ret 4
loc_658151:
test al, 020h
jne short loc_6580f6
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_6580f6
mov al, byte ptr [esi + 049h]
mov ecx, dword ptr [esi + 0Ch]
or al, 020h
mov byte ptr [esi + 049h], al
cmp dword ptr [ecx], 0
mov ecx, esi
push 0
je short loc_65818c
push 0389h
call near ptr sub_654c80
pop edi
pop esi
add esp, 0Ch
ret 4
loc_65818c:
or al, 010h
push 019Bh
mov byte ptr [esi + 049h], al
call near ptr sub_654c80
pop edi
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
