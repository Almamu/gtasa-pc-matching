.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi:near
extern _ZN20CPedGeometryAnalyser17ComputeEntityDirsERK7CEntityP7CVector:near
extern dummy_404350:near
extern fZero:byte
extern sub_5f3660:near
extern sub_5f3bc0:near
extern vector_constructor_403D60:near
public _ZN42CTaskComplexDiveFromAttachedEntityAndGetUp18CreateFirstSubTaskEP4CPed
public loc_657899
public loc_6578de
public loc_6578e1
public loc_65790b
public loc_657930
public loc_657933
public loc_657976
public loc_65798c
public loc_6579a5
public loc_6579b9
public loc_6579d6
.text segment byte public use32 'CODE'
_ZN42CTaskComplexDiveFromAttachedEntityAndGetUp18CreateFirstSubTaskEP4CPed:
sub esp, 070h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 080h]
mov eax, dword ptr [esi + 0FCh]
test eax, eax
push edi
mov ebp, ecx
je near ptr loc_65798c
push eax
push esi
call near ptr sub_5f3bc0
mov ecx, dword ptr [esi + 0FCh]
mov edi, eax
lea eax, [esp + 058h]
push eax
push ecx
call near ptr _ZN20CPedGeometryAnalyser17ComputeEntityDirsERK7CEntityP7CVector
lea edx, [edi + edi*2]
lea eax, [esp + edx*4 + 060h]
mov edx, dword ptr [eax]
lea ebx, [ebp + 014h]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [esi + 0FCh]
mov cl, byte ptr [eax + 036h]
and cl, 7
add esp, 010h
cmp cl, 2
jne near ptr loc_6579a5
cmp edi, 2
je short loc_657899
test edi, edi
jne near ptr loc_6579a5
loc_657899:
fld dword ptr [eax + 04Ch]
fmul dword ptr [ebx + 8]
fld dword ptr [eax + 048h]
fmul dword ptr [ebx + 4]
faddp st(1), st(0)
fld dword ptr [ebx]
fmul dword ptr [eax + 044h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6579a5
push offset dummy_404350
push 4
push 0Ch
lea edx, [esp + 02Ch]
push edx
call near ptr vector_constructor_403D60
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6578de
add eax, 030h
jmp short loc_6578e1
loc_6578de:
lea eax, [esi + 4]
loc_6578e1:
lea ecx, [esp + 010h]
push ecx
mov ecx, dword ptr [esi + 0FCh]
lea edx, [esp + 024h]
push edx
mov edx, dword ptr [eax + 8]
push ecx
push edx
call near ptr sub_5f3660
mov eax, dword ptr [esi + 014h]
add esp, 010h
test eax, eax
lea ecx, [eax + 030h]
jne short loc_65790b
lea ecx, [esi + 4]
loc_65790b:
test eax, eax
fld dword ptr [esp + 030h]
fmul dword ptr [ecx + 4]
fld dword ptr [esp + 034h]
fmul dword ptr [ecx + 8]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx]
faddp st(1), st(0)
fadd dword ptr [esp + 014h]
je short loc_657930
add eax, 030h
jmp short loc_657933
loc_657930:
lea eax, [esi + 4]
loc_657933:
fabs
fld dword ptr [esp + 048h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 04Ch]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 044h]
fmul dword ptr [eax]
faddp st(1), st(0)
fadd dword ptr [esp + 01Ch]
fabs
fxch st(1)
fxch st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_657976
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 060h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [ebx], eax
mov dword ptr [ebx + 4], ecx
mov dword ptr [ebx + 8], edx
jmp short loc_6579a5
loc_657976:
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
mov edx, dword ptr [esp + 07Ch]
mov dword ptr [ebx], eax
mov dword ptr [ebx + 4], ecx
mov dword ptr [ebx + 8], edx
jmp short loc_6579a5
loc_65798c:
mov eax, dword ptr [esi + 014h]
add eax, 010h
mov edx, dword ptr [eax]
lea ecx, [ebp + 014h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
loc_6579a5:
mov eax, dword ptr [esi + 0FCh]
test eax, eax
je short loc_6579b9
mov dword ptr [esi + 077Ch], 040C90FDBh
loc_6579b9:
mov al, byte ptr [ebp + 020h]
test al, al
mov ecx, ebp
je short loc_6579d6
push 0386h
call near ptr _ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret 4
loc_6579d6:
push 01F7h
call near ptr _ZNK31CTaskComplexEvasiveDiveAndGetUp13CreateSubTaskEi
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
