.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Sub:near
extern _ZN23CEventCreatePartnerTaskC2EiP4CPedhf:near
extern _ZN23CEventCreatePartnerTaskD2Ev:near
extern _CTask_87078C__destructor:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN11CTaskSimpleD2Ev:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN24CTaskComplexPartnerGreetC2EPcP4CPedhfi7CVector:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZTV15CTaskSimpleNone:byte
extern _eh_handler_5fa550:near
extern aCompgreetresp:byte
extern g_ikChainMan:byte
extern random:near
extern sub_5f7540:near
extern unk_858628:byte
extern unk_8599d0:byte
public _ZN18CGroupEventHandler20ComputeGreetResponseEP9CPedGroupP4CPedS3_
public loc_5fa5f0
public loc_5fa603
public loc_5fa60f
public loc_5fa612
public loc_5fa650
public loc_5fa652
public loc_5fa780
public loc_5fa7c2
public loc_5fa7fe
.text segment byte public use32 'CODE'
_ZN18CGroupEventHandler20ComputeGreetResponseEP9CPedGroupP4CPedS3_:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_5fa550
push eax
mov dword ptr fs:[0], esp
sub esp, 0B0h
push ebx
push ebp
mov ebp, dword ptr [esp + 0CCh]
test ebp, ebp
push esi
push edi
je near ptr loc_5fa7fe
mov eax, dword ptr [ebp + 047Ch]
push 0390h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je near ptr loc_5fa7fe
mov ecx, dword ptr [esp + 0D0h]
mov eax, dword ptr [ecx + 028h]
test eax, eax
je near ptr loc_5fa7fe
mov eax, dword ptr [eax + 0534h]
cmp eax, 1
jne near ptr loc_5fa7fe
mov eax, dword ptr [ebp + 0598h]
test eax, eax
je near ptr loc_5fa7fe
cmp eax, 1
je near ptr loc_5fa7fe
lea eax, [ecx + 0Ch]
lea ebx, [ecx + 030h]
mov dword ptr [esp + 014h], 0497423F0h
xor edi, edi
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 010h], 7
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5fa5f0:
mov esi, dword ptr [eax]
test esi, esi
je short loc_5fa652
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5fa603
lea ecx, [esi + 4]
loc_5fa603:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5fa60f
add eax, 030h
jmp short loc_5fa612
loc_5fa60f:
lea eax, [ebp + 4]
loc_5fa612:
push ecx
push eax
lea eax, [esp + 020h]
push eax
call near ptr CVector__Sub
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
add esp, 0Ch
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_5fa650
fstp dword ptr [esp + 014h]
mov edi, esi
jmp short loc_5fa652
loc_5fa650:
fstp st(0)
loc_5fa652:
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 010h]
add eax, 4
dec ecx
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 010h], ecx
jne short loc_5fa5f0
test edi, edi
je near ptr loc_5fa7fe
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8599d0]
fnstsw ax
test ah, 5
jnp near ptr loc_5fa7fe
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
je near ptr loc_5fa7fe
push 6
push 0
call near ptr random
push ecx
mov ecx, esp
mov esi, eax
push esi
push 0
mov dword ptr [esp + 02Ch], 0
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [ecx], edx
mov dword ptr [esp + 030h], 0
mov eax, dword ptr [esp + 030h]
push 1
mov dword ptr [ecx + 4], eax
mov dword ptr [esp + 038h], 0
mov edx, dword ptr [esp + 038h]
push ebp
mov dword ptr [ecx + 8], edx
push offset aCompgreetresp
lea ecx, [esp + 068h]
call near ptr _ZN24CTaskComplexPartnerGreetC2EPcP4CPedhfi7CVector
lea ecx, [esp + 024h]
mov dword ptr [esp + 0C8h], 0
call near ptr _ZN11CTaskSimpleC2Ev
mov ebp, offset _ZTV15CTaskSimpleNone
mov dword ptr [esp + 024h], ebp
push 0
push -1
lea eax, [ebx + 0Ch]
push eax
lea ecx, [esp + 054h]
push ecx
push edi
mov ecx, ebx
mov byte ptr [esp + 0DCh], 1
call near ptr sub_5f7540
lea ecx, [esp + 024h]
mov byte ptr [esp + 0C8h], 0
mov dword ptr [esp + 024h], ebp
call near ptr _ZN11CTaskSimpleD2Ev
push 0
push 0
push edi
inc esi
push esi
lea ecx, [esp + 03Ch]
call near ptr _ZN23CEventCreatePartnerTaskC2EiP4CPedhf
mov ebp, dword ptr [esp + 0D4h]
mov eax, dword ptr [ebp + 047Ch]
push 0
lea edx, [esp + 030h]
push edx
lea ecx, [eax + 068h]
mov byte ptr [esp + 0D0h], 2
call near ptr _ZN11CEventGroup3AddER6CEventb
mov eax, dword ptr [esp + 0D0h]
add eax, 0Ch
mov ebx, eax
mov dword ptr [esp + 010h], 8
nop
loc_5fa780:
mov esi, dword ptr [ebx]
test esi, esi
je short loc_5fa7c2
cmp esi, edi
je short loc_5fa7c2
push 01770h
push 0BB8h
call near ptr random
add esp, 8
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push eax
push edi
push esi
push offset aCompgreetresp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_5fa7c2:
mov eax, dword ptr [esp + 010h]
add ebx, 4
dec eax
mov dword ptr [esp + 010h], eax
jne short loc_5fa780
mov eax, dword ptr [esp + 0D0h]
lea ecx, [esp + 02Ch]
mov dword ptr [eax], ebp
mov byte ptr [esp + 0C8h], 0
call near ptr _ZN23CEventCreatePartnerTaskD2Ev
lea ecx, [esp + 048h]
mov dword ptr [esp + 0C8h], 0FFFFFFFFh
call near ptr _CTask_87078C__destructor
loc_5fa7fe:
mov ecx, dword ptr [esp + 0C0h]
pop edi
pop esi
pop ebp
xor eax, eax
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0BCh
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
