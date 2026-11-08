.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb:near
extern CTask_86EDBC__constructor:near
extern CTask_86EDE0__constructor:near
extern _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _eh_handler_64a5f0:near
extern unk_86fc98:byte
extern unk_86fc9c:byte
public sub_64a5f0
public loc_64a677
public loc_64a6b9
public loc_64a6f2
public loc_64a748
public loc_64a759
public loc_64a76d
public loc_64a7be
.text segment byte public use32 'CODE'
sub_64a5f0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_64a5f0
push eax
mov eax, dword ptr [esp + 010h]
cmp eax, 033Ch
mov dword ptr fs:[0], esp
push esi
mov esi, ecx
jg near ptr loc_64a748
je near ptr loc_64a6f2
sub eax, 0CAh
je near ptr loc_64a6b9
dec eax
je short loc_64a677
sub eax, 025Fh
jne near ptr loc_64a759
push 014h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 3
je near ptr loc_64a759
mov ecx, dword ptr [esi + 034h]
mov edx, dword ptr [esi + 0Ch]
push 0
push ecx
push edx
mov ecx, eax
call near ptr CTask_86EDBC__constructor
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
loc_64a677:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 2
je near ptr loc_64a759
push 041000000h
push 0
push 0
push 1
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
loc_64a6b9:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 5
je near ptr loc_64a759
push 1
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
loc_64a6f2:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [eax + 0474h]
or ecx, 8
push 010h
mov dword ptr [eax + 0474h], ecx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 4
je short loc_64a759
mov ecx, dword ptr [esi + 010h]
push ecx
mov ecx, dword ptr [esi + 034h]
lea edx, [esi + 038h]
push edx
mov edx, dword ptr [esi + 0Ch]
push ecx
push edx
mov ecx, eax
call near ptr CTask_86EDE0__constructor
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
loc_64a748:
sub eax, 0384h
je short loc_64a7be
sub eax, 5
je short loc_64a76d
sub eax, 018Dh
loc_64a759:
xor eax, eax
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
loc_64a76d:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 1
je short loc_64a759
mov ecx, dword ptr ds:[unk_86fc9c]
mov edx, dword ptr ds:[unk_86fc98]
push 0
push 0
push 0
push ecx
mov ecx, dword ptr [esi + 04Ch]
push edx
mov edx, dword ptr [esi + 010h]
push 0
push ecx
push edx
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
loc_64a7be:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [eax + 0474h]
or ecx, 8
push 030h
mov dword ptr [eax + 0474h], ecx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 0
je near ptr loc_64a759
mov ecx, dword ptr [esi + 018h]
push 0
push 1
push ecx
mov ecx, dword ptr [esi + 010h]
lea edx, [esi + 038h]
push edx
push ecx
mov ecx, eax
call near ptr _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
