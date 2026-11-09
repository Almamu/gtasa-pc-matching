.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_c8a8ba:byte
extern unk_c8a8be:byte
public _ZN11CWeaponInfo20GetReloadSampleTimeBEb
public loc_73a2ca
.text segment byte public use32 'CODE'
_ZN11CWeaponInfo20GetReloadSampleTimeBEb:
mov al, byte ptr [esp + 4]
test al, al
movsx eax, word ptr [ecx + 06Ch]
je short loc_73a2ca
lea eax, [eax + eax*2]
mov ax, word ptr [eax*8 + unk_c8a8be]
ret 4
loc_73a2ca:
lea ecx, [eax + eax*2]
mov ax, word ptr [ecx*8 + unk_c8a8ba]
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
