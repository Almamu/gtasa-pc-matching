.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11Furniture_cC2Ev:near
extern _ZN11Furniture_cD2Ev:near
extern __vector_constructor:near
extern _atexit:near
extern g_furnitureStore:byte
extern sub_856620:near
public sub_84f350
.text segment byte public use32 'CODE'
sub_84f350:
push offset _ZN11Furniture_cD2Ev
push offset _ZN11Furniture_cC2Ev
push 0100h
push 014h
push offset g_furnitureStore
call near ptr __vector_constructor
push offset sub_856620
call near ptr _atexit
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
