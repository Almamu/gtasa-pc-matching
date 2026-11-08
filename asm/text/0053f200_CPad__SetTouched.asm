.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
public CPad__SetTouched
public _ZN4CPad15SetInputOccuredEv
.text segment byte public use32 'CODE'
CPad__SetTouched:
_ZN4CPad15SetInputOccuredEv:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ecx + 0120h], eax
ret
db 090h,090h,090h,090h
.text ends
end
