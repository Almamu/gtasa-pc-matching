.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CEventD2Ev:near
extern _vmt_CEvent_8701A8:byte
public _ZN21CEventInteriorUseInfoD2Ev
.text segment byte public use32 'CODE'
_ZN21CEventInteriorUseInfoD2Ev:
mov dword ptr [ecx], offset _vmt_CEvent_8701A8
jmp near ptr _ZN6CEventD2Ev
db 090h,090h,090h,090h,090h
.text ends
end
