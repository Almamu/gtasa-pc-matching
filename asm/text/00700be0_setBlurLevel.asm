.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _blurLevel:byte
extern fOne:byte
extern fZero:byte
public _setBlurLevel
public _ZN12CPostEffects30SpeedFXManualSpeedForThisFrameEf
public loc_700bfc
public loc_700c18
.text segment byte public use32 'CODE'
_setBlurLevel:
_ZN12CPostEffects30SpeedFXManualSpeedForThisFrameEf:
fld dword ptr [esp + 4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_700bfc
mov dword ptr ds:[_blurLevel], 0
ret
loc_700bfc:
fld dword ptr [esp + 4]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_700c18
mov dword ptr ds:[_blurLevel], 03F800000h
ret
loc_700c18:
mov eax, dword ptr [esp + 4]
mov dword ptr ds:[_blurLevel], eax
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
