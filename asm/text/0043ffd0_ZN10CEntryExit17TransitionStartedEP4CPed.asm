.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleUninterruptable@@QAE@XZ:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern TheCamera:byte
extern _ZN10CEntryExit13ms_spawnPointE:byte
extern _ZN10CPlayerPed21CanPlayerStartMissionEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN17CEntryExitManager17ms_exitEnterStateE:byte
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN27CTaskComplexGotoDoorAndOpenC2EP7CObject:near
extern _ZN27CTaskComplexGotoDoorAndOpenC2ERK7CVectorS2_:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CTasknwEj:near
extern _ZN6CClock16GetIsTimeInRangeEhh:near
extern _ZN7CCamera19TakeControlNoEntityERK7CVectorsi:near
extern _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_43ffd0:near
extern num:byte
extern sub_43f630:near
extern unk_85862c:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_8a5e38:byte
extern unk_8a5e3c:byte
extern unk_96a7b8:byte
extern unk_96a7bc:byte
public _ZN10CEntryExit17TransitionStartedEP4CPed
public loc_440043
public loc_44005f
public loc_440069
public loc_44006b
public loc_440086
public loc_44008c
public loc_4400a5
public loc_4400ac
public loc_44016a
public loc_4401b2
public loc_4401b4
public loc_4401fb
public loc_4401fe
public loc_44023f
public loc_4402c2
public loc_4402c4
public loc_4402fd
public loc_4403da
public loc_4403e5
public loc_440402
public loc_440443
public loc_440445
public loc_440493
.text segment byte public use32 'CODE'
_ZN10CEntryExit17TransitionStartedEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_43ffd0
push eax
mov dword ptr fs:[0], esp
sub esp, 08Ch
push ebx
push ebp
push esi
mov esi, ecx
test byte ptr [esi + 031h], 040h
push edi
je short loc_440069
mov eax, dword ptr ds:[_ZN17CEntryExitManager17ms_exitEnterStateE]
test eax, eax
jne short loc_440069
xor eax, eax
mov al, byte ptr [esi + 035h]
xor ecx, ecx
mov cl, byte ptr [esi + 034h]
push eax
push ecx
call near ptr _ZN6CClock16GetIsTimeInRangeEhh
add esp, 8
test al, al
je short loc_440069
mov ebp, dword ptr [esp + 0ACh]
mov eax, dword ptr [ebp + 046Ch]
mov edi, 0100h
db 085h,0C7h ; test edi, eax
je short loc_440086
mov ecx, dword ptr [ebp + 058Ch]
mov eax, dword ptr [ecx + 0590h]
test eax, eax
je short loc_440043
cmp eax, 9
jne short loc_440069
loc_440043:
mov edx, dword ptr [ecx + 0384h]
test byte ptr [edx + 0CCh], 8
jne short loc_440069
mov cx, word ptr [esi + 030h]
test cl, 020h
jne short loc_44005f
test eax, eax
je short loc_440069
loc_44005f:
test cl, 040h
jne short loc_44008c
cmp eax, 9
jne short loc_44008c
loc_440069:
xor al, al
loc_44006b:
mov ecx, dword ptr [esp + 09Ch]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 098h
ret 4
loc_440086:
test byte ptr [esi + 031h], 8
jne short loc_440069
loc_44008c:
mov eax, dword ptr [esi + 038h]
test eax, eax
je short loc_4400a5
mov dword ptr ds:[_ZN10CEntryExit13ms_spawnPointE], eax
mov eax, dword ptr [esi + 038h]
mov dword ptr [eax + 038h], esi
mov eax, dword ptr ds:[_ZN10CEntryExit13ms_spawnPointE]
jmp short loc_4400ac
loc_4400a5:
mov eax, esi
mov dword ptr ds:[_ZN10CEntryExit13ms_spawnPointE], eax
loc_4400ac:
fld dword ptr [esi + 018h]
fld dword ptr [esi + 014h]
fadd dword ptr [esi + 0Ch]
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 010h]
fld dword ptr [esi + 010h]
fadd dword ptr [esi + 8]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
fst dword ptr [esp + 028h]
mov ecx, dword ptr [eax + 024h]
fsubr dword ptr [eax + 028h]
mov edx, dword ptr [eax + 020h]
mov dword ptr [esp + 02Ch], ecx
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 010h]
mov dword ptr [esp + 054h], edx
fld dword ptr [esp + 054h]
mov ecx, ebp
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN10CPlayerPed21CanPlayerStartMissionEv
test al, al
je near ptr loc_440069
or byte ptr [esi + 031h], 020h
mov dword ptr ds:[unk_96a7bc], 0
and dword ptr [ebp + 0474h], 0FBFFFFFFh
or ebx, 0FFFFFFFFh
test word ptr [esi + 030h], 0202h
jne near ptr loc_4403e5
test dword ptr [ebp + 046Ch], edi
jne near ptr loc_4403e5
lea ecx, [esp + 014h]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_85862c]
mov byte ptr ds:[unk_96a7b8], 1
fnstsw ax
test ah, 041h
je short loc_44016a
mov byte ptr ds:[unk_96a7b8], 0
loc_44016a:
lea ecx, [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
push 041200000h
push esi
call near ptr sub_43f630
mov edi, eax
add esp, 8
test edi, edi
je near ptr loc_44023f
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
test eax, eax
mov dword ptr [esp + 0A4h], 0
je short loc_4401b2
push edi
mov ecx, eax
call near ptr _ZN27CTaskComplexGotoDoorAndOpenC2EP7CObject
jmp short loc_4401b4
loc_4401b2:
xor eax, eax
loc_4401b4:
push 0
push eax
push 3
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 0B0h], ebx
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [ebp + 047Ch]
push 0
lea ecx, [esp + 034h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0ACh], 1
call near ptr _ZN11CEventGroup3AddER6CEventb
mov dword ptr ds:[unk_96a7bc], edi
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4401fb
add eax, 030h
jmp short loc_4401fe
loc_4401fb:
lea eax, [edi + 4]
loc_4401fe:
lea edx, [esp + 020h]
push edx
push eax
lea eax, [esp + 068h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
add esp, 0Ch
lea ecx, [esp + 014h]
mov dword ptr [esp + 01Ch], 0
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 030h]
jmp near ptr loc_4402fd
loc_44023f:
mov al, byte ptr ds:[unk_96a7b8]
test al, al
jne near ptr loc_4403da
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 02Ch], eax
test eax, eax
mov dword ptr [esp + 0A4h], 2
je short loc_4402c2
fld dword ptr [esp + 01Ch]
lea ecx, [esp + 030h]
fmul dword ptr ds:[unk_858b90]
push ecx
fld dword ptr [esp + 01Ch]
lea edx, [esp + 024h]
fmul dword ptr ds:[unk_858b90]
push edx
mov ecx, eax
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 068h]
fadd dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 018h]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 038h]
fstp dword ptr [esp + 03Ch]
fstp dword ptr [esp + 040h]
call near ptr _ZN27CTaskComplexGotoDoorAndOpenC2ERK7CVectorS2_
jmp short loc_4402c4
loc_4402c2:
xor eax, eax
loc_4402c4:
push 0
push eax
push 3
lea ecx, [esp + 078h]
mov dword ptr [esp + 0B0h], ebx
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [ebp + 047Ch]
push 0
lea ecx, [esp + 070h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0ACh], 3
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 06Ch]
loc_4402fd:
mov dword ptr [esp + 0A4h], ebx
call near ptr _ZN19CEventScriptCommandD2Ev
mov edx, dword ptr ds:[num]
push edx
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 068h]
push ecx
call near ptr CVector__Scale_0
push eax
lea edx, [esp + 030h]
push edx
lea eax, [esp + 044h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov dword ptr [esp + 060h], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr ds:[unk_8a5e3c]
mov dword ptr [esp + 064h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 068h], eax
fld dword ptr [esp + 068h]
fadd dword ptr ds:[unk_8a5e38]
push ecx
lea edx, [esp + 030h]
push edx
lea eax, [esp + 080h]
fstp dword ptr [esp + 070h]
push eax
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 048h]
push ecx
lea edx, [esp + 05Ch]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr [esp + 084h], ecx
mov edx, dword ptr [eax + 4]
add esp, 030h
mov dword ptr [esp + 058h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 04Ch]
push edx
mov ecx, offset TheCamera
mov dword ptr [esp + 064h], eax
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
mov dword ptr [esp + 040h], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
push 1
push 2
lea eax, [esp + 05Ch]
push eax
mov ecx, offset TheCamera
call near ptr _ZN7CCamera19TakeControlNoEntityERK7CVectorsi
mov edi, 0100h
jmp short loc_440402
loc_4403da:
or byte ptr [esi + 030h], 2
mov al, 1
jmp near ptr loc_44006b
loc_4403e5:
lea ecx, [esp + 014h]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 041h
jne short loc_440402
mov byte ptr ds:[unk_96a7b8], 1
loc_440402:
push 0
call near ptr _ZN4CPad6GetPadEi
or byte ptr [eax + 010Eh], 8
mov eax, dword ptr [ebp + 046Ch]
add esp, 4
db 085h,0C7h ; test edi, eax
jne short loc_440493
push 8
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
test eax, eax
mov dword ptr [esp + 0A4h], 4
je short loc_440443
mov ecx, eax
call near ptr ??0CTaskSimpleUninterruptable@@QAE@XZ
jmp short loc_440445
loc_440443:
xor eax, eax
loc_440445:
push 0
push eax
push 3
lea ecx, [esp + 090h]
mov dword ptr [esp + 0B0h], ebx
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov ebp, dword ptr [ebp + 047Ch]
push 0
lea ecx, [esp + 088h]
push ecx
lea ecx, [ebp + 068h]
mov dword ptr [esp + 0ACh], 5
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 084h]
mov dword ptr [esp + 0A4h], ebx
call near ptr _ZN19CEventScriptCommandD2Ev
loc_440493:
mov al, 1
jmp near ptr loc_44006b
db 090h,090h,090h,090h,090h,090h
.text ends
end
