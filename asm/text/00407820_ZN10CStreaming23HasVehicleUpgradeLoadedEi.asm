.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN17CVehicleModelInfo17ms_linkedUpgradesE:byte
extern _ZNK17CVehicleModelInfo18CLinkedUpgradeList16FindOtherUpgradeEs:near
extern unk_8e4cd0:byte
public _ZN10CStreaming23HasVehicleUpgradeLoadedEi
public loc_40785a
.text segment byte public use32 'CODE'
_ZN10CStreaming23HasVehicleUpgradeLoadedEi:
mov eax, dword ptr [esp + 4]
lea ecx, [eax + eax*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], 1
push ebx
sete bl
test bl, bl
je short loc_40785a
push eax
mov ecx, offset _ZN17CVehicleModelInfo17ms_linkedUpgradesE
call near ptr _ZNK17CVehicleModelInfo18CLinkedUpgradeList16FindOtherUpgradeEs
movsx eax, ax
cmp eax, -1
je short loc_40785a
lea edx, [eax + eax*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
sete al
pop ebx
ret
loc_40785a:
mov al, bl
pop ebx
ret
db 090h,090h
.text ends
end
