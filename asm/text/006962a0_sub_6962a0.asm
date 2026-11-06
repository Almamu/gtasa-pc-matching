.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern CTaskSimpleMoveAchieveHeading__ctor:near
extern CTask_86EADC__constructor:near
extern CTask_86FBB4__constructor:near
extern CVector__Sub:near
extern _ZN19CTaskSimpleCarDriveC2EP8CVehicleP28CTaskUtilityLineUpPedWithCarb:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK19CPedGroupMembership9GetLeaderEv:near
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern _eh_handler_6962a0:near
extern random:near
extern sub_5f6a50:near
extern unk_86fc2c:byte
extern unk_86fc30:byte
extern unk_86fc7c:byte
extern unk_86fc80:byte
public sub_6962a0
public loc_696339
public loc_696375
public loc_6963ba
public loc_69640c
public loc_69644e
public loc_696462
public loc_69647d
public loc_69647f
public loc_696481
public loc_696493
public loc_6964db
public loc_6964dd
public loc_69650e
public loc_696547
public loc_696570
public loc_696573
public loc_696593
public loc_696596
public loc_69661f
.text segment byte public use32 'CODE'
sub_6962a0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6962a0
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 02Ch]
xor eax, eax
cmp ecx, 02C5h
jg near ptr loc_696462
je near ptr loc_69640c
cmp ecx, 02BCh
jg near ptr loc_6963ba
je near ptr loc_696375
sub ecx, 0CAh
je short loc_696339
dec ecx
jne near ptr loc_696481
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 024h], 1
je near ptr loc_69644e
push 041000000h
push 0
push 0
push 01F4h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_696339:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 024h], 6
je near ptr loc_69644e
push 07D0h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_696375:
push 050h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 024h], 2
je near ptr loc_69644e
mov ecx, dword ptr [esi + 010h]
mov edx, dword ptr [ecx + 058Ch]
push 0
push 0
push edx
mov ecx, eax
call near ptr CTask_86EADC__constructor
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_6963ba:
cmp ecx, 02C0h
jne near ptr loc_696481
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 02Ch], eax
test eax, eax
mov dword ptr [esp + 024h], 5
je short loc_69644e
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [ecx + 058Ch]
push 0
push 1
push 0
push 0
push edx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_69640c:
push 060h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 02Ch], eax
test eax, eax
mov dword ptr [esp + 024h], 7
je short loc_69644e
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [ecx + 058Ch]
push 0
push 0
push edx
mov ecx, eax
call near ptr _ZN19CTaskSimpleCarDriveC2EP8CVehicleP28CTaskUtilityLineUpPedWithCarb
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_69644e:
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_696462:
sub ecx, 0386h
push ebx
push edi
je near ptr loc_69650e
sub ecx, 5
je short loc_696493
sub ecx, 018Bh
jne short loc_69647f
loc_69647d:
xor eax, eax
loc_69647f:
pop edi
pop ebx
loc_696481:
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_696493:
push 058h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 0
je short loc_6964db
mov ecx, dword ptr ds:[unk_86fc30]
mov edx, dword ptr ds:[unk_86fc2c]
push 1
push 0
push ecx
mov ecx, dword ptr [esi + 010h]
push 040000000h
push edx
push 03E8h
push 0C350h
push ecx
mov ecx, eax
call near ptr CTask_86FBB4__constructor
jmp short loc_6964dd
loc_6964db:
xor eax, eax
loc_6964dd:
add esi, 014h
mov ecx, dword ptr [esi]
mov edx, dword ptr [esi + 4]
mov esi, dword ptr [esi + 8]
lea edi, [eax + 044h]
mov dword ptr [edi], ecx
mov dword ptr [edi + 4], edx
mov dword ptr [edi + 8], esi
pop edi
pop ebx
mov dword ptr [eax + 050h], 7
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_69650e:
mov ecx, dword ptr [esi + 0Ch]
add ecx, 8
call near ptr sub_5f6a50
push eax
push 0
call near ptr random
mov ecx, dword ptr [esi + 0Ch]
add esp, 8
push eax
add ecx, 8
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
mov ebx, dword ptr [esp + 038h]
mov edi, eax
cmp edi, ebx
jne short loc_696547
mov ecx, dword ptr [esi + 0Ch]
add ecx, 8
call near ptr _ZNK19CPedGroupMembership9GetLeaderEv
mov edi, eax
loc_696547:
test edi, edi
je near ptr loc_69661f
push 032h
push 0
call near ptr random
add esp, 8
cmp eax, 014h
jne near ptr loc_69661f
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_696570
add eax, 030h
jmp short loc_696573
loc_696570:
lea eax, [edi + 4]
loc_696573:
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 0Ch], edx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [ebx + 014h]
test eax, eax
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 014h], edx
je short loc_696593
add eax, 030h
jmp short loc_696596
loc_696593:
lea eax, [ebx + 4]
loc_696596:
push eax
lea eax, [esp + 010h]
push eax
lea ecx, [esp + 020h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 018h]
push 0
push 0
push edx
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 048h]
push 018h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 014h
mov dword ptr [esp + 034h], esi
test esi, esi
mov dword ptr [esp + 02Ch], 3
je near ptr loc_69647d
mov ecx, dword ptr ds:[unk_86fc80]
mov edx, dword ptr ds:[unk_86fc7c]
mov eax, dword ptr [esp + 038h]
push ecx
push edx
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp]
mov ecx, esi
call near ptr CTaskSimpleMoveAchieveHeading__ctor
pop edi
pop ebx
pop esi
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
loc_69661f:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 034h], eax
test eax, eax
mov dword ptr [esp + 02Ch], 4
je near ptr loc_69647d
mov ecx, dword ptr [ebx + 0558h]
mov edx, dword ptr ds:[unk_86fc80]
mov dword ptr [esp + 038h], ecx
mov ecx, dword ptr ds:[unk_86fc7c]
push edx
mov edx, dword ptr [esp + 03Ch]
push ecx
push edx
mov ecx, eax
call near ptr CTaskSimpleMoveAchieveHeading__ctor
mov ecx, dword ptr [esp + 024h]
pop edi
pop ebx
pop esi
mov dword ptr fs:[0], ecx
add esp, 024h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
