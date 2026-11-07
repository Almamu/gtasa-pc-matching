.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTask_86FA68__constructor:near
extern _ZN15CTaskSimpleChatC2Ei:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN23CTaskSimpleRunTimedAnimC2E12AssocGroupId11AnimationIdffiiPKcb:near
extern _ZN35CTaskComplexTurnToFaceEntityOrCoordC2EP7CEntityff:near
extern _ZN5CTasknwEj:near
extern _ZTV15CTaskSimpleChat:byte
extern __ftol2:near
extern _eh_handler_682630:near
extern _rand:near
extern aChat:byte
extern unk_858b14:byte
extern unk_86fc7c:byte
extern unk_87069c:byte
public _ZN24CTaskComplexPartnerGreet18GetPartnerSequenceEv
public loc_682677
public loc_682679
public loc_6826b3
public loc_6826b5
public loc_682700
public loc_68273d
public loc_682781
public loc_6827b7
public loc_6827f1
public loc_682827
public loc_68285d
public loc_68285f
public loc_68286b
public loc_68295c
public loc_68295e
public loc_68299b
public loc_68299d
public loc_6829d6
public loc_6829d8
public loc_682a2a
public loc_682a2c
public loc_682a78
public loc_682a7a
public loc_682ab5
public loc_682ac0
public loc_682af1
public loc_682af3
public loc_682b22
public loc_682b24
public loc_682b76
public loc_682b78
public loc_682bb4
public loc_682bb6
public loc_682bfb
public loc_682bfd
public loc_682c31
public loc_682c33
public loc_682c37
public loc_682c3f
.text segment byte public use32 'CODE'
_ZN24CTaskComplexPartnerGreet18GetPartnerSequenceEv:
push -1
push offset _eh_handler_682630
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 010h
push ebx
push ebp
push esi
push edi
mov ebx, ecx
push 040h
mov dword ptr [esp + 020h], ebx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 0
je short loc_682677
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov edi, eax
jmp short loc_682679
loc_682677:
xor edi, edi
loc_682679:
or esi, 0FFFFFFFFh
push 028h
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 1
je short loc_6826b3
mov ecx, dword ptr ds:[unk_86fc7c]
mov edx, dword ptr [ebx + 038h]
push 03A83126Fh
push ecx
push edx
mov ecx, eax
call near ptr _ZN35CTaskComplexTurnToFaceEntityOrCoordC2EP7CEntityff
jmp short loc_6826b5
loc_6826b3:
xor eax, eax
loc_6826b5:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov eax, dword ptr [ebx + 074h]
test eax, eax
jne short loc_682700
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 2
je near ptr loc_68285d
push 0
push 040800000h
push 0121h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_68285f
loc_682700:
cmp eax, 1
jne short loc_68273d
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 3
je near ptr loc_68285d
push 0
push 040800000h
push 0122h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_68285f
loc_68273d:
cmp eax, 2
jne short loc_6827b7
mov al, byte ptr [ebx + 058h]
test al, al
push 020h
je short loc_682781
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 4
je near ptr loc_68285d
push 0
push 040800000h
push 0123h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_68285f
loc_682781:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 5
je near ptr loc_68285d
push 0
push 040800000h
push 0124h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp near ptr loc_68285f
loc_6827b7:
cmp eax, 3
jne short loc_6827f1
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 6
je near ptr loc_68285d
push 0
push 040800000h
push 0125h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_68285f
loc_6827f1:
cmp eax, 4
jne short loc_682827
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 7
je short loc_68285d
push 0
push 040800000h
push 0126h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_68285f
loc_682827:
cmp eax, 5
jne short loc_68286b
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 028h], 8
je short loc_68285d
push 0
push 040800000h
push 0127h
push 034h
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_68285f
loc_68285d:
xor eax, eax
loc_68285f:
mov ecx, edi
push eax
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
loc_68286b:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_87069c]
call near ptr __ftol2
mov ebp, 0BB8h
sub ebp, eax
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_87069c]
call near ptr __ftol2
mov ebx, 0BB8h
sub ebx, eax
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_87069c]
call near ptr __ftol2
mov ecx, 0BB8h
sub ecx, eax
mov dword ptr [esp + 014h], ecx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_87069c]
call near ptr __ftol2
mov ecx, 0BB8h
sub ecx, eax
mov dword ptr [esp + 018h], ecx
call near ptr _rand
cmp eax, 03FFFh
mov eax, dword ptr [esp + 01Ch]
mov cl, byte ptr [eax + 058h]
setl byte ptr [esp + 013h]
test cl, cl
je near ptr loc_682ac0
push 0Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 9
je short loc_68295c
mov ecx, eax
call near ptr CTask_86FA68__constructor
jmp short loc_68295e
loc_68295c:
xor eax, eax
loc_68295e:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 0Ah
je short loc_68299b
push 041000000h
push 0
push 0
push 03E8h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_68299d
loc_68299b:
xor eax, eax
loc_68299d:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 0Bh
je short loc_6829d6
push 041000000h
push 0
push 0
push ebp
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_6829d8
loc_6829d6:
xor eax, eax
loc_6829d8:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 034h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 01Ch], esi
test esi, esi
mov dword ptr [esp + 028h], 0Ch
je short loc_682a2a
push 0
push offset aChat
push 01A0h
push ebx
push 0C0800000h
push 040800000h
push 0Ch
push 0
mov ecx, esi
call near ptr _ZN23CTaskSimpleRunTimedAnimC2E12AssocGroupId11AnimationIdffiiPKcb
mov dword ptr [esi], offset _ZTV15CTaskSimpleChat
jmp short loc_682a2c
loc_682a2a:
xor esi, esi
loc_682a2c:
or ebx, 0FFFFFFFFh
push esi
mov ecx, edi
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_682c3f
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 0Dh
je short loc_682a78
mov ecx, dword ptr [esp + 014h]
push 041000000h
push 0
push 0
push ecx
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_682a7a
loc_682a78:
xor eax, eax
loc_682a7a:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 0Eh
je short loc_682ab5
mov edx, dword ptr [esp + 018h]
push edx
mov ecx, eax
call near ptr _ZN15CTaskSimpleChatC2Ei
mov dword ptr [esp + 028h], ebx
jmp near ptr loc_682c37
loc_682ab5:
xor eax, eax
mov dword ptr [esp + 028h], ebx
jmp near ptr loc_682c37
loc_682ac0:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 0Fh
je short loc_682af1
push 041000000h
push 0
push 0
push 03E8h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_682af3
loc_682af1:
xor eax, eax
loc_682af3:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 0Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 010h
je short loc_682b22
mov ecx, eax
call near ptr CTask_86FA68__constructor
jmp short loc_682b24
loc_682b22:
xor eax, eax
loc_682b24:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 034h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 01Ch], esi
test esi, esi
mov dword ptr [esp + 028h], 011h
je short loc_682b76
push 0
push offset aChat
push 01A0h
push ebp
push 0C0800000h
push 040800000h
push 0Ch
push 0
mov ecx, esi
call near ptr _ZN23CTaskSimpleRunTimedAnimC2E12AssocGroupId11AnimationIdffiiPKcb
mov dword ptr [esi], offset _ZTV15CTaskSimpleChat
jmp short loc_682b78
loc_682b76:
xor esi, esi
loc_682b78:
or ebp, 0FFFFFFFFh
push esi
mov ecx, edi
mov dword ptr [esp + 02Ch], ebp
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 012h
je short loc_682bb4
push 041000000h
push 0
push 0
push ebx
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_682bb6
loc_682bb4:
xor eax, eax
loc_682bb6:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], ebp
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov al, byte ptr [esp + 013h]
test al, al
je short loc_682c3f
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 013h
je short loc_682bfb
mov ecx, dword ptr [esp + 014h]
push 041000000h
push 0
push 0
push ecx
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp short loc_682bfd
loc_682bfb:
xor eax, eax
loc_682bfd:
push eax
mov ecx, edi
mov dword ptr [esp + 02Ch], ebp
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 028h], 014h
je short loc_682c31
mov edx, dword ptr [esp + 018h]
push edx
mov ecx, eax
call near ptr _ZN15CTaskSimpleChatC2Ei
jmp short loc_682c33
loc_682c31:
xor eax, eax
loc_682c33:
mov dword ptr [esp + 028h], ebp
loc_682c37:
mov ecx, edi
push eax
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
loc_682c3f:
mov ecx, dword ptr [esp + 020h]
mov eax, edi
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 01Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
