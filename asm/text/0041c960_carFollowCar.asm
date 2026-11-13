.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle:near
extern __ftol2:near
public _ZN6CCarAI23TellCarToFollowOtherCarEP8CVehicleS1_f
public loc_41c99b
public loc_41c99d
public loc_41c9b5
.text segment byte public use32 'CODE'
_ZN6CCarAI23TellCarToFollowOtherCarEP8CVehicleS1_f:
mov ecx, dword ptr [esp + 8]
push esi
mov esi, dword ptr [esp + 8]
lea eax, [esi + 041Ch]
push eax
mov dword ptr [eax], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
push esi
call near ptr _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle
mov al, byte ptr [esi + 042Dh]
add esp, 4
test al, 2
mov al, byte ptr [esi + 0428h]
mov byte ptr [esi + 03BAh], 034h
jne short loc_41c99b
or al, 010h
jmp short loc_41c99d
loc_41c99b:
and al, 0EFh
loc_41c99d:
mov byte ptr [esi + 0428h], al
mov al, byte ptr [esi + 03D0h]
cmp al, 6
movzx eax, al
ja short loc_41c9b5
mov eax, 6
loc_41c9b5:
fld dword ptr [esp + 010h]
mov byte ptr [esi + 03D0h], al
call near ptr __ftol2
mov byte ptr [esi + 03DEh], al
pop esi
ret
db 090h,090h,090h,090h
.text ends
end
