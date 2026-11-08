.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CMatrix14SetRotateZOnlyEf:near
public _ZN10CPlaceable10SetHeadingEf
public loc_43e0ce
.text segment byte public use32 'CODE'
_ZN10CPlaceable10SetHeadingEf:
mov eax, ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_43e0ce
jmp near ptr _ZN7CMatrix14SetRotateZOnlyEf
loc_43e0ce:
mov ecx, dword ptr [esp + 4]
mov dword ptr [eax + 010h], ecx
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
