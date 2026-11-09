.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern unk_858c54:byte
public _ZN7CCamera23IsCamTrackScriptRunningEv
public loc_474886
public loc_47489a
.text segment byte public use32 'CODE'
_ZN7CCamera23IsCamTrackScriptRunningEv:
push ecx
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_474886
fadd dword ptr ds:[unk_858c54]
loc_474886:
fcomp dword ptr [ecx + 0C60h]
fnstsw ax
test ah, 041h
jp short loc_47489a
mov eax, 1
pop ecx
ret
loc_47489a:
xor eax, eax
pop ecx
ret
db 090h,090h
.text ends
end
