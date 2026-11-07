.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CEventDeadPed__ctor:near
extern CEventDeadPed__dtor:near
extern CVector__Sub:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _eh_handler_6834e0:near
public CTask_8706F8__m28
public loc_683559
public loc_68356d
public loc_683580
public loc_6835d8
public loc_6835db
public loc_6835f1
public loc_683601
public loc_683611
public loc_683614
public loc_683624
public loc_683665
public loc_683680
public loc_68368c
public loc_68368f
public loc_6836c5
public loc_6836da
.text segment byte public use32 'CODE'
CTask_8706F8__m28:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6834e0
push eax
mov dword ptr fs:[0], esp
sub esp, 038h
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 0Ch]
test ecx, ecx
je short loc_683559
call near ptr _ZNK4CPed7IsAliveEv
test al, al
jne short loc_68356d
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, dword ptr [esi + 0Ch]
push eax
push 0
push ecx
lea ecx, [esp + 028h]
call near ptr CEventDeadPed__ctor
mov edx, dword ptr [esp + 04Ch]
mov eax, dword ptr [edx + 047Ch]
push 0
lea ecx, [esp + 020h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 04Ch], 0
mov word ptr [esp + 032h], 0258h
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 044h], 0FFFFFFFFh
call near ptr CEventDeadPed__dtor
loc_683559:
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
add esp, 044h
ret 4
loc_68356d:
mov al, byte ptr [esi + 024h]
test al, al
je short loc_683580
lea ecx, [esi + 01Ch]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
jne short loc_683559
loc_683580:
mov edx, dword ptr [esi + 0Ch]
mov ecx, dword ptr [edx + 047Ch]
push edi
push 04B8h
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_6835f1
mov edi, dword ptr [esp + 050h]
add eax, 014h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 8], ecx
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov edx, dword ptr [edi + 014h]
push ecx
mov dword ptr [esp + 014h], eax
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
test eax, eax
je short loc_6835d8
add eax, 030h
jmp short loc_6835db
loc_6835d8:
lea eax, [ecx + 4]
loc_6835db:
fld dword ptr [esp + 014h]
fsub dword ptr [eax]
fld dword ptr [esp + 018h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax + 8]
jmp short loc_683624
loc_6835f1:
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_683601
lea edx, [ecx + 4]
loc_683601:
mov edi, dword ptr [esp + 050h]
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_683611
add eax, 030h
jmp short loc_683614
loc_683611:
lea eax, [edi + 4]
loc_683614:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
loc_683624:
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr [esi + 010h]
fld st(0)
fmul st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_683665
pop edi
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
add esp, 044h
ret 4
loc_683665:
mov al, byte ptr [esi + 018h]
test al, al
je short loc_6836c5
mov eax, dword ptr [esi + 028h]
test eax, eax
jne short loc_6836c5
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_683680
lea edx, [edi + 4]
loc_683680:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_68368c
add eax, 030h
jmp short loc_68368f
loc_68368c:
lea eax, [ecx + 4]
loc_68368f:
push edx
push eax
lea ecx, [esp + 01Ch]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 020h]
push 0
push 0
push edx
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 06Ch]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [edi + 055Ch]
add esp, 020h
loc_6836c5:
mov ecx, dword ptr [esi + 028h]
inc ecx
mov eax, ecx
cmp eax, 0Ah
mov dword ptr [esi + 028h], ecx
jle short loc_6836da
mov dword ptr [esi + 028h], 0
loc_6836da:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 040h]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 044h
ret 4
.text ends
end
