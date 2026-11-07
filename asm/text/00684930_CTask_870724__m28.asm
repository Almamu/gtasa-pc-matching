.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTask_8706F8__constructor:near
extern CVector__Add:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN5CTasknwEj:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _ZNK4CPed7IsAliveEv:near
extern _eh_handler_684930:near
extern aCtaskcomplexbei:byte
extern aTaskbeincouple:byte
extern g_ikChainMan:byte
extern random:near
extern sub_618b60:near
extern sub_6837f0:near
extern sub_683840:near
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_86e104:byte
public _ZN22CTaskComplexBeInCouple14ControlSubTaskEP4CPed
public loc_68498f
public loc_684995
public loc_6849ae
public loc_684a41
public loc_684a5d
public loc_684a6a
public loc_684a79
public loc_684a7c
public loc_684b38
public loc_684b73
public loc_684b76
public loc_684bae
public loc_684be2
public loc_684c15
public loc_684c1d
public loc_684c83
public loc_684ce1
public loc_684ce6
public loc_684ceb
public loc_684cf2
public loc_684cf4
.text segment byte public use32 'CODE'
_ZN22CTaskComplexBeInCouple14ControlSubTaskEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_684930
push eax
mov dword ptr fs:[0], esp
sub esp, 01Ch
push ebx
push ebp
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 010h]
test ecx, ecx
push edi
je near ptr loc_684ce6
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_684ce6
mov al, byte ptr [esi + 014h]
test al, al
mov edi, dword ptr [esp + 03Ch]
push 04BFh
je short loc_684995
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 047Ch]
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_68498f
mov cl, byte ptr [eax + 014h]
test cl, cl
je short loc_6849ae
loc_68498f:
push edi
jmp near ptr loc_684ceb
loc_684995:
mov ecx, dword ptr [esi + 010h]
mov ecx, dword ptr [ecx + 047Ch]
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_68498f
mov cl, byte ptr [eax + 014h]
test cl, cl
je short loc_68498f
loc_6849ae:
cmp dword ptr [eax + 010h], edi
jne short loc_68498f
mov eax, dword ptr [edi + 047Ch]
push 04BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edx, dword ptr [esi + 010h]
mov ebx, eax
mov eax, dword ptr [edx + 047Ch]
push 04BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
push edi
mov ecx, esi
mov ebp, eax
call near ptr sub_683840
mov dword ptr [esp + 010h], eax
mov al, byte ptr [esi + 014h]
test al, al
jne short loc_684a5d
mov ecx, dword ptr [edi + 047Ch]
push 04B8h
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_684a5d
mov ecx, dword ptr [esp + 010h]
add eax, 014h
cmp ecx, 2
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 018h], 0
jne short loc_684a41
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 014h], 0BF866666h
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
jmp short loc_684a5d
loc_684a41:
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 014h], 03F866666h
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax], edx
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], ecx
mov dword ptr [eax + 8], edx
loc_684a5d:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_684a6a
lea edx, [edi + 4]
loc_684a6a:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_684a79
lea eax, [ecx + 030h]
jmp short loc_684a7c
loc_684a79:
add eax, 4
loc_684a7c:
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax]
fsub dword ptr [edx]
fstp dword ptr [esp + 014h]
fst dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fstp dword ptr [esp + 03Ch]
fld dword ptr [esi + 018h]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 03Ch]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
je near ptr loc_68498f
test ebx, ebx
je near ptr loc_68498f
test ebp, ebp
je near ptr loc_68498f
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 041h
jne short loc_684b38
mov al, byte ptr [esi + 014h]
test al, al
je short loc_684b38
push edi
mov ecx, esi
call near ptr sub_6837f0
mov ecx, dword ptr [edi + 047Ch]
push 04BDh
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
jne short loc_684b38
push 02Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 034h], 0
je near ptr loc_684cf2
mov ecx, dword ptr [esi + 010h]
push 0
push 04E20h
push 03F400000h
push ecx
mov ecx, eax
call near ptr CTask_8706F8__constructor
jmp near ptr loc_684cf4
loc_684b38:
mov al, byte ptr [esi + 015h]
test al, al
je near ptr loc_684c1d
fld dword ptr [esp + 014h]
mov eax, dword ptr [edi + 014h]
test eax, eax
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 028h], 0
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
je short loc_684b73
add eax, 030h
jmp short loc_684b76
loc_684b73:
lea eax, [edi + 4]
loc_684b76:
lea edx, [esp + 020h]
push edx
push eax
lea eax, [esp + 01Ch]
push eax
call near ptr CVector__Add
fld dword ptr [esp + 048h]
fcomp dword ptr ds:[unk_86e104]
add esp, 0Ch
fnstsw ax
test ah, 5
jp short loc_684c15
movzx ecx, byte ptr [esi + 01Ch]
mov ebx, dword ptr [esp + 010h]
cmp ebx, ecx
je short loc_684bae
push edi
mov ecx, esi
call near ptr sub_6837f0
loc_684bae:
cmp ebx, 2
jne short loc_684be2
push 041F00000h
push 0FAh
push 03F000000h
lea edx, [esp + 020h]
push edx
push -1
push 0
push edi
push 0
push offset aCtaskcomplexbei
mov ecx, offset g_ikChainMan
call near ptr sub_618b60
mov byte ptr [esi + 01Ch], bl
jmp short loc_684c1d
loc_684be2:
cmp ebx, 1
jne short loc_684c1d
push 041F00000h
push 0FAh
push 03F000000h
lea eax, [esp + 020h]
push eax
push -1
push 0
push edi
push ebx
push offset aCtaskcomplexbei
mov ecx, offset g_ikChainMan
call near ptr sub_618b60
mov byte ptr [esi + 01Ch], bl
jmp short loc_684c1d
loc_684c15:
push edi
mov ecx, esi
call near ptr sub_6837f0
loc_684c1d:
mov al, byte ptr [esi + 016h]
test al, al
je near ptr loc_684ce1
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_684c83
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 050h
jle short loc_684c83
push 0FA0h
push 07D0h
call near ptr random
mov ecx, dword ptr [esi + 010h]
add esp, 8
push 0
push 3
push 01F4h
push 03E800000h
push 0
push 0
push 5
push eax
push ecx
push edi
push offset aTaskbeincouple
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_684c83:
mov edx, dword ptr [esi + 010h]
push edx
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_684ce1
push 064h
push 0
call near ptr random
add esp, 8
cmp eax, 050h
jle short loc_684ce1
push 0FA0h
push 07D0h
call near ptr random
add esp, 8
push 0
push 3
push 01F4h
push 03E800000h
push 0
push 0
push 5
push eax
mov eax, dword ptr [esi + 010h]
push edi
push eax
push offset aTaskbeincouple
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_684ce1:
mov eax, dword ptr [esi + 8]
jmp short loc_684cf4
loc_684ce6:
mov ecx, dword ptr [esp + 03Ch]
push ecx
loc_684ceb:
mov ecx, esi
call near ptr sub_6837f0
loc_684cf2:
xor eax, eax
loc_684cf4:
mov ecx, dword ptr [esp + 02Ch]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
