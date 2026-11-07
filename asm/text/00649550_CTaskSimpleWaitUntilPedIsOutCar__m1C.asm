.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _eh_handler_649550:near
public CTaskSimpleWaitUntilPedIsOutCar__m1C
public loc_649586
public loc_6495f6
.text segment byte public use32 'CODE'
CTaskSimpleWaitUntilPedIsOutCar__m1C:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_649550
push eax
mov dword ptr fs:[0], esp
sub esp, 020h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 8]
test eax, eax
jne short loc_649586
mov al, 1
pop esi
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 4
loc_649586:
mov al, byte ptr [esi + 0Ch]
test al, al
je short loc_6495f6
push edi
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 018h]
mov byte ptr [esi + 0Ch], 0
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov edi, dword ptr [esp + 038h]
push edi
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 034h], 0
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esi + 010h]
push 0
push 0
push eax
push ecx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
push edx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [edi + 055Ch]
add esp, 014h
lea ecx, [esp + 8]
mov dword ptr [esp + 030h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
pop edi
loc_6495f6:
mov eax, dword ptr [esi + 8]
mov eax, dword ptr [eax + 046Ch]
mov ecx, dword ptr [esp + 024h]
shr eax, 8
not al
and al, 1
pop esi
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
