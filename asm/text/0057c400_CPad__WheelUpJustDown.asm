.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_b7341b:byte
extern unk_b7342f:byte
public _ZN4CPad28GetMouseWheelForwardJustDownEv
public loc_57c415
.text segment byte public use32 'CODE'
_ZN4CPad28GetMouseWheelForwardJustDownEv:
mov al, byte ptr ds:[unk_b7341b]
test al, al
je short loc_57c415
mov al, byte ptr ds:[unk_b7342f]
test al, al
jne short loc_57c415
mov al, 1
ret
loc_57c415:
xor al, al
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
