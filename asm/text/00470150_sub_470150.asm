.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskSimpleAffectSecondaryBehaviour__ctor:near
extern CTaskSimpleRunNamedAnim__ctor:near
extern ScriptParams:byte
extern _ZN14CRunningScript17CollectParametersEs:near
extern _ZN14CRunningScript19GivePedScriptedTaskEiP5CTaski:near
extern _ZN14CRunningScript23ReadTextLabelFromScriptEPch:near
extern _ZN5CTasknwEj:near
extern _ZN14CTaskSequences18ms_iActiveSequenceE:byte
extern _eh_handler_470150:near
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
extern unk_a43c94:byte
public sub_470150
public loc_4701c0
public loc_4701e5
public loc_4701ec
public loc_4701f5
public loc_47021f
public loc_470224
public loc_470231
public loc_470241
public loc_470248
public loc_470258
public loc_47026b
public loc_4702bf
public loc_4702c6
public loc_470309
public loc_47030b
public loc_470345
public loc_470347
public loc_47034d
.text segment byte public use32 'CODE'
sub_470150:
push -1
push offset _eh_handler_470150
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 03Ch
push ebx
push ebp
push esi
push edi
push 1
mov esi, ecx
mov byte ptr [esp + 017h], 0
mov bl, 1
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
push 018h
lea ecx, [esp + 038h]
push ecx
mov ecx, esi
mov dword ptr [esp + 024h], eax
call near ptr _ZN14CRunningScript23ReadTextLabelFromScriptEPch
push 010h
lea edx, [esp + 028h]
push edx
mov ecx, esi
call near ptr _ZN14CRunningScript23ReadTextLabelFromScriptEPch
mov eax, dword ptr [esp + 05Ch]
cmp eax, 088Ah
jg short loc_4701e5
je short loc_4701c0
cmp eax, 0605h
je short loc_4701ec
cmp eax, 0812h
jne short loc_4701f5
xor bl, bl
jmp short loc_4701ec
loc_4701c0:
db 068h,08h,00h,00h,00h ; push 8
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[unk_a43c90]
mov eax, dword ptr ds:[unk_a43c94]
test ecx, ecx
setne bl
test eax, eax
setne byte ptr [esp + 013h]
jmp short loc_4701f5
loc_4701e5:
cmp eax, 0A1Ah
jne short loc_4701f5
loc_4701ec:
mov ecx, esi
push 6
call near ptr _ZN14CRunningScript17CollectParametersEs
loc_4701f5:
mov eax, dword ptr ds:[ScriptParams]
mov ebp, dword ptr ds:[unk_a43c8c]
mov dword ptr [esp + 018h], eax
mov eax, dword ptr ds:[unk_a43c7c]
test eax, eax
mov eax, dword ptr ds:[unk_a43c88]
mov edi, 010h
jne short loc_47021f
test ebp, ebp
jle short loc_470224
test eax, eax
jne short loc_470224
loc_47021f:
mov edi, 012h
loc_470224:
mov ecx, dword ptr ds:[unk_a43c80]
test ecx, ecx
je short loc_470231
or edi, 040h
loc_470231:
mov ecx, dword ptr ds:[unk_a43c84]
test ecx, ecx
je short loc_470241
or edi, 080h
loc_470241:
test eax, eax
jne short loc_470248
or edi, 8
loc_470248:
cmp dword ptr [esp + 05Ch], 0A1Ah
jne short loc_470258
or edi, 0400h
loc_470258:
mov eax, dword ptr ds:[_ZN14CTaskSequences18ms_iActiveSequenceE]
test eax, eax
mov byte ptr [esp + 014h], 0
jl short loc_47026b
mov byte ptr [esp + 014h], 1
loc_47026b:
push 064h
call near ptr _ZN5CTasknwEj
add esp, 4
test ebp, ebp
mov dword ptr [esp + 020h], eax
jle short loc_4702c6
test eax, eax
mov dword ptr [esp + 054h], 0
je short loc_4702bf
mov cl, byte ptr [esp + 013h]
mov edx, dword ptr [esp + 014h]
test cl, cl
setne cl
mov ecx, ecx
push 0
test bl, bl
push ecx
push edx
mov edx, dword ptr [esp + 024h]
sete cl
push ecx
push ebp
push edx
push edi
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 054h]
push edx
mov ecx, eax
call near ptr CTaskSimpleRunNamedAnim__ctor
or ebp, 0FFFFFFFFh
jmp short loc_47030b
loc_4702bf:
xor eax, eax
or ebp, 0FFFFFFFFh
jmp short loc_47030b
loc_4702c6:
or ebp, 0FFFFFFFFh
test eax, eax
mov dword ptr [esp + 054h], 1
je short loc_470309
mov cl, byte ptr [esp + 013h]
mov edx, dword ptr [esp + 014h]
test cl, cl
setne cl
db 068h,00h,00h,00h,00h ; push 0
test bl, bl
push ecx
push edx
mov edx, dword ptr [esp + 024h]
sete cl
push ecx
push ebp
push edx
push edi
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 054h]
push edx
mov ecx, eax
call near ptr CTaskSimpleRunNamedAnim__ctor
jmp short loc_47030b
loc_470309:
xor eax, eax
loc_47030b:
mov ebx, dword ptr [esp + 05Ch]
cmp ebx, 0A1Ah
mov dword ptr [esp + 054h], ebp
mov edi, eax
jne short loc_47034d
push 014h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 05Ch], eax
test eax, eax
mov dword ptr [esp + 054h], 2
je short loc_470345
push edi
push 4
push 1
mov ecx, eax
call near ptr CTaskSimpleAffectSecondaryBehaviour__ctor
jmp short loc_470347
loc_470345:
xor eax, eax
loc_470347:
mov dword ptr [esp + 054h], ebp
mov edi, eax
loc_47034d:
mov eax, dword ptr [esp + 01Ch]
push ebx
push edi
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript19GivePedScriptedTaskEiP5CTaski
mov ecx, dword ptr [esp + 04Ch]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 048h
ret 4
.text ends
end
