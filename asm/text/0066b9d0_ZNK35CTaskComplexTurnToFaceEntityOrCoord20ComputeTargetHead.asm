.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
public _ZNK35CTaskComplexTurnToFaceEntityOrCoord20ComputeTargetHeadingEP4CPed
public loc_66b9e9
public loc_66b9ec
public loc_66ba02
public loc_66ba19
public loc_66ba29
public loc_66ba2c
.text segment byte public use32 'CODE'
_ZNK35CTaskComplexTurnToFaceEntityOrCoord20ComputeTargetHeadingEP4CPed:
mov al, byte ptr [ecx + 010h]
sub esp, 018h
test al, al
je short loc_66ba02
mov eax, dword ptr [ecx + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_66b9e9
lea eax, [ecx + 030h]
jmp short loc_66b9ec
loc_66b9e9:
add eax, 4
loc_66b9ec:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
mov dword ptr [esp + 4], edx
mov dword ptr [esp + 8], eax
jmp short loc_66ba19
loc_66ba02:
add ecx, 014h
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
db 089h,054h,024h,00h ; mov dword ptr [esp], edx
mov dword ptr [esp + 4], eax
mov dword ptr [esp + 8], ecx
loc_66ba19:
mov ecx, dword ptr [esp + 01Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_66ba29
add eax, 030h
jmp short loc_66ba2c
loc_66ba29:
lea eax, [ecx + 4]
loc_66ba2c:
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
lea ecx, [esp + 0Ch]
fsub dword ptr [eax]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 8]
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 0Ch]
push 0
push 0
push edx
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
add esp, 028h
ret 4
db 090h,090h
.text ends
end
