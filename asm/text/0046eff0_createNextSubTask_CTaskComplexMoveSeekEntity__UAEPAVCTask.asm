.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _eh_handler_46eff0:near
extern fZero:byte
extern sub_46f1e0:near
public ?createNextSubTask@CTaskComplexMoveSeekEntity@@UAEPAVCTask@@PAVCPed@@@Z
public loc_46f085
public loc_46f0a0
public loc_46f0aa
public loc_46f0b4
public loc_46f0df
public loc_46f0f0
public loc_46f10f
public loc_46f131
public loc_46f134
public loc_46f191
public loc_46f193
public loc_46f19a
public loc_46f1b2
public loc_46f1b7
public loc_46f1b8
public loc_46f1ba
public loc_46f1bf
public loc_46f1c4
public loc_46f1c6
.text segment byte public use32 'CODE'
?createNextSubTask@CTaskComplexMoveSeekEntity@@UAEPAVCTask@@PAVCPed@@@Z:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_46eff0
push eax
mov dword ptr fs:[0], esp
sub esp, 02Ch
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
push edi
xor edi, edi
test eax, eax
je near ptr loc_46f0aa
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 02CFh
jg near ptr loc_46f0f0
je near ptr loc_46f0df
cmp eax, 0F4h
jg short loc_46f0b4
je short loc_46f0aa
sub eax, 0CBh
je short loc_46f085
sub eax, 010h
jne near ptr loc_46f1c6
push 041000000h
push edi
push edi
push -1
lea ecx, [esp + 024h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov dword ptr [esp + 03Ch], edi
mov edi, dword ptr [esp + 044h]
push edi
lea ecx, [esp + 018h]
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
lea ecx, [esp + 014h]
mov dword ptr [esp + 03Ch], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
jmp near ptr loc_46f1b7
loc_46f085:
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [eax + 0FCh]
test ecx, ecx
push eax
mov ecx, esi
je short loc_46f0a0
push 0CBh
jmp near ptr loc_46f1bf
loc_46f0a0:
mov edx, dword ptr [esi]
call dword ptr [edx + 024h]
jmp near ptr loc_46f1c4
loc_46f0aa:
mov eax, dword ptr [esp + 044h]
push eax
jmp near ptr loc_46f1b8
loc_46f0b4:
cmp eax, 02C0h
jne near ptr loc_46f1c6
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
push eax
mov ecx, esi
jne near ptr loc_46f1ba
push 02CFh
jmp near ptr loc_46f1bf
loc_46f0df:
mov eax, dword ptr [esp + 044h]
mov edx, dword ptr [esi]
push eax
mov ecx, esi
call dword ptr [edx + 024h]
jmp near ptr loc_46f1c4
loc_46f0f0:
sub eax, 0387h
je short loc_46f10f
sub eax, 3
je short loc_46f10f
sub eax, 0Eh
jne near ptr loc_46f1c6
mov ecx, dword ptr [esp + 044h]
push ecx
jmp near ptr loc_46f1b8
loc_46f10f:
mov edi, dword ptr [esp + 044h]
mov edx, dword ptr [esi + 040h]
lea eax, [esp + 8]
push eax
mov eax, dword ptr [esi + 0Ch]
lea ecx, [esi + 040h]
push eax
push edi
call dword ptr [edx]
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_46f131
add eax, 030h
jmp short loc_46f134
loc_46f131:
lea eax, [edi + 4]
loc_46f134:
fld dword ptr [eax]
fsub dword ptr [esp + 8]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 0Ch]
fld st(1)
fmulp st(2), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(2), st(0)
fstp st(0)
fld dword ptr [esi + 018h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_46f19a
fld dword ptr [esi + 020h]
push edi
fcomp dword ptr ds:[fZero]
mov ecx, esi
fnstsw ax
test ah, 044h
jnp short loc_46f191
fld dword ptr [esi + 020h]
fld st(0)
fmul st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
je short loc_46f193
push 0387h
jmp short loc_46f1bf
loc_46f191:
fstp st(0)
loc_46f193:
push 038Ah
jmp short loc_46f1bf
loc_46f19a:
mov al, byte ptr [esi + 048h]
fstp st(0)
test al, 2
je short loc_46f1b2
or al, 4
push edi
mov byte ptr [esi + 048h], al
push 0398h
mov ecx, esi
jmp short loc_46f1bf
loc_46f1b2:
or al, 4
mov byte ptr [esi + 048h], al
loc_46f1b7:
push edi
loc_46f1b8:
mov ecx, esi
loc_46f1ba:
push 0516h
loc_46f1bf:
call near ptr sub_46f1e0
loc_46f1c4:
mov edi, eax
loc_46f1c6:
mov ecx, dword ptr [esp + 034h]
mov eax, edi
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 038h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
