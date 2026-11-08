.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
public _ZN21CTaskSimpleStandStill13MakeAbortableEP4CPediPK6CEvent
public loc_4b86af
.text segment byte public use32 'CODE'
_ZN21CTaskSimpleStandStill13MakeAbortableEP4CPediPK6CEvent:
mov eax, dword ptr [esp + 8]
test eax, eax
jne short loc_4b86af
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ecx + 0Ch], eax
mov al, 1
mov dword ptr [ecx + 010h], 0FFFFFFFFh
mov byte ptr [ecx + 014h], al
ret 0Ch
loc_4b86af:
mov al, 1
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
