.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_b7341c:byte
extern unk_b73430:byte
public _ZN4CPad29GetMouseWheelBackwardJustDownEv
public loc_57c435
.text segment byte public use32 'CODE'
_ZN4CPad29GetMouseWheelBackwardJustDownEv:
mov al, byte ptr ds:[unk_b7341c]
test al, al
je short loc_57c435
mov al, byte ptr ds:[unk_b73430]
test al, al
jne short loc_57c435
mov al, 1
ret
loc_57c435:
xor al, al
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
