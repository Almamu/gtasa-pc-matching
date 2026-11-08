.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CCheat15m_aCheatsActiveE:byte
extern _ZN6CCheat17m_aCheatFunctionsE:byte
public CCheat__ToggleCheat
public _ZN6CCheat13ActivateCheatEj
public loc_438381
.text segment byte public use32 'CODE'
CCheat__ToggleCheat:
_ZN6CCheat13ActivateCheatEj:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr [eax*4 + _ZN6CCheat17m_aCheatFunctionsE]
test ecx, ecx
je short loc_438381
jmp ecx
loc_438381:
mov cl, byte ptr [eax + _ZN6CCheat15m_aCheatsActiveE]
test cl, cl
sete cl
mov byte ptr [eax + _ZN6CCheat15m_aCheatsActiveE], cl
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
