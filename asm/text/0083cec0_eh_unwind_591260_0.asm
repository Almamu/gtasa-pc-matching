.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ___CxxFrameHandler:near
extern __vector_destructor:near
extern _eh_funcinfo_591260:byte
extern _ZN17FurnitureEntity_cD2Ev:near
extern _ZN16FurnitureGroup_cD2Ev:near
public _eh_unwind_591260_0
public _eh_unwind_591260_1
public _eh_handler_591260
.text segment byte public use32 'CODE'
_eh_unwind_591260_0:
push offset _ZN16FurnitureGroup_cD2Ev
push 9
push 0Ch
mov eax, dword ptr [ebp - 010h]
push eax
call near ptr __vector_destructor
ret
_eh_unwind_591260_1:
push offset _ZN17FurnitureEntity_cD2Ev
push 0200h
push 010h
mov eax, dword ptr [ebp - 010h]
add eax, 06Ch
push eax
call near ptr __vector_destructor
ret
_eh_handler_591260:
mov eax, offset _eh_funcinfo_591260
jmp near ptr ___CxxFrameHandler
db 0CCh,0CCh,0CCh,0CCh,0CCh,0CCh,0CCh,0CCh,0CCh,0CCh
.text ends
end
