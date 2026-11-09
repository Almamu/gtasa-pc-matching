.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CGameLogic26IsPlayerUse2PlayerControlsEP10CPlayerPed:near
extern _ZN10CGameLogic34IsPlayerAllowedToGoInThisDirectionEP10CPlayerPed7CVectorf:near
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN15CTaskSimpleDuck10CanPedDuckEP4CPed:near
extern _ZN16CPedIntelligence20SetTaskDuckSecondaryEt:near
extern _ZN4CPad12DuckJustDownEv:near
extern _ZN4CPad16GetPedWalkUpDownEv:near
extern _ZN4CPad19GetPedWalkLeftRightEv:near
extern _ZN4CPad7GetDuckEv:near
extern _ZN4CPad9GetSprintEv:near
extern _ZN4CPad9GetTargetEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK16CPedIntelligence15GetTaskFightingEv:near
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern _ZN16CTaskSimpleFight12ControlFightEP7CEntitya:near
extern unk_858b38:byte
extern unk_858b88:byte
extern unk_858b8c:byte
extern unk_858c4c:byte
extern unk_858c54:byte
extern unk_858ca8:byte
extern unk_858f40:byte
extern unk_87086c:byte
extern unk_870870:byte
extern unk_b6f178:byte
public _ZN23CTaskSimplePlayerOnFoot20PlayerControlFighterEP10CPlayerPed
public loc_68757a
public loc_6876b9
public loc_6876ce
public loc_6876f4
public loc_687736
public loc_687795
public loc_6877af
public loc_6877d5
public loc_687821
public loc_687874
public loc_68789b
public loc_6878a2
public loc_6878d3
public loc_687914
public loc_68791b
public loc_687956
public loc_687967
public loc_687989
public loc_6879d1
public loc_687a06
public loc_687a12
public loc_687a1b
public loc_687a50
public loc_687a5c
public loc_687a65
public loc_687a7c
public loc_687a88
public loc_687a8b
public loc_687aca
public loc_687ace
public loc_687ae1
public loc_687b07
public loc_687b33
public loc_687b4e
public loc_687b68
public loc_687b6c
public loc_687bb9
public loc_687bcc
public loc_687bce
public loc_687c05
public loc_687c0e
.text segment byte public use32 'CODE'
_ZN23CTaskSimplePlayerOnFoot20PlayerControlFighterEP10CPlayerPed:
sub esp, 028h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 038h]
push edi
mov edi, ecx
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
test eax, eax
mov dword ptr [esp + 014h], eax
je near ptr loc_687c0e
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + esi*1 + 05A0h]
push 1
push eax
xor bl, bl
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
add esp, 8
test ecx, ecx
je short loc_68757a
mov bl, 1
loc_68757a:
mov ecx, esi
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
mov ebp, eax
mov ecx, ebp
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
movsx ecx, ax
mov dword ptr [esp + 03Ch], ecx
mov ecx, ebp
fild dword ptr [esp + 03Ch]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN4CPad16GetPedWalkUpDownEv
movsx edx, ax
mov dword ptr [esp + 03Ch], edx
push esi
fild dword ptr [esp + 040h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 02Ch]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858ca8]
fstp dword ptr [esp + 014h]
call near ptr _ZN10CGameLogic26IsPlayerUse2PlayerControlsEP10CPlayerPed
add esp, 4
test al, al
je near ptr loc_6876ce
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 03Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6877af
mov eax, dword ptr [esp + 028h]
fld dword ptr [esp + 024h]
push eax
fchs
push ecx
fstp dword ptr [esp]
push 0
push 0
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fsub dword ptr ds:[unk_b6f178]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fld st(0)
fsin
add esp, 014h
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 044h], 0
push esi
fchs
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
mov dword ptr [edx], eax
fcos
mov eax, dword ptr [esp + 048h]
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN10CGameLogic34IsPlayerAllowedToGoInThisDirectionEP10CPlayerPed7CVectorf
add esp, 014h
test al, al
je short loc_6876b9
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fmul dword ptr [esp + 03Ch]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 014h]
fld dword ptr [esp + 02Ch]
jmp near ptr loc_687795
loc_6876b9:
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 0
jmp near ptr loc_6877af
loc_6876ce:
mov eax, dword ptr [esi + 071Ch]
test eax, eax
jne short loc_6876f4
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je near ptr loc_6877af
mov ecx, ebp
call near ptr _ZN4CPad9GetTargetEv
test al, al
je near ptr loc_6877af
loc_6876f4:
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 03Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6877af
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_687736
mov dword ptr [esp + 03Ch], 03F800000h
loc_687736:
mov ecx, dword ptr [esp + 028h]
fld dword ptr [esp + 024h]
push ecx
fchs
push ecx
fstp dword ptr [esp]
push 0
push 0
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fsub dword ptr ds:[unk_b6f178]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
push edx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fld st(0)
fsin
mov eax, dword ptr [esi + 014h]
add esp, 014h
fchs
fxch st(1)
fcos
fld st(0)
fmul dword ptr [eax + 4]
fld st(2)
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fmul dword ptr [esp + 03Ch]
fstp dword ptr [esp + 024h]
fmul dword ptr [eax + 014h]
fxch st(1)
loc_687795:
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fld dword ptr [eax + 018h]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fmul dword ptr [esp + 03Ch]
fchs
fstp dword ptr [esp + 028h]
loc_6877af:
mov eax, dword ptr [esi + 071Ch]
test eax, eax
jne near ptr loc_6879d1
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je short loc_6877d5
mov ecx, ebp
call near ptr _ZN4CPad9GetTargetEv
test al, al
jne near ptr loc_6879d1
loc_6877d5:
mov eax, dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
push eax
fchs
push ecx
fstp dword ptr [esp]
push 0
push 0
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 034h]
add esp, 010h
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 03Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_687874
mov dword ptr [esp + 03Ch], 03F800000h
loc_687821:
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_6878d3
fld dword ptr [esp + 03Ch]
mov ecx, dword ptr [esi + 0480h]
fchs
fld st(0)
fsub dword ptr [ecx + 010h]
fst dword ptr [esp + 01Ch]
fabs
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_6878a2
fstp st(0)
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_68789b
fld dword ptr [esp + 010h]
fadd dword ptr [ecx + 010h]
jmp short loc_6878a2
loc_687874:
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_687821
mov ecx, dword ptr [esi + 0480h]
xor eax, eax
mov dword ptr [ecx + 0Ch], eax
mov edx, dword ptr [esi + 0480h]
mov dword ptr [edx + 010h], eax
jmp short loc_6878d3
loc_68789b:
fld dword ptr [ecx + 010h]
fsub dword ptr [esp + 010h]
loc_6878a2:
fstp dword ptr [ecx + 010h]
mov eax, dword ptr [esi + 0480h]
fld dword ptr [esp + 018h]
mov dword ptr [eax + 0Ch], 0
fsub dword ptr ds:[unk_b6f178]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esi + 055Ch]
add esp, 4
loc_6878d3:
mov eax, dword ptr [esi + 071Ch]
test eax, eax
jne short loc_687914
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_687914
mov edx, dword ptr [esp + 014h]
cmp byte ptr [edx + 027h], 0Bh
jge short loc_687914
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
add dword ptr [edi + 010h], eax
jmp short loc_68791b
loc_687914:
mov dword ptr [edi + 010h], 0
loc_68791b:
mov ecx, ebp
call near ptr _ZN4CPad9GetSprintEv
test al, al
jne short loc_687967
mov ecx, ebp
call near ptr _ZN4CPad7GetDuckEv
test al, al
jne short loc_687967
test bl, bl
jne short loc_687967
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_687967
mov eax, dword ptr [edi + 010h]
fild dword ptr [edi + 010h]
test eax, eax
jge short loc_687956
fadd dword ptr ds:[unk_858c54]
loc_687956:
fcomp dword ptr ds:[unk_870870]
fnstsw ax
test ah, 1
jne near ptr loc_687b68
loc_687967:
mov ecx, ebp
call near ptr _ZN4CPad9GetSprintEv
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_858b8c]
mov edi, 010h
fnstsw ax
test ah, 041h
je short loc_687989
mov edi, 0Fh
loc_687989:
mov ecx, ebp
call near ptr _ZN4CPad12DuckJustDownEv
test al, al
je near ptr loc_687b4e
push esi
call near ptr _ZN15CTaskSimpleDuck10CanPedDuckEP4CPed
add esp, 4
test al, al
je near ptr loc_687b4e
mov ecx, dword ptr [esi + 047Ch]
push 0
call near ptr _ZN16CPedIntelligence20SetTaskDuckSecondaryEt
mov ecx, dword ptr [esp + 014h]
mov edi, 012h
push edi
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_6879d1:
mov ecx, dword ptr [esi + 0480h]
fld dword ptr [esp + 028h]
fsub dword ptr [ecx + 010h]
fld st(0)
fabs
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_687a12
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_687a06
fld dword ptr [esp + 010h]
fadd dword ptr [ecx + 010h]
fstp dword ptr [ecx + 010h]
jmp short loc_687a1b
loc_687a06:
fld dword ptr [ecx + 010h]
fsub dword ptr [esp + 010h]
fstp dword ptr [ecx + 010h]
jmp short loc_687a1b
loc_687a12:
mov edx, dword ptr [esp + 028h]
fstp st(0)
mov dword ptr [ecx + 010h], edx
loc_687a1b:
mov ecx, dword ptr [esi + 0480h]
fld dword ptr [esp + 024h]
fsub dword ptr [ecx + 0Ch]
fld st(0)
fabs
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_687a5c
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_687a50
fld dword ptr [esp + 010h]
fadd dword ptr [ecx + 0Ch]
fstp dword ptr [ecx + 0Ch]
jmp short loc_687a65
loc_687a50:
fld dword ptr [ecx + 0Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [ecx + 0Ch]
jmp short loc_687a65
loc_687a5c:
mov eax, dword ptr [esp + 024h]
fstp st(0)
mov dword ptr [ecx + 0Ch], eax
loc_687a65:
mov ecx, dword ptr [esi + 071Ch]
test ecx, ecx
je short loc_687aca
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_687a7c
lea edx, [esi + 4]
loc_687a7c:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_687a88
add eax, 030h
jmp short loc_687a8b
loc_687a88:
lea eax, [ecx + 4]
loc_687a8b:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_87086c]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_687aca
mov edi, dword ptr [esp + 014h]
cmp byte ptr [edi + 027h], 0Bh
jl short loc_687ae1
jmp short loc_687ace
loc_687aca:
mov edi, dword ptr [esp + 014h]
loc_687ace:
mov ecx, ebp
call near ptr _ZN4CPad9GetSprintEv
test al, al
jne short loc_687ae1
test bl, bl
je near ptr loc_687b6c
loc_687ae1:
mov ecx, ebp
call near ptr _ZN4CPad9GetSprintEv
test al, al
je short loc_687b07
mov ecx, dword ptr [esp + 014h]
mov edi, 011h
push edi
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687b07:
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[unk_858f40]
fnstsw ax
test ah, 5
jp short loc_687b33
mov ecx, dword ptr [esp + 014h]
mov edi, 010h
push edi
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687b33:
mov ecx, dword ptr [esp + 014h]
mov edi, 0Fh
push edi
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687b4e:
test edi, edi
jbe short loc_687b68
mov ecx, dword ptr [esp + 014h]
push edi
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687b68:
mov edi, dword ptr [esp + 014h]
loc_687b6c:
mov esi, dword ptr [esi + 0480h]
fld dword ptr [esi + 010h]
fabs
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_687bcc
fld dword ptr [esi + 0Ch]
fabs
fxch st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_687bce
fld dword ptr [esi + 010h]
mov ecx, edi
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_687bb9
push 3
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687bb9:
push 5
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687bcc:
fstp st(0)
loc_687bce:
fld dword ptr [esi + 0Ch]
fabs
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_687c0e
fld dword ptr [esi + 0Ch]
mov ecx, edi
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_687c05
push 6
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
loc_687c05:
push 4
push 0
call near ptr _ZN16CTaskSimpleFight12ControlFightEP7CEntitya
loc_687c0e:
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
