.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern MI_ESCALATORSTEP:byte
extern MI_ESCALATORSTEP8:byte
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
public ?processPed@CTaskSimpleOnEscalator@@UAE_NPAVCPed@@@Z
public loc_62f54f
public loc_62f57d
.text segment byte public use32 'CODE'
?processPed@CTaskSimpleOnEscalator@@UAE_NPAVCPed@@@Z:
push esi
mov esi, dword ptr [esp + 8]
push esi
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov eax, dword ptr [esi + 0584h]
test eax, eax
je short loc_62f57d
movsx ecx, word ptr [eax + 022h]
movzx edx, word ptr ds:[MI_ESCALATORSTEP]
cmp ecx, edx
je short loc_62f54f
movzx edx, word ptr ds:[MI_ESCALATORSTEP8]
cmp ecx, edx
jne short loc_62f57d
loc_62f54f:
mov ecx, dword ptr [eax + 048h]
mov edx, dword ptr [eax + 044h]
push 0
push 0
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
add esp, 014h
fstp dword ptr [esi + 055Ch]
xor al, al
pop esi
ret 4
loc_62f57d:
mov al, 1
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
