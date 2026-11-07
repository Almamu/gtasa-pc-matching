.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN34CTaskSimpleWaitUntilAreaCodesMatch10ProcessPedEP4CPed:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
public ?processPed@CTaskSimpleWaitForMatchingLeaderAreaCodes@@QAE_NPAVCPed@@@Z
public loc_6356e1
public loc_63570c
.text segment byte public use32 'CODE'
?processPed@CTaskSimpleWaitForMatchingLeaderAreaCodes@@QAE_NPAVCPed@@@Z:
push ebx
push esi
push edi
mov edi, dword ptr [esp + 010h]
push edi
mov esi, ecx
call near ptr _ZN34CTaskSimpleWaitUntilAreaCodesMatch10ProcessPedEP4CPed
mov bl, al
test bl, bl
je short loc_6356e1
or dword ptr [edi + 01Ch], 1
pop edi
pop esi
mov al, bl
pop ebx
ret 4
loc_6356e1:
mov al, byte ptr [esi + 034h]
test al, al
jne short loc_63570c
mov eax, dword ptr [esi]
push ebp
mov ebp, dword ptr [edi + 047Ch]
mov ecx, esi
call dword ptr [eax + 010h]
push eax
lea ecx, [ebp + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
pop ebp
je short loc_63570c
mov byte ptr [esi + 034h], 1
and dword ptr [edi + 01Ch], 0FFFFFFFEh
loc_63570c:
pop edi
pop esi
mov al, bl
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
