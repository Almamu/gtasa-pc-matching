.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_ba67f8:byte
public _sub_4F3330
.text segment byte public use32 'CODE'
_sub_4F3330:
mov al, byte ptr ds:[unk_ba67f8]
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
