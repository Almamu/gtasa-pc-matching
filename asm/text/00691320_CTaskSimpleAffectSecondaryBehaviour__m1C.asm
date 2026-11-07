.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
public CTaskSimpleAffectSecondaryBehaviour__m1C
public ?ProcessPed@CTaskSimpleAffectSecondaryBehaviour@@UAE_NPAVCPed@@@Z
public loc_691358
public loc_691373
public loc_69137b
public loc_691391
.text segment byte public use32 'CODE'
CTaskSimpleAffectSecondaryBehaviour__m1C:
?ProcessPed@CTaskSimpleAffectSecondaryBehaviour@@UAE_NPAVCPed@@@Z:
push ebx
push esi
push edi
mov edi, dword ptr [esp + 010h]
mov eax, dword ptr [edi + 047Ch]
mov esi, ecx
mov ecx, dword ptr [esi + 0Ch]
push ecx
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov ecx, eax
mov al, byte ptr [esi + 8]
xor bl, bl
test al, al
je short loc_69137b
test ecx, ecx
je short loc_691358
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_691391
loc_691358:
mov ecx, dword ptr [esi + 010h]
mov edx, dword ptr [ecx]
mov edi, dword ptr [edi + 047Ch]
mov ebx, dword ptr [esi + 0Ch]
call dword ptr [edx + 4]
push ebx
push eax
lea ecx, [edi + 4]
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
loc_691373:
pop edi
pop esi
mov al, 1
pop ebx
ret 4
loc_69137b:
test ecx, ecx
je short loc_691373
mov eax, dword ptr [ecx]
push 0
push 0
push edi
call dword ptr [eax + 018h]
pop edi
pop esi
xor al, al
pop ebx
ret 4
loc_691391:
pop edi
pop esi
mov al, bl
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
