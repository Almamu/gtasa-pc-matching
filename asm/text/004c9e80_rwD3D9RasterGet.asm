.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_b4e7e2:byte
public sub_4c9e80
.text segment byte public use32 'CODE'
sub_4c9e80:
movzx eax, word ptr [eax*4 + unk_b4e7e2]
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
