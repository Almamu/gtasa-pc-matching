.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlaceable__GetMatrix:near
extern CTask_870B74__constructor4:near
extern CVector__Sub:near
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN4CPad19ExitVehicleJustDownEv:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN9CPhysical15AddToMovingListEv:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _eh_handler_693c40:near
extern dummy_6916E0:near
extern fZero:byte
extern sub_692ff0:near
extern sub_6930f0:near
extern sub_693440:near
extern unk_870a64:byte
public CTask_870B2C__m1C
public ?ProcessPed@CTaskSimpleHoldEntity@@UAE_NPAVCPed@@@Z
public loc_693d37
public loc_693d3b
public loc_693d3c
public loc_693d6e
public loc_693d7d
public loc_693d91
public loc_693db8
public loc_693dcc
public loc_693dd0
public loc_693dd1
public loc_693ded
public loc_693dfd
public loc_693e0e
public loc_693e2f
public loc_693eb1
public loc_693ecb
public loc_693ef2
public loc_693f16
public loc_693f9d
public loc_693fac
public loc_693faf
public loc_693fe9
public loc_693fff
public loc_69403f
public loc_694041
public loc_694080
.text segment byte public use32 'CODE'
CTask_870B2C__m1C:
?ProcessPed@CTaskSimpleHoldEntity@@UAE_NPAVCPed@@@Z:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_693c40
push eax
mov dword ptr fs:[0], esp
sub esp, 030h
push esi
mov esi, ecx
mov al, byte ptr [esi + 035h]
test al, al
push edi
mov edi, dword ptr [esp + 048h]
je near ptr loc_693dd1
mov eax, dword ptr [esi]
push ebp
mov byte ptr [esi + 035h], 0
call dword ptr [eax + 010h]
cmp eax, 0135h
jne near ptr loc_693d3c
mov eax, dword ptr [esi + 8]
test eax, eax
push ebx
lea ebx, [esi + 8]
jne near ptr loc_693d3b
mov eax, dword ptr [esi + 030h]
test eax, eax
jne near ptr loc_693d3b
mov eax, dword ptr [esi + 024h]
test eax, eax
jne near ptr loc_693d3b
mov eax, dword ptr [edi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
je short loc_693d37
mov eax, dword ptr [edi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0133h
jne short loc_693d37
mov eax, dword ptr [edi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov ebp, eax
test ebp, ebp
je short loc_693d37
mov ecx, dword ptr [ebp + 8]
test ecx, ecx
je short loc_693d37
mov eax, dword ptr [ebp + 024h]
test eax, eax
je short loc_693d37
push ebx
mov dword ptr [ebx], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
lea eax, [ebp + 0Ch]
mov edx, dword ptr [eax]
lea ecx, [esi + 0Ch]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov dword ptr [esi + 020h], 013Fh
mov ecx, dword ptr [ebp + 024h]
mov dword ptr [esi + 024h], ecx
push edi
mov ecx, esi
call near ptr sub_693440
mov ecx, ebp
call near ptr dummy_6916E0
jmp short loc_693d3b
loc_693d37:
mov byte ptr [esi + 034h], 1
loc_693d3b:
pop ebx
loc_693d3c:
mov eax, dword ptr [esi + 8]
test eax, eax
je near ptr loc_693dcc
mov cl, byte ptr [esi + 034h]
test cl, cl
jne short loc_693dcc
and dword ptr [eax + 01Ch], 0FFFFFFFEh
mov ecx, dword ptr [esi + 8]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 4
jne short loc_693d91
mov eax, dword ptr [ecx + 01Ch]
db 084h,0C2h ; test dl, al
jne short loc_693d6e
test eax, 040000h
je short loc_693d7d
loc_693d6e:
mov eax, dword ptr [ecx]
push 0
call dword ptr [eax + 010h]
mov ecx, dword ptr [esi + 8]
call near ptr _ZN9CPhysical15AddToMovingListEv
loc_693d7d:
mov eax, dword ptr [esi + 8]
or dword ptr [eax + 040h], 02000000h
mov ecx, dword ptr [esi + 8]
mov byte ptr [ecx + 0B8h], 0
loc_693d91:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_693db8
fld dword ptr [eax + 014h]
fld dword ptr [eax + 010h]
fchs
fxch st(1)
fpatan
fld dword ptr [edi + 0558h]
fxch st(1)
fsub st(0), st(1)
fstp dword ptr [esi + 01Ch]
fstp st(0)
jmp short loc_693dd0
loc_693db8:
fld dword ptr [ecx + 010h]
fld dword ptr [edi + 0558h]
fxch st(1)
fsub st(0), st(1)
fstp dword ptr [esi + 01Ch]
fstp st(0)
jmp short loc_693dd0
loc_693dcc:
mov byte ptr [esi + 034h], 1
loc_693dd0:
pop ebp
loc_693dd1:
mov al, byte ptr [esi + 034h]
test al, al
je short loc_693ded
pop edi
mov al, 1
pop esi
mov ecx, dword ptr [esp + 030h]
mov dword ptr fs:[0], ecx
add esp, 03Ch
ret 4
loc_693ded:
cmp dword ptr [esi + 020h], 0BFh
jne short loc_693dfd
mov eax, dword ptr [esi + 030h]
test eax, eax
je short loc_693e2f
loc_693dfd:
mov eax, dword ptr [esi + 038h]
test eax, eax
jne short loc_693e0e
push edi
mov ecx, esi
call near ptr sub_692ff0
jmp short loc_693e2f
loc_693e0e:
fld dword ptr [eax + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_693e2f
mov al, byte ptr [esi + 036h]
test al, al
jne short loc_693e2f
push 1
push edi
mov ecx, esi
call near ptr sub_6930f0
loc_693e2f:
mov eax, dword ptr [esi + 8]
test eax, eax
je near ptr loc_694080
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010h]
sub eax, 0133h
je near ptr loc_693fe9
dec eax
je short loc_693eb1
dec eax
jne near ptr loc_694080
mov eax, dword ptr [edi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
je near ptr loc_694080
mov eax, dword ptr [edi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0133h
jne near ptr loc_694080
mov eax, dword ptr [edi + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edx, dword ptr [eax]
push 0
push 1
push edi
mov ecx, eax
call dword ptr [edx + 018h]
jmp near ptr loc_694080
loc_693eb1:
mov eax, dword ptr [esi + 038h]
test eax, eax
je short loc_693ecb
fld dword ptr [eax + 020h]
fld dword ptr [esi + 03Ch]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_694080
loc_693ecb:
fld dword ptr [esi + 040h]
lea ecx, [esi + 040h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_693ef2
fld dword ptr [esi + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_694080
loc_693ef2:
push ecx
mov ecx, dword ptr [esi + 8]
call near ptr CPlaceable__GetMatrix
push eax
lea eax, [esp + 010h]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov eax, dword ptr [edi + 014h]
add esp, 0Ch
test eax, eax
lea ecx, [eax + 030h]
jne short loc_693f16
lea ecx, [edi + 4]
loc_693f16:
test eax, eax
fld dword ptr [esp + 8]
fsub dword ptr [ecx]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [ecx + 8]
lea ecx, [eax + 030h]
fst dword ptr [esp + 010h]
fmul dword ptr [eax + 8]
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fdiv dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_870a64]
fadd dword ptr [edi + 04D8h]
fstp dword ptr [edi + 04D8h]
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 018h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fdiv dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_870a64]
fadd dword ptr [edi + 04DCh]
fstp dword ptr [edi + 04DCh]
jne short loc_693f9d
lea ecx, [edi + 4]
loc_693f9d:
mov esi, dword ptr [esi + 8]
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_693fac
add eax, 030h
jmp short loc_693faf
loc_693fac:
lea eax, [esi + 4]
loc_693faf:
push ecx
push eax
lea ecx, [esp + 01Ch]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 014h], edx
fld dword ptr [esp + 014h]
mov ecx, dword ptr [eax + 4]
fchs
mov dword ptr [esp + 018h], ecx
fld dword ptr [esp + 018h]
fpatan
mov edx, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 010h], edx
fstp dword ptr [edi + 055Ch]
jmp near ptr loc_694080
loc_693fe9:
mov esi, dword ptr [esi + 024h]
cmp esi, 051h
je short loc_693fff
cmp esi, 052h
je short loc_693fff
cmp esi, 053h
jne near ptr loc_694080
loc_693fff:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_694080
mov ecx, edi
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
mov ecx, eax
call near ptr _ZN4CPad19ExitVehicleJustDownEv
test al, al
je short loc_694080
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 048h], eax
test eax, eax
mov dword ptr [esp + 040h], 0
je short loc_69403f
mov ecx, eax
call near ptr CTask_870B74__constructor4
jmp short loc_694041
loc_69403f:
xor eax, eax
loc_694041:
push 0
push eax
or esi, 0FFFFFFFFh
push 3
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 04Ch], esi
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov edi, dword ptr [edi + 047Ch]
push 0
lea eax, [esp + 024h]
push eax
lea ecx, [edi + 068h]
mov dword ptr [esp + 048h], 1
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 020h]
mov dword ptr [esp + 040h], esi
call near ptr _ZN19CEventScriptCommandD2Ev
loc_694080:
mov ecx, dword ptr [esp + 038h]
pop edi
xor al, al
pop esi
mov dword ptr fs:[0], ecx
add esp, 03Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
