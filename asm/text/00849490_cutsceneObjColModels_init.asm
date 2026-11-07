.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CColModelC2Ev:near
extern _ZN9CColModelD2Ev:near
extern __vector_constructor:near
extern _atexit:near
extern _ZN14CTempColModels17ms_colModelCutObjE:byte
extern sub_856040:near
public cutsceneObjColModels_init
.text segment byte public use32 'CODE'
cutsceneObjColModels_init:
push offset _ZN9CColModelD2Ev
push offset _ZN9CColModelC2Ev
push 014h
push 030h
push offset _ZN14CTempColModels17ms_colModelCutObjE
call near ptr __vector_constructor
push offset sub_856040
call near ptr _atexit
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
