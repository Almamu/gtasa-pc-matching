.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN19FurnitureSubGroup_cC2Ev:near
extern _atexit:near
extern g_furnitureMan:byte
extern unknown_libname_180:near
public sub_84f300
.text segment byte public use32 'CODE'
sub_84f300:
mov ecx, offset g_furnitureMan
call near ptr _ZN19FurnitureSubGroup_cC2Ev
push offset unknown_libname_180
call near ptr _atexit
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
