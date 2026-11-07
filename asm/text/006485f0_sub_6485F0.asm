.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN4CPed11SetPedStateE9ePedState:near
public _sub_6485F0
.text segment byte public use32 'CODE'
_sub_6485F0:
push esi
mov esi, dword ptr [esp + 8]
mov eax, dword ptr [esi + 0558h]
push eax
push 0
push 0
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
push 0
mov ecx, esi
call near ptr _ZN4CPed11SetPedStateE9ePedState
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
