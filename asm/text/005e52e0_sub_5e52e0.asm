.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN7CReplay4ModeE:byte
public sub_5e52e0
public loc_5e5319
.text segment byte public use32 'CODE'
sub_5e52e0:
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je short loc_5e5319
mov eax, dword ptr [ecx + 046Ch]
test ah, 6
jne short loc_5e5319
mov eax, dword ptr [ecx + 0530h]
cmp eax, 036h
je short loc_5e5319
cmp eax, 037h
je short loc_5e5319
cmp eax, 03Fh
je short loc_5e5319
mov eax, dword ptr [ecx + 0558h]
push eax
push 0
push 0
call near ptr _ZN10CPlaceable14SetOrientationEfff
loc_5e5319:
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
