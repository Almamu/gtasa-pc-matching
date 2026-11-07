.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN39CTaskComplexAvoidOtherPedWhileWanderingC2EP4CPedRK7CVectori:near
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern CheckTaskGoToPOINT:near
extern _ZN24CTaskComplexPartnerShoveC2EPcP4CPedhfi7CVector:near
extern _ZN5CTasknwEj:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _eh_handler_4c2610:near
extern aComppotpedcoll:byte
extern sub_601d70:near
public _ZN13CEventHandler34ComputePotentialPedCollideResponseEP6CEventP5CTaskS3_
public loc_4c2663
public loc_4c26ed
public loc_4c26f7
public loc_4c2727
public loc_4c2749
public loc_4c2756
public loc_4c2784
public loc_4c2787
public loc_4c2793
public loc_4c2796
public loc_4c27d3
public loc_4c27db
public loc_4c2808
public loc_4c280a
public loc_4c281b
public loc_4c281e
.text segment byte public use32 'CODE'
_ZN13CEventHandler34ComputePotentialPedCollideResponseEP6CEventP5CTaskS3_:
push -1
push offset _eh_handler_4c2610
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 014h
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 034h]
mov ebp, dword ptr [edi + 020h]
xor esi, esi
cmp ebp, esi
mov ebx, ecx
mov dword ptr [esp + 014h], ebp
je near ptr loc_4c281e
mov eax, dword ptr [esp + 03Ch]
push eax
mov dword ptr [esp + 014h], 4
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_4c2663
mov ecx, dword ptr [edi + 024h]
mov dword ptr [esp + 010h], ecx
loc_4c2663:
movsx eax, word ptr [edi + 0Eh]
cmp eax, 0C8h
je near ptr loc_4c281b
cmp eax, 0395h
je short loc_4c26f7
cmp eax, 04B9h
jne near ptr loc_4c281e
push 074h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
cmp eax, esi
mov dword ptr [esp + 02Ch], 1
je short loc_4c26ed
sub esp, 0Ch
mov edx, esp
push 1
mov dword ptr [esp + 028h], 0
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx], ecx
push 03F000000h
mov dword ptr [esp + 030h], 0
mov ecx, dword ptr [esp + 030h]
mov dword ptr [edx + 4], ecx
push 1
mov dword ptr [esp + 038h], 0
mov ecx, dword ptr [esp + 038h]
push ebp
mov dword ptr [edx + 8], ecx
push offset aComppotpedcoll
mov ecx, eax
call near ptr _ZN24CTaskComplexPartnerShoveC2EPcP4CPedhfi7CVector
mov dword ptr [ebx + 024h], eax
jmp near ptr loc_4c281e
loc_4c26ed:
xor eax, eax
mov dword ptr [ebx + 024h], eax
jmp near ptr loc_4c281e
loc_4c26f7:
mov edx, dword ptr [ebx]
mov eax, dword ptr [edx + 047Ch]
push 04B7h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov ecx, dword ptr [esp + 010h]
cmp eax, esi
setne byte ptr [esp + 03Ch]
cmp ecx, 4
jle near ptr loc_4c27db
cmp eax, esi
je short loc_4c2727
mov esi, dword ptr [eax + 010h]
loc_4c2727:
test eax, eax
je near ptr loc_4c27db
test esi, esi
je near ptr loc_4c27db
mov eax, dword ptr [esi + 0480h]
test eax, eax
je short loc_4c2749
mov ebp, dword ptr [esi + 0534h]
jmp short loc_4c2756
loc_4c2749:
mov ecx, dword ptr [esi + 047Ch]
call near ptr sub_601d70
mov ebp, eax
loc_4c2756:
mov eax, dword ptr [ebx]
mov eax, dword ptr [eax + 047Ch]
push 038Bh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edi, eax
test edi, edi
je short loc_4c27d3
cmp ebp, 6
jge short loc_4c27d3
mov eax, dword ptr [ebx]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4c2784
add ecx, 030h
jmp short loc_4c2787
loc_4c2784:
lea ecx, [eax + 4]
loc_4c2787:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_4c2793
add eax, 030h
jmp short loc_4c2796
loc_4c2793:
lea eax, [esi + 4]
loc_4c2796:
push ecx
push eax
lea ecx, [esp + 020h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], 0
call near ptr CVector__MagnitudeSqr
fld dword ptr [edi + 01Ch]
fmul dword ptr [edi + 01Ch]
fxch st(1)
fsub st(0), st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_4c27d3
mov dword ptr [esp + 010h], 4
loc_4c27d3:
mov edi, dword ptr [esp + 034h]
mov ebp, dword ptr [esp + 014h]
loc_4c27db:
push 060h
lea esi, [edi + 014h]
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 0
je short loc_4c2808
mov edx, dword ptr [esp + 010h]
push edx
push esi
push ebp
mov ecx, eax
call near ptr _ZN39CTaskComplexAvoidOtherPedWhileWanderingC2EP4CPedRK7CVectori
jmp short loc_4c280a
loc_4c2808:
xor eax, eax
loc_4c280a:
mov cl, byte ptr [esp + 03Ch]
test cl, cl
mov dword ptr [ebx + 024h], eax
je short loc_4c281e
or byte ptr [eax + 05Ch], 4
jmp short loc_4c281e
loc_4c281b:
mov dword ptr [ebx + 024h], esi
loc_4c281e:
mov ecx, dword ptr [esp + 024h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 020h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
