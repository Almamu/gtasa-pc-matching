.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _ZN13CCarEnterExit22IsPlayerToQuitCarEnterERK4CPedRK8CVehicleiP5CTask:near
extern _ZNK4CPed8IsPlayerEv:near
extern unk_86f140:byte
extern unk_86f144:byte
public CTaskComplexWalkRoundCarWhileWandering__m28
public loc_65438f
public loc_6543dd
public loc_6543f8
public loc_6543fd
public loc_654416
public loc_654419
public loc_65449a
public loc_6544d6
public loc_6544df
.text segment byte public use32 'CODE'
CTaskComplexWalkRoundCarWhileWandering__m28:
push esi
mov esi, ecx
mov al, byte ptr [esi + 0Dh]
test al, 2
je short loc_65438f
mov ecx, dword ptr [esp + 8]
and al, 0FDh
mov byte ptr [esi + 0Dh], al
mov eax, dword ptr [esi]
push ecx
mov ecx, esi
call dword ptr [eax + 024h]
pop esi
ret 4
loc_65438f:
push ebx
push ebp
push edi
mov edi, dword ptr [esp + 014h]
mov ecx, edi
mov ebp, 0C8h
xor bl, bl
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6543dd
mov eax, dword ptr [esi + 01Ch]
test eax, eax
je short loc_6543dd
mov ecx, dword ptr [esi + 054h]
cmp ecx, -1
je short loc_6543dd
mov edx, dword ptr [esi + 8]
push edx
push ecx
push eax
push edi
call near ptr _ZN13CCarEnterExit22IsPlayerToQuitCarEnterERK4CPedRK8CVehicleiP5CTask
add esp, 010h
test al, al
je short loc_6543dd
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0389h
jne short loc_6543dd
mov bl, 1
jmp short loc_6543f8
loc_6543dd:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0389h
jne short loc_6543fd
lea ecx, [esi + 024h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_6543fd
loc_6543f8:
mov ebp, 0516h
loc_6543fd:
mov eax, dword ptr [esi + 01Ch]
test eax, eax
je near ptr loc_65449a
mov ecx, dword ptr [eax + 014h]
mov edx, ecx
test edx, edx
je short loc_654416
lea eax, [edx + 030h]
jmp short loc_654419
loc_654416:
add eax, 4
loc_654419:
fld dword ptr [esi + 030h]
fsub dword ptr [eax]
fld dword ptr [esi + 034h]
fsub dword ptr [eax + 4]
fld dword ptr [esi + 038h]
fsub dword ptr [eax + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_86f140]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
je short loc_65449a
fld dword ptr [ecx + 018h]
fmul dword ptr [esi + 044h]
fld dword ptr [ecx + 014h]
fmul dword ptr [esi + 040h]
faddp st(1), st(0)
fld dword ptr [ecx + 010h]
fmul dword ptr [esi + 03Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_86f144]
fnstsw ax
test ah, 5
jnp short loc_65449a
fld dword ptr [esi + 050h]
fmul dword ptr [ecx + 8]
fld dword ptr [esi + 04Ch]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fld dword ptr [ecx]
fmul dword ptr [esi + 048h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_86f144]
fnstsw ax
test ah, 5
jnp short loc_65449a
cmp ebp, 0C8h
je short loc_6544df
loc_65449a:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_6544df
test bl, bl
je short loc_6544d6
mov ecx, dword ptr [edi + 047Ch]
mov esi, dword ptr [ecx + 010h]
test esi, esi
je short loc_6544d6
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010h]
cmp eax, 02BDh
jne short loc_6544d6
mov eax, dword ptr [esi]
push 0
push 0
push edi
mov ecx, esi
call dword ptr [eax + 018h]
loc_6544d6:
pop edi
pop ebp
pop ebx
xor eax, eax
pop esi
ret 4
loc_6544df:
mov eax, dword ptr [esi + 8]
pop edi
pop ebp
pop ebx
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
