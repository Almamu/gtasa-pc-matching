.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleScratchHead@@QAE@XZ:near
extern CTask_870010__constructor:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN25CTaskComplexKillPedOnFoot14ControlSubTaskEP4CPed:near
extern _ZN25CTaskComplexKillPedOnFoot18CreateFirstSubTaskEP4CPed:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_62b840:near
extern fZero:byte
extern sub_5f1c40:near
extern sub_605550:near
extern unk_86db14:byte
extern unk_c0b034:byte
public _ZN32CTaskComplexKillPedOnFootStealth14ControlSubTaskEP4CPed
public loc_62b87e
public loc_62b8b7
public loc_62b8c5
public loc_62b8da
public loc_62b8e9
public loc_62b8ec
public loc_62b972
public loc_62b975
public loc_62b988
public loc_62ba31
public loc_62ba47
public loc_62bab0
public loc_62bab2
public loc_62bae7
public loc_62bae9
public loc_62bb28
public loc_62bb2a
public loc_62bb79
public loc_62bb9d
public loc_62bba1
public loc_62bbc3
public loc_62bbf0
.text segment byte public use32 'CODE'
_ZN32CTaskComplexKillPedOnFootStealth14ControlSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_62b840
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push esi
mov esi, ecx
mov eax, dword ptr [esi + 010h]
test eax, eax
jne short loc_62b87e
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN25CTaskComplexKillPedOnFoot14ControlSubTaskEP4CPed
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_62b87e:
push ebx
push edi
mov edi, dword ptr [esp + 028h]
push 1
push eax
push edi
call near ptr sub_5f1c40
mov ecx, dword ptr [esi + 044h]
or ebx, 0FFFFFFFFh
add esp, 0Ch
cmp ecx, ebx
jne short loc_62b8c5
test al, al
je short loc_62b8b7
mov eax, dword ptr [esi + 010h]
mov dword ptr [esi + 044h], ebx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je near ptr loc_62b972
lea eax, [ecx + 030h]
jmp near ptr loc_62b975
loc_62b8b7:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 044h], ecx
jmp near ptr loc_62b988
loc_62b8c5:
test al, al
je near ptr loc_62b988
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_62b8da
lea ecx, [edi + 4]
loc_62b8da:
mov eax, dword ptr [esi + 010h]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_62b8e9
lea eax, [edx + 030h]
jmp short loc_62b8ec
loc_62b8e9:
add eax, 4
loc_62b8ec:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
lea ecx, [esp + 0Ch]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 018h]
mov edx, dword ptr [esi + 010h]
fld dword ptr [esp + 010h]
mov ecx, dword ptr [edi + 047Ch]
fmul dword ptr [eax + 014h]
push 1
push edx
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 030h]
call near ptr sub_605550
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_62b988
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[unk_c0b034]
fnstsw ax
test ah, 041h
jne short loc_62b988
mov eax, dword ptr [esi + 010h]
mov dword ptr [esi + 044h], ebx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62b972
lea eax, [ecx + 030h]
jmp short loc_62b975
loc_62b972:
add eax, 4
loc_62b975:
mov edx, dword ptr [eax]
lea ecx, [esi + 038h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
loc_62b988:
mov eax, dword ptr [esi + 044h]
cmp eax, ebx
je near ptr loc_62bba1
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, eax
cmp ecx, 01388h
jle near ptr loc_62bb9d
push 0
push 0
push 0
push 03F800000h
push 0
push 0CEh
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
fld dword ptr [esi + 040h]
fcomp dword ptr ds:[unk_86db14]
fnstsw ax
test ah, 041h
jne short loc_62ba47
mov ecx, dword ptr [esi + 8]
test ecx, ecx
je short loc_62ba47
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03A7h
je short loc_62ba47
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_62ba47
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 0
je short loc_62ba31
mov ecx, dword ptr [esi + 010h]
push ecx
add esi, 038h
push esi
mov ecx, eax
call near ptr CTask_870010__constructor
pop edi
pop ebx
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_62ba31:
pop edi
pop ebx
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_62ba47:
fld dword ptr [esi + 040h]
fcomp dword ptr ds:[unk_86db14]
fnstsw ax
test ah, 041h
jp near ptr loc_62bbf0
mov ecx, dword ptr [esi + 8]
test ecx, ecx
je near ptr loc_62bbf0
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0F4h
je near ptr loc_62bbf0
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_62bbf0
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 1
je short loc_62bab0
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov esi, eax
jmp short loc_62bab2
loc_62bab0:
xor esi, esi
loc_62bab2:
push 020h
mov dword ptr [esp + 024h], ebx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 2
je short loc_62bae7
push 041000000h
push 0
push 0
push 03E8h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_62bae9
loc_62bae7:
xor eax, eax
loc_62bae9:
push eax
mov ecx, esi
mov dword ptr [esp + 024h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 3
je short loc_62bb28
mov ecx, dword ptr [edi + 04D4h]
push 0
push 040800000h
push 4
push ecx
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_62bb2a
loc_62bb28:
xor eax, eax
loc_62bb2a:
push eax
mov ecx, esi
mov dword ptr [esp + 024h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 4
je short loc_62bb79
mov ecx, eax
call near ptr ??0CTaskSimpleScratchHead@@QAE@XZ
push eax
mov ecx, esi
mov dword ptr [esp + 024h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
pop edi
pop ebx
mov eax, esi
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_62bb79:
xor eax, eax
push eax
mov ecx, esi
mov dword ptr [esp + 024h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
pop edi
pop ebx
mov eax, esi
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_62bb9d:
cmp eax, ebx
jne short loc_62bbf0
loc_62bba1:
mov ecx, dword ptr [esi + 8]
test ecx, ecx
je short loc_62bbf0
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03A7h
je short loc_62bbc3
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0F4h
jne short loc_62bbf0
loc_62bbc3:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_62bbf0
push edi
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot18CreateFirstSubTaskEP4CPed
pop edi
pop ebx
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
loc_62bbf0:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 018h]
pop edi
pop ebx
pop esi
mov dword ptr fs:[0], ecx
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
