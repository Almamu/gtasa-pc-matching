.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN19FurnitureSubGroup_cC2Ev:near
extern _ZN19FurnitureSubGroup_cD2Ev:near
extern __vector_constructor:near
extern _atexit:near
extern g_subGroupStore:byte
extern sub_856600:near
public FurnitureManager_c_init
.text segment byte public use32 'CODE'
FurnitureManager_c_init:
push offset _ZN19FurnitureSubGroup_cD2Ev
push offset _ZN19FurnitureSubGroup_cC2Ev
push 080h
push 01Ch
push offset g_subGroupStore
call near ptr __vector_constructor
push offset sub_856600
call near ptr _atexit
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
