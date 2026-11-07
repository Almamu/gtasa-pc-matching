.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskComplexMoveGoToPointAndStandStill__ctor:near
extern CTask_86F964__constructor:near
extern _ZN15CTaskSimpleNoneC2Ev:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _eh_handler_669090:near
extern dummy_65EF30:near
extern _ZN21CTaskSimpleStandStill18ms_iStandStillTimeE:byte
extern sub_654720:near
extern unk_86fc78:byte
public sub_669090
public loc_669112
public loc_66914c
public loc_669176
public loc_6691c7
public loc_6691e9
public loc_669247
public loc_669249
public loc_66928e
public loc_6692a1
public loc_6692a6
public loc_6692a8
public loc_6692b0
public loc_6692d9
public loc_66931e
public loc_669320
public loc_669322
.text segment byte public use32 'CODE'
sub_669090:
push -1
push offset _eh_handler_669090
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
mov eax, dword ptr [esp + 014h]
push esi
push edi
xor edi, edi
cmp eax, 0384h
mov esi, ecx
jg near ptr loc_6691c7
je near ptr loc_669176
sub eax, 0C8h
je near ptr loc_66914c
sub eax, 3
je short loc_669112
sub eax, 01F5h
jne near ptr loc_669322
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], edi
je near ptr loc_66931e
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [ecx + 058Ch]
push edi
push 1
push edi
push edi
push edx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
jmp near ptr loc_669320
loc_669112:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 5
je near ptr loc_66931e
mov ecx, dword ptr ds:[_ZN21CTaskSimpleStandStill18ms_iStandStillTimeE]
push 041000000h
push 0
push 0
push ecx
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp near ptr loc_669320
loc_66914c:
push 8
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 4
je near ptr loc_66931e
mov ecx, eax
call near ptr _ZN15CTaskSimpleNoneC2Ev
jmp near ptr loc_669320
loc_669176:
push 030h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 1
je near ptr loc_66931e
mov ecx, dword ptr ds:[unk_86fc78]
xor edx, edx
mov dl, byte ptr [esi + 028h]
and edx, 0FFFFFF01h
push edx
mov edx, dword ptr [esi + 024h]
push 0
push ecx
mov ecx, dword ptr [esi + 020h]
lea edx, [edx + edx*2]
lea edx, [ecx + edx*4 + 4]
mov ecx, dword ptr [esi + 014h]
push edx
push ecx
mov ecx, eax
call near ptr _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb
jmp near ptr loc_669320
loc_6691c7:
sub eax, 0387h
je near ptr loc_66928e
sub eax, 017h
je short loc_6691e9
sub eax, 0178h
jne near ptr loc_669322
xor edi, edi
jmp near ptr loc_669322
loc_6691e9:
push 024h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 01Ch], edi
test edi, edi
mov dword ptr [esp + 014h], 2
je short loc_669247
mov edx, dword ptr ds:[unk_86fc78]
mov eax, dword ptr [esi + 024h]
mov ecx, dword ptr [esi + 020h]
lea eax, [eax + eax*2]
push 0
push edx
lea edx, [ecx + eax*4 + 4]
mov ecx, dword ptr [edx]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
mov dword ptr [eax + 8], edx
mov eax, dword ptr [esi + 014h]
push eax
call near ptr dummy_65EF30
fstp dword ptr [esp]
mov ecx, edi
call near ptr CTask_86F964__constructor
mov edi, eax
jmp short loc_669249
loc_669247:
xor edi, edi
loc_669249:
test byte ptr [esi + 028h], 020h
mov dword ptr [esp + 014h], 0FFFFFFFFh
je near ptr loc_669322
mov ecx, dword ptr [esi + 8]
test ecx, ecx
je near ptr loc_669322
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0384h
jne near ptr loc_669322
mov eax, dword ptr [esi + 8]
mov cl, byte ptr [eax + 01Ch]
mov al, byte ptr [edi + 01Ch]
xor cl, al
and cl, 0Fh
xor al, cl
mov byte ptr [edi + 01Ch], al
jmp near ptr loc_669322
loc_66928e:
mov eax, dword ptr [esi + 0Ch]
dec eax
mov edx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 01Ch], edx
je short loc_6692a1
dec eax
je short loc_6692a8
dec eax
jmp short loc_6692a6
loc_6692a1:
mov eax, dword ptr [esi + 010h]
test eax, eax
loc_6692a6:
jne short loc_6692b0
loc_6692a8:
mov dword ptr [esp + 01Ch], 0
loc_6692b0:
mov ecx, dword ptr [esi + 4]
test ecx, ecx
mov byte ptr [esp + 020h], 0
je short loc_6692d9
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 01FCh
jne short loc_6692d9
mov ecx, dword ptr [esi + 4]
call near ptr sub_654720
test al, al
je short loc_6692d9
mov byte ptr [esp + 020h], 1
loc_6692d9:
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 8], eax
test eax, eax
mov dword ptr [esp + 014h], 3
je short loc_66931e
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 01Ch]
push ecx
mov ecx, dword ptr [esi + 018h]
push 0
push edx
mov edx, dword ptr [esi + 024h]
push ecx
mov ecx, dword ptr [esi + 020h]
lea edx, [edx + edx*2]
lea edx, [ecx + edx*4 + 4]
mov ecx, dword ptr [esi + 014h]
push edx
push ecx
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
jmp short loc_669320
loc_66931e:
xor eax, eax
loc_669320:
mov edi, eax
loc_669322:
mov ecx, dword ptr [esp + 0Ch]
mov eax, edi
pop edi
mov dword ptr fs:[0], ecx
pop esi
add esp, 010h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
