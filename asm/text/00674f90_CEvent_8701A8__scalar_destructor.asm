.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN21CEventInteriorUseInfoD2Ev:near
extern _ZN6CEventdlEPv:near
public _CEvent_8701A8__scalar_destructor
public loc_674fa8
.text segment byte public use32 'CODE'
_CEvent_8701A8__scalar_destructor:
push esi
mov esi, ecx
call near ptr _ZN21CEventInteriorUseInfoD2Ev
test byte ptr [esp + 8], 1
je short loc_674fa8
push esi
call near ptr _ZN6CEventdlEPv
add esp, 4
loc_674fa8:
mov eax, esi
pop esi
ret 4
db 090h,090h
.text ends
end
