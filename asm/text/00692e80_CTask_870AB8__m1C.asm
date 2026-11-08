.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern __ftol2:near
extern _rand:near
extern sub_690cc0:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_858b8c:byte
extern unk_858c7c:byte
extern unk_858fa0:byte
public CTask_870AB8__m1C
public ?ProcessPed@CTaskSimpleFacial@@UAE_NPAVCPed@@@Z
public loc_692f08
public loc_692f11
public loc_692f20
public loc_692f29
public loc_692f63
.text segment byte public use32 'CODE'
CTask_870AB8__m1C:
?ProcessPed@CTaskSimpleFacial@@UAE_NPAVCPed@@@Z:
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
push edi
push eax
call near ptr sub_690cc0
mov ebx, dword ptr [esp + 018h]
mov ecx, dword ptr [ebx + 018h]
mov edi, eax
push edi
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov edx, dword ptr [ebx + 018h]
push 0A0h
push edx
mov ebp, eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 014h
test eax, eax
je short loc_692f29
cmp edi, 0A0h
jne short loc_692f11
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, 028h
jge short loc_692f08
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858fa0]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [ebp + 024h]
loc_692f08:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
ret 4
loc_692f11:
test ebp, ebp
je short loc_692f20
or byte ptr [ebp + 02Eh], 4
mov dword ptr [ebp + 01Ch], 0C0800000h
loc_692f20:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
ret 4
loc_692f29:
mov al, byte ptr [esi + 010h]
test al, al
jne short loc_692f63
test ebp, ebp
jne short loc_692f20
mov eax, dword ptr [ebx + 018h]
push 040800000h
push edi
push ebp
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
mov eax, dword ptr [esi + 018h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 010h
pop edi
mov dword ptr [esi + 0Ch], eax
mov dword ptr [esi + 8], ecx
mov byte ptr [esi + 010h], 1
pop esi
pop ebp
xor al, al
pop ebx
ret 4
loc_692f63:
test ebp, ebp
je short loc_692f20
lea ecx, [esi + 8]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_692f08
pop edi
pop esi
mov dword ptr [ebp + 01Ch], 0C0800000h
pop ebp
mov al, 1
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
