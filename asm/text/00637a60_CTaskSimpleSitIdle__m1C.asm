.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable8GetRightEv:near
extern CPlaceable__getTopVector:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK11CPedScanner20GetClosestPedInRangeEv:near
extern __ftol2:near
extern _rand:near
extern aTasksitidle:byte
extern fOne:byte
extern g_ikChainMan:byte
extern random:near
extern sub_631260:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_858b90:byte
extern unk_858c7c:byte
extern unk_858cc4:byte
extern unk_859000:byte
extern unk_86e630:byte
public CTaskSimpleSitIdle__m1C
public loc_637a79
public loc_637b16
public loc_637b22
public loc_637b25
public loc_637ba7
public loc_637bb3
public loc_637bb6
public loc_637cbb
public loc_637ccb
public loc_637ce6
public loc_637d1d
public loc_637d28
.text segment byte public use32 'CODE'
CTaskSimpleSitIdle__m1C:
sub esp, 01Ch
push ebx
mov ebx, ecx
mov eax, dword ptr [ebx + 010h]
test eax, eax
push esi
mov esi, dword ptr [esp + 028h]
push edi
jne short loc_637a79
push esi
call near ptr sub_631260
loc_637a79:
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne near ptr loc_637ccb
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 02Ch], eax
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, 5
jge near ptr loc_637ccb
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 0124h]
call near ptr _ZNK11CPedScanner20GetClosestPedInRangeEv
mov edi, eax
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 02Ch], eax
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_86e630]
call near ptr __ftol2
mov ecx, 0BB8h
sub ecx, eax
test edi, edi
mov dword ptr [esp + 02Ch], ecx
fild dword ptr [esp + 02Ch]
fstp dword ptr [esp + 0Ch]
je near ptr loc_637ba7
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_637b16
lea ecx, [esi + 4]
loc_637b16:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_637b22
add eax, 030h
jmp short loc_637b25
loc_637b22:
lea eax, [edi + 4]
loc_637b25:
fld dword ptr [eax]
lea edx, [esp + 01Ch]
fsub dword ptr [ecx]
push edx
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
mov ecx, esi
fstp dword ptr [esp + 01Ch]
call near ptr CPlaceable__getTopVector
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 8]
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 041h
jne short loc_637ba7
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 019h
jge short loc_637ba7
fld dword ptr [esp + 0Ch]
push 0
push 3
push 02EEh
push 03E800000h
push 0
push 0
push 5
call near ptr __ftol2
push eax
push edi
jmp near ptr loc_637cbb
loc_637ba7:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_637bb3
add eax, 030h
jmp short loc_637bb6
loc_637bb3:
lea eax, [esi + 4]
loc_637bb6:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
call near ptr _rand
mov dword ptr [esp + 02Ch], eax
fild dword ptr [esp + 02Ch]
lea ecx, [esp + 01Ch]
push ecx
mov ecx, esi
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b90]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 030h]
call near ptr CPlaceable__getTopVector
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 024h]
fxch st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
call near ptr _rand
mov dword ptr [esp + 02Ch], eax
fild dword ptr [esp + 02Ch]
lea edx, [esp + 01Ch]
push edx
mov ecx, esi
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_859000]
fsub dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 030h]
call near ptr _ZNK10CPlaceable8GetRightEv
fld dword ptr [esp + 02Ch]
push 0
fmul dword ptr [eax]
push 3
fld dword ptr [esp + 034h]
push 02EEh
fmul dword ptr [eax + 4]
push 03E800000h
fld dword ptr [esp + 03Ch]
push 0
fmul dword ptr [eax + 8]
lea eax, [esp + 024h]
push eax
fstp dword ptr [esp + 03Ch]
fxch st(1)
push -1
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 028h]
call near ptr __ftol2
push eax
push 0
loc_637cbb:
push esi
mov ecx, offset g_ikChainMan
push offset aTasksitidle
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_637ccb:
mov al, byte ptr [ebx + 01Ch]
test al, al
je short loc_637d28
mov al, byte ptr [ebx + 01Dh]
test al, al
je short loc_637ce6
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ebx + 014h], ecx
mov byte ptr [ebx + 01Dh], 0
loc_637ce6:
mov eax, dword ptr [ebx + 014h]
mov edx, dword ptr [ebx + 018h]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, eax
cmp edi, edx
sbb al, al
inc al
test al, al
je short loc_637d28
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_637d1d
push 02EEh
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_637d1d:
pop edi
pop esi
mov al, 1
pop ebx
add esp, 01Ch
ret 4
loc_637d28:
pop edi
pop esi
xor al, al
pop ebx
add esp, 01Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
