.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10ListItem_cC2Ev:near
public _ZN17FurnitureEntity_cC2Ev
.text segment byte public use32 'CODE'
_ZN17FurnitureEntity_cC2Ev:
push esi
mov esi, ecx
call near ptr _ZN10ListItem_cC2Ev
mov eax, esi
pop esi
ret
db 090h,090h,090h,090h
.text ends
end
