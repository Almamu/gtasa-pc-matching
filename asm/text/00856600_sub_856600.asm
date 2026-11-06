.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN19FurnitureSubGroup_cD2Ev:near
extern __vector_destructor:near
extern g_subGroupStore:byte
public sub_856600
.text segment byte public use32 'CODE'
sub_856600:
push offset _ZN19FurnitureSubGroup_cD2Ev
push 080h
push 01Ch
push offset g_subGroupStore
call near ptr __vector_destructor
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
