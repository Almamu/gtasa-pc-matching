.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _eh_handler_64b4a0:near
extern sub_646f40:near
extern unk_86fc78:byte
public CTask_86EDE0__m1C
public loc_64b509
public loc_64b52d
public loc_64b52f
public loc_64b58c
.text segment byte public use32 'CODE'
CTask_86EDE0__m1C:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_64b4a0
push eax
mov dword ptr fs:[0], esp
sub esp, 02Ch
push esi
push edi
lea eax, [esp + 8]
push eax
mov esi, ecx
call near ptr sub_646f40
fld dword ptr ds:[unk_86fc78]
mov ecx, dword ptr [esi + 8]
fld dword ptr [ecx + 0Ch]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 044h
jp short loc_64b509
fld dword ptr [ecx + 010h]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 044h
jp short loc_64b509
fld dword ptr [ecx + 014h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 044h
jp short loc_64b509
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[unk_86fc78]
fnstsw ax
test ah, 044h
jnp short loc_64b52d
loc_64b509:
mov edx, dword ptr [esp + 8]
fstp dword ptr [ecx + 018h]
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 010h], eax
mov al, byte ptr [ecx + 01Ch]
and al, 0F0h
or al, 020h
mov dword ptr [ecx + 014h], edx
mov byte ptr [ecx + 01Ch], al
jmp short loc_64b52f
loc_64b52d:
fstp st(0)
loc_64b52f:
mov ecx, dword ptr [esi + 8]
mov edi, dword ptr [esp + 044h]
mov edx, dword ptr [ecx]
push edi
call dword ptr [edx + 01Ch]
test al, al
je short loc_64b58c
push 041000000h
push 0
push 0
push -1
lea ecx, [esp + 024h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push edi
lea ecx, [esp + 018h]
mov dword ptr [esp + 040h], 0
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
lea ecx, [esp + 014h]
mov dword ptr [esp + 03Ch], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
pop edi
mov al, 1
pop esi
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr fs:[0], ecx
add esp, 038h
ret 4
loc_64b58c:
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr [ecx]
push edi
call dword ptr [eax + 01Ch]
mov ecx, dword ptr [esp + 034h]
test al, al
pop edi
setne al
pop esi
mov dword ptr fs:[0], ecx
add esp, 038h
ret 4
db 090h,090h,090h
.text ends
end
