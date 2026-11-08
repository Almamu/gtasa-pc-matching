.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTask_870754__destructor:near
extern _ZN23CEventCreatePartnerTaskD2Ev:near
extern _ZN15CTaskSimpleNoneD2Ev:near
extern ___CxxFrameHandler:near
extern _eh_funcinfo_5fa290:byte
public _eh_unwind_5fa290_0
public _eh_unwind_5fa290_1
public _eh_unwind_5fa290_2
public _eh_handler_5fa290
.text segment byte public use32 'CODE'
_eh_unwind_5fa290_0:
lea ecx, [ebp - 080h]
jmp near ptr CTask_870754__destructor
_eh_unwind_5fa290_1:
lea ecx, [ebp - 0B0h]
jmp near ptr _ZN15CTaskSimpleNoneD2Ev
_eh_unwind_5fa290_2:
lea ecx, [ebp - 09Ch]
jmp near ptr _ZN23CEventCreatePartnerTaskD2Ev
_eh_handler_5fa290:
mov eax, offset _eh_funcinfo_5fa290
jmp near ptr ___CxxFrameHandler
db 0CCh,0CCh,0CCh,0CCh,0CCh,0CCh,0CCh,0CCh
.text ends
end
