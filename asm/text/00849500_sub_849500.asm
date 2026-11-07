.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CColModelC2Ev:near
extern _atexit:near
extern _ZN14CTempColModels16ms_colModelDoor1E:byte
extern unknown_libname_143:near
public sub_849500
.text segment byte public use32 'CODE'
sub_849500:
mov ecx, offset _ZN14CTempColModels16ms_colModelDoor1E
call near ptr _ZN9CColModelC2Ev
push offset unknown_libname_143
call near ptr _atexit
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
