.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN23CEventCreatePartnerTaskD2Ev:near
extern _ZN16CEventGroupEventD2Ev:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN5CTaskdlEPv:near
extern _ZN6CEventdlEPv:near
extern ___CxxFrameHandler:near
extern _eh_funcinfo_65e200:byte
public _eh_unwind_65e200_0
public _eh_unwind_65e200_1
public _eh_unwind_65e200_2
public _eh_unwind_65e200_3
public _eh_unwind_65e200_4
public _eh_unwind_65e200_5
public _eh_handler_65e200
.text segment byte public use32 'CODE'
_eh_unwind_65e200_0:
mov eax, dword ptr [ebp - 060h]
push eax
call near ptr _ZN6CEventdlEPv
pop ecx
ret
_eh_unwind_65e200_1:
lea ecx, [ebp - 05Ch]
jmp near ptr _ZN16CEventGroupEventD2Ev
_eh_unwind_65e200_2:
mov eax, dword ptr [ebp + 4]
push eax
call near ptr _ZN5CTaskdlEPv
pop ecx
ret
_eh_unwind_65e200_3:
lea ecx, [ebp - 05Ch]
jmp near ptr _ZN19CEventScriptCommandD2Ev
_eh_unwind_65e200_4:
lea ecx, [ebp - 028h]
jmp near ptr _ZN23CEventCreatePartnerTaskD2Ev
_eh_unwind_65e200_5:
lea ecx, [ebp - 044h]
jmp near ptr _ZN23CEventCreatePartnerTaskD2Ev
_eh_handler_65e200:
mov eax, offset _eh_funcinfo_65e200
jmp near ptr ___CxxFrameHandler
.text ends
end
