.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _sub_4D6B00
public loc_4d6b18
public loc_4d6b22
.text segment byte public use32 'CODE'
_sub_4D6B00:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
mov eax, dword ptr [eax]
test eax, eax
je short loc_4d6b22
mov ecx, 0FFFEh
loc_4d6b18:
and word ptr [eax + 02Ah], cx
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d6b18
loc_4d6b22:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
