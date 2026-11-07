.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11Furniture_cD2Ev:near
extern __vector_destructor:near
extern g_furnitureStore:byte
public sub_856620
.text segment byte public use32 'CODE'
sub_856620:
push offset _ZN11Furniture_cD2Ev
push 0100h
push 014h
push offset g_furnitureStore
call near ptr __vector_destructor
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
