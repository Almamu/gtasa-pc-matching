.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN23CEventCreatePartnerTaskD2Ev:near
extern _CTask_87078C__destructor:near
extern _ZN15CTaskSimpleNoneD2Ev:near
extern ___CxxFrameHandler:near
extern _eh_funcinfo_5fa550:byte
public _eh_unwind_5fa550_0
public _eh_unwind_5fa550_1
public _eh_unwind_5fa550_2
public _eh_handler_5fa550
.text segment byte public use32 'CODE'
_eh_unwind_5fa550_0:
lea ecx, [ebp - 084h]
jmp near ptr _CTask_87078C__destructor
_eh_unwind_5fa550_1:
lea ecx, [ebp - 0A8h]
jmp near ptr _ZN15CTaskSimpleNoneD2Ev
_eh_unwind_5fa550_2:
lea ecx, [ebp - 0A0h]
jmp near ptr _ZN23CEventCreatePartnerTaskD2Ev
_eh_handler_5fa550:
mov eax, offset _eh_funcinfo_5fa550
jmp near ptr ___CxxFrameHandler
db 0CCh,0CCh,0CCh,0CCh,0CCh
.text ends
end
