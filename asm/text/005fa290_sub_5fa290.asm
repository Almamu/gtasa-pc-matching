.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTask_870754__destructor:near
extern CVector__Sub:near
extern _ZN23CEventCreatePartnerTaskC2EiP4CPedhf:near
extern _ZN23CEventCreatePartnerTaskD2Ev:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN11CTaskSimpleD2Ev:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN23CTaskComplexPartnerDealC2EPcP4CPedhf7CVector:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZTV15CTaskSimpleNone:byte
extern _eh_handler_5fa290:near
extern aCompdodealresp:byte
extern g_ikChainMan:byte
extern random:near
extern sub_5f7540:near
extern unk_858628:byte
extern unk_8599d0:byte
public sub_5fa290
public loc_5fa330
public loc_5fa343
public loc_5fa356
public loc_5fa359
public loc_5fa397
public loc_5fa399
public loc_5fa4b2
public loc_5fa4f5
public loc_5fa531
.text segment byte public use32 'CODE'
sub_5fa290:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_5fa290
push eax
mov dword ptr fs:[0], esp
sub esp, 0A8h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 0C8h]
test esi, esi
push edi
je near ptr loc_5fa531
mov eax, dword ptr [esi + 047Ch]
push 0390h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je near ptr loc_5fa531
mov ecx, dword ptr [esp + 0C8h]
mov eax, dword ptr [ecx + 028h]
test eax, eax
je near ptr loc_5fa531
mov eax, dword ptr [eax + 0534h]
cmp eax, 1
jne near ptr loc_5fa531
mov eax, dword ptr [esi + 0598h]
test eax, eax
je near ptr loc_5fa531
cmp eax, 1
je near ptr loc_5fa531
lea ebp, [ecx + 030h]
mov dword ptr [esp + 014h], 0497423F0h
xor edi, edi
lea ebx, [ecx + 0Ch]
mov dword ptr [esp + 010h], 7
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5fa330:
mov esi, dword ptr [ebx]
test esi, esi
je short loc_5fa399
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5fa343
lea ecx, [esi + 4]
loc_5fa343:
mov edx, dword ptr [esp + 0CCh]
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_5fa356
add eax, 030h
jmp short loc_5fa359
loc_5fa356:
lea eax, [edx + 4]
loc_5fa359:
push ecx
push eax
lea eax, [esp + 024h]
push eax
call near ptr CVector__Sub
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
add esp, 0Ch
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_5fa397
fstp dword ptr [esp + 014h]
mov edi, esi
jmp short loc_5fa399
loc_5fa397:
fstp st(0)
loc_5fa399:
mov eax, dword ptr [esp + 010h]
add ebx, 4
dec eax
mov dword ptr [esp + 010h], eax
jne short loc_5fa330
test edi, edi
je near ptr loc_5fa531
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8599d0]
fnstsw ax
test ah, 5
jnp near ptr loc_5fa531
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
je near ptr loc_5fa531
mov ebx, dword ptr [esp + 0CCh]
sub esp, 0Ch
mov ecx, esp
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
push ebx
mov dword ptr [ecx + 8], edx
push offset aCompdodealresp
lea ecx, [esp + 060h]
call near ptr _ZN23CTaskComplexPartnerDealC2EPcP4CPedhf7CVector
lea ecx, [esp + 014h]
mov dword ptr [esp + 0C0h], 0
call near ptr _ZN11CTaskSimpleC2Ev
mov esi, offset _ZTV15CTaskSimpleNone
mov dword ptr [esp + 014h], esi
push 0
push -1
lea eax, [ebp + 0Ch]
push eax
lea ecx, [esp + 050h]
push ecx
push edi
mov ecx, ebp
mov byte ptr [esp + 0D4h], 1
call near ptr sub_5f7540
lea ecx, [esp + 014h]
mov byte ptr [esp + 0C0h], 0
mov dword ptr [esp + 014h], esi
call near ptr _ZN11CTaskSimpleD2Ev
push 0
push 0
push edi
push 0
lea ecx, [esp + 038h]
call near ptr _ZN23CEventCreatePartnerTaskC2EiP4CPedhf
mov eax, dword ptr [ebx + 047Ch]
push 0
lea edx, [esp + 02Ch]
push edx
lea ecx, [eax + 068h]
mov byte ptr [esp + 0C8h], 2
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ebp, dword ptr [esp + 0C8h]
add ebp, 0Ch
mov dword ptr [esp + 010h], 8
loc_5fa4b2:
mov esi, dword ptr [ebp]
test esi, esi
je short loc_5fa4f5
cmp esi, edi
je short loc_5fa4f5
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
push offset aCompdodealresp
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_5fa4f5:
mov eax, dword ptr [esp + 010h]
add ebp, 4
dec eax
mov dword ptr [esp + 010h], eax
jne short loc_5fa4b2
mov eax, dword ptr [esp + 0C8h]
lea ecx, [esp + 028h]
mov dword ptr [eax], ebx
mov byte ptr [esp + 0C0h], 0
call near ptr _ZN23CEventCreatePartnerTaskD2Ev
lea ecx, [esp + 044h]
mov dword ptr [esp + 0C0h], 0FFFFFFFFh
call near ptr CTask_870754__destructor
loc_5fa531:
mov ecx, dword ptr [esp + 0B8h]
pop edi
pop esi
pop ebp
xor eax, eax
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0B4h
ret
db 090h,090h,090h,090h
.text ends
end
