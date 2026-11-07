.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN17CEntryExitManager17ms_exitEnterStateE:byte
public ?processPed@CTaskSimpleWaitUntilAreaCodesMatch@@QAE_NPAVCPed@@@Z
public loc_635647
public loc_63564c
public loc_63566e
public loc_63568e
.text segment byte public use32 'CODE'
?processPed@CTaskSimpleWaitUntilAreaCodesMatch@@QAE_NPAVCPed@@@Z:
mov eax, dword ptr [ecx + 020h]
test eax, eax
jne short loc_63564c
loc_635647:
mov al, 1
ret 4
loc_63564c:
mov edx, dword ptr ds:[_ZN17CEntryExitManager17ms_exitEnterStateE]
test edx, edx
je short loc_63566e
mov eax, dword ptr [esp + 4]
mov edx, dword ptr [eax + 046Ch]
test dh, 1
jne short loc_63568e
mov dword ptr [esp + 4], eax
jmp near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
loc_63566e:
mov dl, byte ptr [eax + 02Fh]
mov eax, dword ptr [esp + 4]
cmp dl, byte ptr [eax + 02Fh]
je short loc_635647
mov edx, dword ptr [eax + 046Ch]
test dh, 1
jne short loc_63568e
mov dword ptr [esp + 4], eax
jmp near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
loc_63568e:
xor al, al
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
