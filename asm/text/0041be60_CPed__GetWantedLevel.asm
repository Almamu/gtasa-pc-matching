.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public CPed__GetWantedLevel
public _ZN10CPlayerPed14GetWantedLevelEv
public loc_41be70
.text segment byte public use32 'CODE'
CPed__GetWantedLevel:
_ZN10CPlayerPed14GetWantedLevelEv:
mov eax, dword ptr [ecx + 0480h]
test eax, eax
je short loc_41be70
mov eax, dword ptr [eax]
mov eax, dword ptr [eax + 02Ch]
ret
loc_41be70:
xor eax, eax
mov eax, dword ptr [eax + 02Ch]
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
