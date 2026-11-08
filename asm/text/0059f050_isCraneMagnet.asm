.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_CRANE_HARNESS:byte
extern MI_CRANE_MAGNET:byte
extern MI_MINI_MAGNET:byte
extern MI_WRECKING_BALL:byte
public _Z10IsMIMagnetj
public loc_59f083
.text segment byte public use32 'CODE'
_Z10IsMIMagnetj:
movzx ecx, word ptr ds:[MI_CRANE_MAGNET]
mov eax, dword ptr [esp + 4]
cmp eax, ecx
je short loc_59f083
movzx edx, word ptr ds:[MI_CRANE_HARNESS]
cmp eax, edx
je short loc_59f083
movzx ecx, word ptr ds:[MI_MINI_MAGNET]
cmp eax, ecx
je short loc_59f083
movzx edx, word ptr ds:[MI_WRECKING_BALL]
cmp eax, edx
je short loc_59f083
xor al, al
ret
loc_59f083:
mov al, 1
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
