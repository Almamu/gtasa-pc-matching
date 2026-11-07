.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CWeaponInfo20ms_aWeaponAimOffsetsE:byte
extern unk_c8a8b0:byte
public _sub_5FD860
public loc_5fd879
.text segment byte public use32 'CODE'
_sub_5FD860:
mov al, byte ptr [esp + 4]
test al, al
movsx eax, word ptr [ecx + 06Ch]
je short loc_5fd879
lea eax, [eax + eax*2]
fld dword ptr [eax*8 + unk_c8a8b0]
ret 4
loc_5fd879:
lea ecx, [eax + eax*2]
fld dword ptr [ecx*8 + _ZN11CWeaponInfo20ms_aWeaponAimOffsetsE]
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
