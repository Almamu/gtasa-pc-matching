.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public CPedIntelligence__initDefaultDecisionMaker
public loc_600bd6
public _ZN16CPedIntelligence27RestorePedDecisionMakerTypeEv
.text segment byte public use32 'CODE'
CPedIntelligence__initDefaultDecisionMaker:
_ZN16CPedIntelligence27RestorePedDecisionMakerTypeEv:
mov eax, dword ptr [ecx + 0B4h]
test eax, eax
jne short loc_600bd6
mov eax, dword ptr [ecx + 0B8h]
mov dword ptr [ecx + 0B4h], eax
loc_600bd6:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
