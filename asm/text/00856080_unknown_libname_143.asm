.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CColModelD2Ev:near
extern _ZN14CTempColModels16ms_colModelDoor1E:byte
public unknown_libname_143
.text segment byte public use32 'CODE'
unknown_libname_143:
mov ecx, offset _ZN14CTempColModels16ms_colModelDoor1E
jmp near ptr _ZN9CColModelD2Ev
db 090h,090h,090h,090h,090h,090h
.text ends
end
