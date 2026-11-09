.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern unk_858c54:byte
public _ZN7CCamera22IsCamMoveScriptRunningEv
public loc_4748b6
public loc_4748ca
.text segment byte public use32 'CODE'
_ZN7CCamera22IsCamMoveScriptRunningEv:
push ecx
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_4748b6
fadd dword ptr ds:[unk_858c54]
loc_4748b6:
fcomp dword ptr [ecx + 0CC0h]
fnstsw ax
test ah, 041h
jp short loc_4748ca
mov eax, 1
pop ecx
ret
loc_4748ca:
xor eax, eax
pop ecx
ret
db 090h,090h
.text ends
end
