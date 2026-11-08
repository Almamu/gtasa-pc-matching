.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN19CDecisionMakerTypesC2Ev:near
extern _ZN19CDecisionMakerTypesD2Ev:near
extern _ZN9CDecision10SetDefaultEv:near
extern _ZN9CDecisionC2Ev:near
extern __vector_constructor:near
extern _eh_handler_4650f0:near
extern _ZN19CDecisionMakerTypes7m_typesE:byte
extern unk_c0afe4:byte
extern unk_c0afe8:byte
extern unk_c0afec:byte
extern unk_c0aff0:byte
extern unk_c0aff4:byte
extern unk_c0b01c:byte
extern unk_c0b020:byte
extern unk_c0b024:byte
extern unk_c0b028:byte
extern unk_c0b02c:byte
public ??0CDecisionMakerMgr@@QAE@XZ
public loc_465146
public loc_46515c
public loc_465178
public loc_46518c
public loc_4651a8
public loc_4651bc
public loc_4651d8
public loc_4651ec
public loc_465208
public loc_46521c
.text segment byte public use32 'CODE'
??0CDecisionMakerMgr@@QAE@XZ:
push -1
push offset _eh_handler_4650f0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push ebx
push ebp
push esi
push edi
push offset _ZN19CDecisionMakerTypesD2Ev
push offset _ZN19CDecisionMakerTypesC2Ev
mov ebp, ecx
push 014h
push 099Ch
lea eax, [ebp + 4]
push eax
mov dword ptr [esp + 024h], ebp
mov dword ptr [ebp], 0
call near ptr __vector_constructor
lea edi, [ebp + 0C1B4h]
mov dword ptr [esp + 01Ch], 0
mov esi, edi
mov ebx, 029h
loc_465146:
mov ecx, esi
call near ptr _ZN9CDecisionC2Ev
add esi, 03Ch
dec ebx
jne short loc_465146
mov esi, edi
mov edi, 029h
lea ebx, [ebx]
loc_46515c:
mov ecx, esi
call near ptr _ZN9CDecision10SetDefaultEv
add esi, 03Ch
dec edi
jne short loc_46515c
lea ebx, [ebp + 0CB50h]
mov esi, ebx
mov edi, 029h
lea ebx, [ebx]
loc_465178:
mov ecx, esi
call near ptr _ZN9CDecisionC2Ev
add esi, 03Ch
dec edi
jne short loc_465178
mov esi, ebx
mov edi, 029h
loc_46518c:
mov ecx, esi
call near ptr _ZN9CDecision10SetDefaultEv
add esi, 03Ch
dec edi
jne short loc_46518c
lea ebx, [ebp + 0D4ECh]
mov esi, ebx
mov edi, 029h
mov edi, edi
loc_4651a8:
mov ecx, esi
call near ptr _ZN9CDecisionC2Ev
add esi, 03Ch
dec edi
jne short loc_4651a8
mov esi, ebx
mov edi, 029h
loc_4651bc:
mov ecx, esi
call near ptr _ZN9CDecision10SetDefaultEv
add esi, 03Ch
dec edi
jne short loc_4651bc
lea ebx, [ebp + 0DE88h]
mov esi, ebx
mov edi, 029h
mov edi, edi
loc_4651d8:
mov ecx, esi
call near ptr _ZN9CDecisionC2Ev
add esi, 03Ch
dec edi
jne short loc_4651d8
mov esi, ebx
mov edi, 029h
loc_4651ec:
mov ecx, esi
call near ptr _ZN9CDecision10SetDefaultEv
add esi, 03Ch
dec edi
jne short loc_4651ec
lea ebx, [ebp + 0E824h]
mov esi, ebx
mov edi, 029h
mov edi, edi
loc_465208:
mov ecx, esi
call near ptr _ZN9CDecisionC2Ev
add esi, 03Ch
dec edi
jne short loc_465208
mov esi, ebx
mov edi, 029h
loc_46521c:
mov ecx, esi
call near ptr _ZN9CDecision10SetDefaultEv
add esi, 03Ch
dec edi
jne short loc_46521c
xor ecx, ecx
mov dword ptr ds:[_ZN19CDecisionMakerTypes7m_typesE], ecx
mov dword ptr ds:[unk_c0afe4], ecx
mov dword ptr ds:[unk_c0afe8], ecx
mov dword ptr ds:[unk_c0afec], ecx
xor edx, edx
mov dword ptr ds:[unk_c0aff0], ecx
mov eax, 010001h
mov dword ptr ds:[unk_c0b01c], edx
mov ecx, 0Ah
mov edi, offset unk_c0aff4
rep stosd
mov ecx, dword ptr [esp + 014h]
pop edi
mov dword ptr ds:[unk_c0b020], edx
pop esi
mov dword ptr ds:[unk_c0b024], edx
mov eax, ebp
mov dword ptr ds:[unk_c0b028], edx
pop ebp
mov dword ptr ds:[unk_c0b02c], edx
pop ebx
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 0FFh,0E9h,0DCh,0EEh,0F9h,0FFh,0F2h,0B4h,090h,090h,090h,090h,090h,090h,090h,090h
db 090h
.text ends
end
