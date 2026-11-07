.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CColModelD2Ev:near
extern __vector_destructor:near
extern _ZN14CTempColModels17ms_colModelCutObjE:byte
public sub_856040
.text segment byte public use32 'CODE'
sub_856040:
push offset _ZN9CColModelD2Ev
push 014h
push 030h
push offset _ZN14CTempColModels17ms_colModelCutObjE
call near ptr __vector_destructor
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
