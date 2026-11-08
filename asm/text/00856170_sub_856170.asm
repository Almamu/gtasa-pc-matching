.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CSprite2dD2Ev:near
extern __vector_destructor:near
extern _ZN11CTheScripts13ScriptSpritesE:byte
public sub_856170
.text segment byte public use32 'CODE'
sub_856170:
push offset _ZN9CSprite2dD2Ev
push 080h
push 4
push offset _ZN11CTheScripts13ScriptSpritesE
call near ptr __vector_destructor
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
