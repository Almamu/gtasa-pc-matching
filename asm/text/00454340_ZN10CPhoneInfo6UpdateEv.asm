.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable10SetHeadingEf:near
extern CPlaceable__GetMatrix:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _Z13PhonePickUpCBP21CAnimBlendAssociationPv:near
extern _Z14PhonePutDownCBP21CAnimBlendAssociationPv:near
extern _Z17FindPlayerVehicleib:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CPlayerInfo14MakePlayerSafeEbf:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed11SetPedStateE9ePedState:near
extern _ZN4CPed14IsPedInControlEv:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CCamera15SetWideScreenOnEv:near
extern _ZN7CCamera16SetWideScreenOffEv:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _rand:near
extern _twoPi:byte
extern fOne:byte
extern fZero:byte
extern unk_858b8c:byte
extern unk_858fe4:byte
extern unk_859aa4:byte
extern unk_859aec:byte
extern unk_859af0:byte
extern unk_859af4:byte
extern unk_977bb8:byte
extern unk_977bbc:byte
extern unk_977bc0:byte
extern unk_977bc4:byte
extern unk_977bc8:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN10CPhoneInfo6UpdateEv
public loc_4543ff
public loc_454423
public loc_45444e
public loc_454451
public loc_454475
public loc_454481
public loc_454493
public loc_4544a2
public loc_4544a5
public loc_4544ac
public loc_4544c0
public loc_4544e1
public loc_454521
public loc_454547
public loc_454563
public loc_45456d
public loc_45458b
public loc_454593
public loc_4545df
public loc_454608
public loc_45467f
public loc_45468b
public loc_45468e
public loc_4546ce
public loc_454751
public loc_454772
public loc_4547a9
public loc_4547cf
public loc_4547e6
public loc_4547f0
public loc_454815
public loc_45481d
public loc_454826
public loc_454828
public loc_45483c
public loc_454847
public loc_454876
public loc_45489b
public loc_4548a6
public loc_4548d3
public loc_4548ef
public loc_4548f8
.text segment byte public use32 'CODE'
_ZN10CPhoneInfo6UpdateEv:
sub esp, 024h
push ebx
push esi
push edi
mov esi, ecx
push -1
mov dword ptr [esp + 028h], esi
call near ptr _Z13FindPlayerPedi
movzx ecx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul ecx, ecx, 0190h
mov edi, eax
mov al, byte ptr ds:[unk_977bc4]
add ecx, offset _ZN6CWorld7PlayersE
add esp, 4
xor ebx, ebx
test al, al
mov dword ptr [esp + 020h], ecx
je near ptr loc_454423
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr ds:[unk_977bc8]
jbe near ptr loc_454423
push 0461C4000h
push ebx
call near ptr _ZN11CPlayerInfo14MakePlayerSafeEbf
mov ecx, offset TheCamera
call near ptr _ZN7CCamera16SetWideScreenOffEv
mov ecx, dword ptr [edi + 018h]
push 093h
push ecx
mov byte ptr ds:[unk_977bc4], bl
mov dword ptr ds:[unk_977bc0], ebx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
cmp eax, ebx
je short loc_4543ff
fld dword ptr [eax + 018h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short loc_4543ff
mov edx, dword ptr [edi + 018h]
push 041000000h
push 092h
push ebx
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
and byte ptr [eax + 02Eh], 0FBh
add esp, 010h
push edi
push offset _Z14PhonePutDownCBP21CAnimBlendAssociationPv
mov ecx, eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
jmp short loc_454423
loc_4543ff:
push ebx
call near ptr _ZN4CPad6GetPadEi
and byte ptr [eax + 010Eh], 0BFh
mov eax, dword ptr [edi + 0530h]
add esp, 4
cmp eax, 013h
jne short loc_454423
push 1
mov ecx, edi
call near ptr _ZN4CPed11SetPedStateE9ePedState
loc_454423:
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_454481
push ebx
push -1
mov byte ptr [esp + 017h], 0
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 8
cmp ecx, ebx
je short loc_45444e
lea eax, [ecx + 030h]
jmp short loc_454451
loc_45444e:
add eax, 4
loc_454451:
mov eax, dword ptr [eax]
push ebx
push -1
mov dword ptr [esp + 01Ch], eax
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 8
cmp ecx, ebx
je short loc_454475
lea eax, [ecx + 030h]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], ecx
jmp short loc_4544ac
loc_454475:
mov ecx, dword ptr [eax + 8]
add eax, 4
mov dword ptr [esp + 010h], ecx
jmp short loc_4544ac
loc_454481:
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
mov byte ptr [esp + 0Fh], 1
lea ecx, [eax + 030h]
jne short loc_454493
lea ecx, [edi + 4]
loc_454493:
cmp eax, ebx
mov edx, dword ptr [ecx]
mov dword ptr [esp + 014h], edx
je short loc_4544a2
add eax, 030h
jmp short loc_4544a5
loc_4544a2:
lea eax, [edi + 4]
loc_4544a5:
mov eax, dword ptr [eax + 4]
mov dword ptr [esp + 010h], eax
loc_4544ac:
cmp dword ptr [esi + 4], ebx
mov dword ptr [esp + 01Ch], ebx
db 0Fh,08Eh,036h,04h,00h,00h ; jle 0x4548ef
add esi, 030h
push ebp
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4544c0:
mov al, byte ptr [esi + 8]
test al, al
db 0Fh,084h,0ABh,03h,00h,00h ; je 0x454876
mov eax, dword ptr [esi + 4]
add eax, -4
cmp eax, 5
db 0Fh,087h,04Eh,03h,00h,00h ; ja 0x454828
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4548f8]
dd offset loc_4548f8
loc_4544e1:
mov al, byte ptr ds:[unk_977bbc]
test al, al
jne short loc_454547
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, 016E06895h
mul ecx
sub ecx, edx
shr ecx, 1
add ecx, edx
shr ecx, 0Ah
test cl, 1
je short loc_454547
mov ebp, dword ptr [esi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_454521
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_454521:
mov ebp, dword ptr [ebp + 014h]
call near ptr _rand
and eax, 03FFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_859af4]
fadd dword ptr ds:[fOne]
fstp dword ptr [ebp + 028h]
jmp short loc_45456d
loc_454547:
mov ebp, dword ptr [esi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_454563
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_454563:
mov eax, dword ptr [ebp + 014h]
mov dword ptr [eax + 028h], 03F800000h
loc_45456d:
mov edx, dword ptr [esi]
mov eax, dword ptr [edx + 018h]
test eax, eax
je short loc_454593
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [edx + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_45458b
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_454593
loc_45458b:
lea ecx, [edx + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_454593:
mov ecx, dword ptr [esi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_454828
mov al, byte ptr ds:[unk_977bbc]
test al, al
jne near ptr loc_454828
mov ecx, edi
call near ptr _ZN4CPed14IsPedInControlEv
test al, al
je near ptr loc_454828
fld dword ptr [esp + 018h]
lea ebp, [esi - 028h]
fsub dword ptr [ebp]
fcom dword ptr ds:[fZero]
fst dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_4545df
fchs
loc_4545df:
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_454828
fld dword ptr [esp + 014h]
fsub dword ptr [esi - 024h]
fcom dword ptr ds:[fZero]
fld st(0)
fnstsw ax
test ah, 5
jp short loc_454608
fchs
loc_454608:
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_454826
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 030h]
mov dword ptr [esp + 02Ch], ecx
mov ecx, dword ptr [esi]
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr [esi]
mov ebx, eax
call near ptr CPlaceable__GetMatrix
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 014h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ebx + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fsqrt
fxch st(1)
fxch st(1)
fdivp st(1), st(0)
fcomp dword ptr ds:[unk_859af0]
fnstsw ax
test ah, 5
jp near ptr loc_454828
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_45467f
lea edx, [eax + 4]
loc_45467f:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_45468b
lea eax, [ecx + 030h]
jmp short loc_45468e
loc_45468b:
add eax, 4
loc_45468e:
fld dword ptr [esp + 014h]
sub esp, 8
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 020h]
fsub dword ptr [eax]
fstp dword ptr [esp]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fadd dword ptr ds:[unk_858fe4]
add esp, 8
fcom dword ptr ds:[_twoPi]
fst dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne short loc_4546ce
fsub dword ptr ds:[_twoPi]
fst dword ptr [esp + 01Ch]
loc_4546ce:
mov edx, dword ptr [esp + 01Ch]
fst dword ptr [edi + 0558h]
push edx
fstp dword ptr [edi + 055Ch]
mov ecx, edi
call near ptr _ZN10CPlaceable10SetHeadingEf
push 013h
mov ecx, edi
call near ptr _ZN4CPed11SetPedStateE9ePedState
push 0
call near ptr _ZN4CPad6GetPadEi
or byte ptr [eax + 010Eh], 040h
add esp, 4
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15SetWideScreenOnEv
mov ecx, dword ptr [esp + 024h]
push 0461C4000h
push 1
call near ptr _ZN11CPlayerInfo14MakePlayerSafeEbf
mov eax, dword ptr [edi + 018h]
push 040800000h
push 091h
push 0
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push ebp
push offset _Z13PhonePickUpCBP21CAnimBlendAssociationPv
mov ecx, eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov dword ptr ds:[unk_977bb8], edi
mov byte ptr ds:[unk_977bbc], 1
jmp near ptr loc_454828
loc_454751:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, dword ptr [esi - 4]
cmp ecx, 0EA60h
jbe near ptr loc_454828
mov dword ptr [esi + 4], 6
jmp near ptr loc_454828
loc_454772:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ebp, dword ptr [esi]
mov eax, 016E06895h
mul ecx
mov eax, dword ptr [ebp + 014h]
sub ecx, edx
shr ecx, 1
add ecx, edx
shr ecx, 0Ah
test cl, 1
je short loc_4547cf
test eax, eax
jne short loc_4547a9
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_4547a9:
mov ebp, dword ptr [ebp + 014h]
call near ptr _rand
and eax, 03FFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_859af4]
fadd dword ptr ds:[fOne]
fstp dword ptr [ebp + 028h]
jmp short loc_4547f0
loc_4547cf:
test eax, eax
jne short loc_4547e6
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebp + 014h]
push eax
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_4547e6:
mov ecx, dword ptr [ebp + 014h]
mov dword ptr [ecx + 028h], 03F800000h
loc_4547f0:
mov edx, dword ptr [esi]
mov eax, dword ptr [edx + 018h]
test eax, eax
je short loc_45481d
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [edx + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_454815
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
mov ecx, dword ptr [esi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
jmp short loc_454828
loc_454815:
lea ecx, [edx + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_45481d:
mov ecx, dword ptr [esi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
jmp short loc_454828
loc_454826:
fstp st(0)
loc_454828:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_45483c
add eax, 030h
mov ebx, eax
mov edx, eax
mov ecx, eax
jmp short loc_454847
loc_45483c:
mov eax, offset unk_b6f02c
mov ebx, eax
mov edx, eax
mov ecx, eax
loc_454847:
fld dword ptr [ecx + 4]
fsub dword ptr [esi - 024h]
fld dword ptr [edx + 4]
fsub dword ptr [esi - 024h]
fmulp st(1), st(0)
fld dword ptr [ebx]
fsub dword ptr [esi - 028h]
fld dword ptr [eax]
fsub dword ptr [esi - 028h]
fmulp st(1), st(0)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_859aa4]
fnstsw ax
test ah, 041h
jne short loc_4548d3
mov byte ptr [esi + 8], 0
jmp short loc_4548d3
loc_454876:
mov edx, dword ptr [esi]
xor eax, eax
mov al, byte ptr [edx + 020h]
add eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
test al, 0Fh
jne short loc_4548d3
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_45489b
add eax, 030h
mov ebx, eax
mov edx, eax
mov ecx, eax
jmp short loc_4548a6
loc_45489b:
mov eax, offset unk_b6f02c
mov ebx, eax
mov edx, eax
mov ecx, eax
loc_4548a6:
fld dword ptr [ecx + 4]
fsub dword ptr [esi - 024h]
fld dword ptr [edx + 4]
fsub dword ptr [esi - 024h]
fmulp st(1), st(0)
fld dword ptr [ebx]
fsub dword ptr [esi - 028h]
fld dword ptr [eax]
fsub dword ptr [esi - 028h]
fmulp st(1), st(0)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_859aec]
fnstsw ax
test ah, 5
jp short loc_4548d3
mov byte ptr [esi + 8], 1
loc_4548d3:
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [ecx + 4]
inc eax
add esi, 034h
cmp eax, edx
mov dword ptr [esp + 020h], eax
db 0Fh,08Ch,0D2h,0FBh,0FFh,0FFh ; jl 0x4544c0
pop ebp
loc_4548ef:
pop edi
pop esi
pop ebx
add esp, 024h
ret
mov edi, edi
loc_4548f8:
dd offset loc_4544e1
dd offset loc_4544e1
dd offset loc_4544e1
dd offset loc_454828
dd offset loc_454751
dd offset loc_454772
.text ends
end
