.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public ?RpAnimBlendClumpIsInitialized
public loc_4d677e
.text segment byte public use32 'CODE'
?RpAnimBlendClumpIsInitialized:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
test eax, eax
je short loc_4d677e
mov ecx, dword ptr [eax + 8]
test ecx, ecx
je short loc_4d677e
mov eax, 1
ret
loc_4d677e:
xor eax, eax
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
