.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern fMinusOne:byte
extern fOne:byte
extern sub_4ab700:near
extern sub_4ab760:near
extern sub_4d68e0:near
extern sub_61ab00:near
extern sub_61bb10:near
extern unk_858628:byte
public ?processPed@CTaskSimpleRunNamedAnim@@UAE_NPAVCPed@@@Z
public loc_61bf37
public loc_61bfa9
public loc_61bfac
public loc_61bff5
public loc_61bff6
public loc_61c000
public loc_61c01e
public loc_61c03c
public loc_61c061
public loc_61c089
public loc_61c091
public loc_61c09e
public loc_61c0b1
.text segment byte public use32 'CODE'
?processPed@CTaskSimpleRunNamedAnim@@UAE_NPAVCPed@@@Z:
sub esp, 0Ch
push esi
mov esi, ecx
test byte ptr [esi + 0Ch], 040h
push edi
mov edi, dword ptr [esp + 018h]
je short loc_61bf37
push edi
call near ptr sub_61ab00
loc_61bf37:
mov cl, byte ptr [esi + 0Ch]
test cl, 1
je near ptr loc_61c000
test cl, 020h
jne near ptr loc_61bff6
mov eax, dword ptr [esi + 03Ch]
mov ecx, dword ptr [edi + 018h]
push ebx
push eax
push 1
push ecx
call near ptr sub_4d68e0
add esp, 0Ch
push 0
push 3
lea edx, [esp + 014h]
push edx
mov ecx, edi
mov ebx, eax
mov dword ptr [esp + 018h], 0
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
fld dword ptr [esi + 038h]
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jne short loc_61bff5
test ebx, ebx
je short loc_61bff5
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_61bfa9
add eax, 030h
jmp short loc_61bfac
loc_61bfa9:
lea eax, [edi + 4]
loc_61bfac:
fld dword ptr [eax]
fsub dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 010h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 014h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_61bff5
or byte ptr [ebx + 02Eh], 4
fld dword ptr [esi + 038h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [ebx + 01Ch]
loc_61bff5:
pop ebx
loc_61bff6:
pop edi
mov al, 1
pop esi
add esp, 0Ch
ret 4
loc_61c000:
mov eax, dword ptr [esi + 03Ch]
test eax, eax
je short loc_61bff6
mov edx, dword ptr [eax + 4]
test edx, edx
je short loc_61bff6
test cl, 2
je short loc_61c03c
mov eax, dword ptr [esi + 05Ch]
test al, 8
je short loc_61c01e
test al, 2
je short loc_61c03c
loc_61c01e:
mov ecx, dword ptr [edi + 047Ch]
push 1
add ecx, 068h
call near ptr sub_4ab760
mov ecx, dword ptr [edi + 047Ch]
add ecx, 068h
call near ptr sub_4ab700
loc_61c03c:
mov al, byte ptr [esi + 04Ch]
test al, al
je short loc_61c061
lea ecx, [esi + 044h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_61c061
test byte ptr [esi + 05Ch], 8
je short loc_61c09e
mov eax, dword ptr [esi]
push 0
push 0
push edi
mov ecx, esi
call dword ptr [eax + 018h]
loc_61c061:
mov eax, dword ptr [esi + 8]
test eax, eax
jne short loc_61c091
mov ecx, dword ptr [esi + 03Ch]
mov edx, dword ptr [edi + 018h]
push ecx
push 1
push edx
call near ptr sub_4d68e0
add esp, 0Ch
test eax, eax
je short loc_61c089
mov ecx, dword ptr [eax + 038h]
test ecx, ecx
jne near ptr loc_61bff6
loc_61c089:
push edi
mov ecx, esi
call near ptr sub_61bb10
loc_61c091:
mov al, byte ptr [esi + 0Ch]
pop edi
and al, 1
pop esi
add esp, 0Ch
ret 4
loc_61c09e:
mov ecx, dword ptr [esi + 8]
test ecx, ecx
je short loc_61c0b1
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
loc_61c0b1:
or byte ptr [esi + 0Ch], 1
pop edi
mov dword ptr [esi + 8], 0
mov al, 1
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
