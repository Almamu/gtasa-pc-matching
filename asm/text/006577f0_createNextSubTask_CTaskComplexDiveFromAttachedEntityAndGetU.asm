.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?createNextSubTask@CTaskComplexEvasiveDiveAndGetUp@@UAEPAVCTask@@PAVCPed@@@Z:near
extern _ZN4CPed20DettachPedFromEntityEv:near
public ?createNextSubTask@CTaskComplexDiveFromAttachedEntityAndGetUp@@UAEPAVCTask@@PAVCPed@@@Z
public loc_65780e
.text segment byte public use32 'CODE'
?createNextSubTask@CTaskComplexDiveFromAttachedEntityAndGetUp@@UAEPAVCTask@@PAVCPed@@@Z:
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push edi
call dword ptr [eax + 010h]
cmp eax, 0386h
mov edi, dword ptr [esp + 0Ch]
jne short loc_65780e
mov ecx, edi
call near ptr _ZN4CPed20DettachPedFromEntityEv
loc_65780e:
push edi
mov ecx, esi
call near ptr ?createNextSubTask@CTaskComplexEvasiveDiveAndGetUp@@UAEPAVCTask@@PAVCPed@@@Z
pop edi
pop esi
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
