.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CEventStuckInAir__ctor:near
extern CEventStuckInAir__dtor:near
extern CPlaceable__SetPositionVector:near
extern CVector__Add:near
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZNK11CEventGroup14GetEventOfTypeEi:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_602c00:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern sub_601180:near
extern unk_858b40:byte
extern unk_858b90:byte
extern unk_858c24:byte
extern unk_858c58:byte
extern unk_858c84:byte
extern unk_859ce0:byte
extern unk_86cd74:byte
extern unk_86cd78:byte
public _ZN16CPedStuckChecker12TestPedStuckEP4CPedP11CEventGroup
public loc_602c91
public loc_602caf
public loc_602d14
public loc_602d17
public loc_602d41
public loc_602d57
public loc_602d5a
public loc_602d6c
public loc_602d87
public loc_602d8d
public loc_602dd6
public loc_602e00
public loc_602e06
public loc_602e40
public loc_602e64
public loc_602e90
public loc_602ee3
public loc_602ee6
public loc_602efa
public loc_602f35
public loc_602f67
public loc_602f6e
public loc_602f76
public loc_602fc1
public loc_602fd3
public loc_602fd6
public loc_603008
public loc_60300e
public loc_603077
public loc_60307a
public loc_6030c1
public loc_6030f6
public loc_6030fb
public loc_603103
public loc_60310f
public loc_603112
public loc_60315c
public loc_603194
public loc_603199
public loc_6031a1
public loc_6031cd
public loc_6031da
public loc_60321f
public loc_603226
public loc_603230
public loc_60325e
public loc_6032a3
public loc_6032b0
public loc_6032b5
public loc_6032c8
public loc_6032cb
public loc_6032d7
public loc_603328
public loc_6033b4
public loc_6033b7
public loc_603418
public loc_603423
public loc_603459
public loc_603461
public loc_603463
.text segment byte public use32 'CODE'
_ZN16CPedStuckChecker12TestPedStuckEP4CPedP11CEventGroup:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_602c00
push eax
mov dword ptr fs:[0], esp
sub esp, 098h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 0B4h]
mov al, byte ptr [esi + 01Ch]
xor ebx, ebx
test al, 1
push edi
mov ebp, ecx
je near ptr loc_603459
cmp dword ptr [esi + 0FCh], ebx
jne near ptr loc_603459
mov eax, dword ptr [esi + 0530h]
cmp eax, 036h
je near ptr loc_603459
cmp eax, 037h
je near ptr loc_603459
test byte ptr [esi + 046Ch], 1
jne near ptr loc_602f6e
mov eax, dword ptr [esi + 046Ch]
shr eax, 1
test al, 1
jne near ptr loc_602f6e
cmp dword ptr [esi + 0DCh], ebx
je short loc_602c91
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_602caf
loc_602c91:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_602f6e
mov ecx, dword ptr [esi + 01Ch]
shr ecx, 4
test cl, 1
je near ptr loc_602f6e
loc_602caf:
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
jne near ptr loc_602f6e
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
jne near ptr loc_602f6e
mov ecx, dword ptr [esi + 047Ch]
call near ptr sub_601180
test eax, eax
jne near ptr loc_602f6e
mov di, word ptr [ebp + 0Ch]
cmp di, 02710h
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 030h], ebx
ja short loc_602d41
cmp di, bx
je short loc_602d41
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_602d14
add eax, 030h
jmp short loc_602d17
loc_602d14:
lea eax, [esi + 4]
loc_602d17:
push ebp
push eax
lea edx, [esp + 03Ch]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
inc edi
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
mov word ptr [ebp + 0Ch], di
jmp short loc_602d6c
loc_602d41:
mov word ptr [ebp + 0Ch], 1
mov word ptr [ebp + 0Eh], bx
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_602d57
add eax, 030h
jmp short loc_602d5a
loc_602d57:
lea eax, [esi + 4]
loc_602d5a:
mov edx, dword ptr [eax]
mov ecx, ebp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
loc_602d6c:
fld dword ptr ds:[unk_858c58]
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_602d87
fld dword ptr ds:[unk_858c58]
jmp short loc_602d8d
loc_602d87:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_602d8d:
movzx ecx, word ptr [ebp + 0Ch]
mov dword ptr [esp + 014h], ecx
fild dword ptr [esp + 014h]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_858b90]
fmul st(0), st(1)
fdivr dword ptr ds:[unk_858b40]
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_602dd6
lea ecx, [esp + 024h]
call near ptr CVector__MagnitudeSqr
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c58]
fcompp
fnstsw ax
test ah, 041h
je short loc_602e40
loc_602dd6:
mov cl, byte ptr [esi + 0B9h]
cmp cl, 1
jbe near ptr loc_602fd6
fld dword ptr ds:[unk_858c58]
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_602e00
fld dword ptr ds:[unk_858c58]
jmp short loc_602e06
loc_602e00:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_602e06:
fld st(0)
fadd st(0), st(1)
fdivr dword ptr ds:[unk_858b40]
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne near ptr loc_602fd3
fld dword ptr [esp + 02Ch]
fabs
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859ce0]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_602fd3
loc_602e40:
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov dl, byte ptr [esi + 020h]
lea ecx, [edx + eax*1 + 3]
test cl, 7
jne near ptr loc_602fc1
mov ecx, dword ptr [esi + 014h]
cmp ecx, ebx
lea eax, [ecx + 030h]
jne short loc_602e64
lea eax, [esi + 4]
loc_602e64:
cmp ecx, ebx
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], eax
fld dword ptr [esp + 020h]
fadd dword ptr ds:[fOne]
lea eax, [ecx + 030h]
fstp dword ptr [esp + 020h]
jne short loc_602e90
lea eax, [esi + 4]
loc_602e90:
fld dword ptr [eax + 8]
push ebx
fsub dword ptr ds:[fOne]
push ebx
push ebx
push 1
push ebx
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push 1
push 1
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 070h]
push edx
push eax
lea ecx, [esp + 040h]
push ecx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je near ptr loc_602f76
test dword ptr [esi + 0470h], 0200000h
je short loc_602efa
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_602ee3
add eax, 030h
jmp short loc_602ee6
loc_602ee3:
lea eax, [esi + 4]
loc_602ee6:
fld dword ptr [esp + 058h]
fadd dword ptr ds:[fOne]
fcomp dword ptr [eax + 8]
fnstsw ax
test ah, 5
jp short loc_602f67
loc_602efa:
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_602f35
mov eax, dword ptr [esi + 0DCh]
cmp eax, ebx
je short loc_602f35
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 3
jne short loc_602f35
fld dword ptr [esi + 0E8h]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
je short loc_602f67
loc_602f35:
fld dword ptr [esp + 058h]
lea eax, [esp + 018h]
fadd dword ptr ds:[fOne]
push eax
mov ecx, esi
fstp dword ptr [esp + 024h]
call near ptr CPlaceable__SetPositionVector
mov eax, dword ptr [esi + 0470h]
test eax, 0200000h
je short loc_602f67
and eax, 0FFDFFFFFh
mov dword ptr [esi + 0470h], eax
loc_602f67:
or dword ptr [esi + 046Ch], 1
loc_602f6e:
mov word ptr [ebp + 0Ch], bx
mov word ptr [ebp + 0Eh], bx
loc_602f76:
cmp word ptr [ebp + 0Eh], bx
je near ptr loc_603461
mov edi, dword ptr [esp + 0BCh]
push 042h
mov ecx, edi
call near ptr _ZNK11CEventGroup14GetEventOfTypeEi
test eax, eax
je near ptr loc_603423
push 042h
mov ecx, edi
call near ptr _ZNK11CEventGroup14GetEventOfTypeEi
fld dword ptr [eax + 0Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne near ptr loc_603423
and dword ptr [esi + 046Ch], 0FFFFFFFEh
jmp near ptr loc_603461
loc_602fc1:
mov ecx, dword ptr [esi + 0480h]
mov dword ptr [esp + 030h], ecx
mov word ptr [ebp + 0Eh], 1
jmp short loc_602f76
loc_602fd3:
cmp cl, 1
loc_602fd6:
jne short loc_602f76
mov eax, dword ptr [esi + 0BCh]
cmp eax, ebx
je short loc_602f76
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 1
jne short loc_602f76
fld dword ptr ds:[unk_858c58]
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_603008
fld dword ptr ds:[unk_858c58]
jmp short loc_60300e
loc_603008:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_60300e:
fld st(0)
fadd st(0), st(1)
fdivr dword ptr ds:[unk_858b40]
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne near ptr loc_602f76
fld dword ptr [esp + 02Ch]
fabs
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859ce0]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_602f76
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 024h]
fchs
lea ecx, [esp + 018h]
fstp dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 020h], 03F800000h
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_603077
add eax, 030h
jmp short loc_60307a
loc_603077:
lea eax, [esi + 4]
loc_60307a:
push ebx
push ebx
push ebx
push ebx
push ebx
push ebx
push 1
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 070h]
push edx
push 0C1A00000h
lea ecx, [esp + 040h]
push ecx
push eax
lea edx, [esp + 064h]
push edx
call near ptr CVector__Add
add esp, 0Ch
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_6030fb
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_6030f6
lea ecx, [esi + 4]
lea edi, [esi + 4]
loc_6030c1:
push ebx
push ebx
push ebx
push 1
push ebx
push 1
push 1
lea eax, [esp + 034h]
push eax
push ecx
lea ecx, [esp + 058h]
push ecx
call near ptr CVector__Add
add esp, 0Ch
push eax
push edi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_6030fb
mov edx, dword ptr [esp + 058h]
mov dword ptr [esp + 014h], edx
jmp short loc_603103
loc_6030f6:
lea edi, [eax + 030h]
jmp short loc_6030c1
loc_6030fb:
mov dword ptr [esp + 014h], 0459C4800h
loc_603103:
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_60310f
add eax, 030h
jmp short loc_603112
loc_60310f:
lea eax, [esi + 4]
loc_603112:
push ebx
push ebx
push ebx
push ebx
push ebx
push ebx
push 1
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 09Ch]
push edx
push 0C1A00000h
lea ecx, [esp + 040h]
push ecx
push eax
lea edx, [esp + 064h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_603199
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_603194
lea ecx, [esi + 4]
lea edi, [esi + 4]
loc_60315c:
push ebx
push ebx
push ebx
push 1
push ebx
push 1
push 1
lea eax, [esp + 034h]
push eax
push ecx
lea ecx, [esp + 058h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
push eax
push edi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_603199
mov edx, dword ptr [esp + 084h]
mov dword ptr [esp + 010h], edx
jmp short loc_6031a1
loc_603194:
lea edi, [eax + 030h]
jmp short loc_60315c
loc_603199:
mov dword ptr [esp + 010h], 0459C5000h
loc_6031a1:
fld dword ptr [esp + 014h]
xor edi, edi
fcomp dword ptr ds:[unk_86cd78]
fnstsw ax
test ah, 041h
jne short loc_6031cd
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_86cd78]
fnstsw ax
test ah, 041h
jne short loc_6031cd
or edi, 0FFFFFFFFh
jmp near ptr loc_6032d7
loc_6031cd:
mov ecx, dword ptr [esi + 014h]
cmp ecx, ebx
lea eax, [ecx + 030h]
jne short loc_6031da
lea eax, [esi + 4]
loc_6031da:
fld dword ptr [eax + 8]
fsub dword ptr ds:[fOne]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_603226
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_86cd78]
fnstsw ax
test ah, 5
jp short loc_603226
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_86cd74]
fnstsw ax
test ah, 5
jnp short loc_60321f
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_603226
loc_60321f:
mov edi, 1
jmp short loc_60325e
loc_603226:
cmp ecx, ebx
lea eax, [ecx + 030h]
jne short loc_603230
lea eax, [esi + 4]
loc_603230:
fld dword ptr [eax + 8]
fsub dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp near ptr loc_6032d7
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_86cd74]
fnstsw ax
test ah, 5
jp short loc_6032d7
mov edi, 2
loc_60325e:
test dword ptr [esi + 0470h], 0200000h
jne short loc_6032d7
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6032a3
mov eax, dword ptr [esi + 0DCh]
cmp eax, ebx
je short loc_6032a3
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 3
jne short loc_6032a3
fld dword ptr [esi + 0E8h]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
je short loc_6032d7
loc_6032a3:
cmp di, 2
jne short loc_6032b0
lea ecx, [esp + 07Ch]
push ecx
jmp short loc_6032b5
loc_6032b0:
lea edx, [esp + 050h]
push edx
loc_6032b5:
mov ecx, esi
call near ptr CPlaceable__SetPositionVector
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_6032c8
add eax, 030h
jmp short loc_6032cb
loc_6032c8:
lea eax, [esi + 4]
loc_6032cb:
fld dword ptr [eax + 8]
fadd dword ptr ds:[fOne]
fstp dword ptr [eax + 8]
loc_6032d7:
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_603328
fld dword ptr [esp + 020h]
fmul dword ptr ds:[fMinusOne]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[fMinusOne]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 01Ch], ecx
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 020h], edx
loc_603328:
fld dword ptr [esp + 01Ch]
sub esp, 0Ch
fmul dword ptr ds:[unk_858b90]
mov eax, esp
fld dword ptr [esp + 024h]
mov dword ptr [esp + 038h], 040800000h
fmul dword ptr ds:[unk_858b90]
mov dword ptr [esp + 02Ch], 03F800000h
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 038h]
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
cmp di, -1
jle near ptr loc_603418
fld dword ptr [esp + 020h]
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
fstp dword ptr [esp + 02Ch]
je short loc_6033b4
add eax, 030h
jmp short loc_6033b7
loc_6033b4:
lea eax, [esi + 4]
loc_6033b7:
lea edx, [esp + 024h]
push edx
push eax
lea eax, [esp + 03Ch]
push eax
call near ptr CVector__Add
add esp, 0Ch
push eax
mov ecx, esi
call near ptr CPlaceable__SetPositionVector
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 018h]
push ebx
push ebx
push ecx
push edx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fst dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fstp dword ptr [esi + 0558h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fst dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fst dword ptr [esi + 0558h]
add esp, 014h
fstp dword ptr [esi + 055Ch]
push ecx
push ebx
push ebx
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
loc_603418:
mov word ptr [ebp + 0Eh], 2
jmp near ptr loc_602f76
loc_603423:
push esi
lea ecx, [esp + 044h]
call near ptr CEventStuckInAir__ctor
push ebx
lea edx, [esp + 044h]
push edx
mov ecx, edi
mov dword ptr [esp + 0B8h], ebx
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 040h]
mov dword ptr [esp + 0B0h], 0FFFFFFFFh
call near ptr CEventStuckInAir__dtor
mov al, 1
jmp short loc_603463
loc_603459:
mov word ptr [ebp + 0Ch], bx
mov word ptr [ebp + 0Eh], bx
loc_603461:
xor al, al
loc_603463:
mov ecx, dword ptr [esp + 0A8h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0A4h
ret 8
db 090h,090h
.text ends
end
