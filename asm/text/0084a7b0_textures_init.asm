.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CSprite2dC2Ev:near
extern _ZN9CSprite2dD2Ev:near
extern __vector_constructor:near
extern _atexit:near
extern _ZN11CTheScripts13ScriptSpritesE:byte
extern sub_856170:near
public textures_init
.text segment byte public use32 'CODE'
textures_init:
push offset _ZN9CSprite2dD2Ev
push offset _ZN9CSprite2dC2Ev
push 080h
push 4
push offset _ZN11CTheScripts13ScriptSpritesE
call near ptr __vector_constructor
push offset sub_856170
call near ptr _atexit
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
