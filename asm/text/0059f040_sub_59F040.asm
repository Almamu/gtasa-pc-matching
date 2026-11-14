.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld29ms_listObjectsWithControlCodeE:byte
public _sub_59F040
.text segment byte public use32 'CODE'
_sub_59F040:
mov eax, offset _ZN6CWorld29ms_listObjectsWithControlCodeE
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
