.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
public CPad__GetLastTouched
public _ZN4CPad15InputHowLongAgoEv
.text segment byte public use32 'CODE'
CPad__GetLastTouched:
_ZN4CPad15InputHowLongAgoEv:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, dword ptr [ecx + 0120h]
ret
db 090h,090h,090h,090h
.text ends
end
