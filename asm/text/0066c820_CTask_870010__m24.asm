.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN16CPedIntelligence20SetTaskDuckSecondaryEt:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN35CTaskComplexTurnToFaceEntityOrCoordC2EP7CEntityff:near
extern _ZN35CTaskComplexTurnToFaceEntityOrCoordC2ERK7CVectorff:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_66c820:near
extern _rand:near
extern aTaskinvdisturb:byte
extern dummy_4B8CA0:near
extern g_ikChainMan:byte
extern unk_858c7c:byte
extern unk_858cc4:byte
extern unk_863c1c:byte
extern unk_86fc80:byte
public CTask_870010__m24
public loc_66c89b
public loc_66c8a2
public loc_66c8e4
public loc_66c8e9
public loc_66c8ee
public loc_66c8fa
public loc_66c8fd
public loc_66c97a
public loc_66c98a
public loc_66c9d6
public loc_66ca16
.text segment byte public use32 'CODE'
CTask_870010__m24:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_66c820
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push ebx
push esi
mov esi, dword ptr [esp + 024h]
mov eax, dword ptr [esi + 047Ch]
mov ebx, ecx
push edi
lea ecx, [eax + 038h]
call near ptr dummy_4B8CA0
mov edi, eax
test edi, edi
je near ptr loc_66c8ee
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 4]
cmp eax, 03Eh
jne short loc_66c8a2
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
push 0
push 0
fmul dword ptr ds:[unk_858c7c]
push 0
push 03F800000h
mov ecx, esi
fcomp dword ptr ds:[unk_858cc4]
push 0
fnstsw ax
test ah, 5
jp short loc_66c89b
push 0CCh
jmp short loc_66c8e9
loc_66c89b:
push 0CAh
jmp short loc_66c8e9
loc_66c8a2:
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 4]
cmp eax, 03Fh
jne short loc_66c8ee
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
push 0
push 0
fmul dword ptr ds:[unk_858c7c]
push 0
push 03F800000h
mov ecx, esi
fcomp dword ptr ds:[unk_858cc4]
push 0
fnstsw ax
test ah, 5
jp short loc_66c8e4
push 0CCh
jmp short loc_66c8e9
loc_66c8e4:
push 0CBh
loc_66c8e9:
call near ptr _ZN4CPed3SayEtjfhhh
loc_66c8ee:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_66c8fa
add eax, 030h
jmp short loc_66c8fd
loc_66c8fa:
lea eax, [esi + 4]
loc_66c8fd:
fld dword ptr [ebx + 014h]
lea edi, [ebx + 0Ch]
fsub dword ptr [eax + 8]
lea ecx, [esp + 0Ch]
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
fsub dword ptr [eax]
fstp dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 018h]
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_863c1c]
fnstsw ax
test ah, 5
jp short loc_66c97a
push 0
push 3
push 01F4h
push 03E800000h
push 0
push edi
push -1
push 01388h
push 0
push esi
push offset aTaskinvdisturb
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
jmp short loc_66c98a
loc_66c97a:
mov ecx, dword ptr [esi + 047Ch]
push 01388h
call near ptr _ZN16CPedIntelligence20SetTaskDuckSecondaryEt
loc_66c98a:
mov eax, dword ptr [ebx + 018h]
test eax, eax
push 028h
je short loc_66c9d6
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 0
je short loc_66ca16
mov ecx, dword ptr ds:[unk_86fc80]
mov edx, dword ptr [ebx + 018h]
push ecx
push 040400000h
push edx
mov ecx, eax
call near ptr _ZN35CTaskComplexTurnToFaceEntityOrCoordC2EP7CEntityff
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_66c9d6:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 1
je short loc_66ca16
mov ecx, dword ptr ds:[unk_86fc80]
push ecx
push 040400000h
push edi
mov ecx, eax
call near ptr _ZN35CTaskComplexTurnToFaceEntityOrCoordC2ERK7CVectorff
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_66ca16:
mov ecx, dword ptr [esp + 018h]
pop edi
pop esi
xor eax, eax
pop ebx
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
db 090h,090h,090h,090h
.text ends
end
