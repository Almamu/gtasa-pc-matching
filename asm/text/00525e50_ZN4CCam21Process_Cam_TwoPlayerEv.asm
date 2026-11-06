.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Magnitude:near
extern TheText:byte
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CGameLogic18n2PlayerPedInFocusE:byte
extern _ZN10CGameLogic20nPrintFocusHelpTimerE:byte
extern _ZN10CGameLogic22nPrintFocusHelpCounterE:byte
extern _ZN4CCam20Process_FollowCar_SAERK7CVectorfffb:near
extern _ZN4CCam20Process_FollowPed_SAERK7CVectorfffb:near
extern _ZN4CHud14SetHelpMessageEPcbbb:near
extern _ZN4CPad18AimWeaponLeftRightEP4CPed:near
extern _ZN4CPad25CycleCameraModeUpJustDownEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CVector9NormaliseEv:near
extern __CIpow:near
extern _minusPi:byte
extern _twoPi:byte
extern aWrn2_2p:byte
extern fOne:byte
extern fZero:byte
extern sub_513220:near
extern sub_5132d0:near
extern unk_858bf4:byte
extern unk_858c58:byte
extern unk_858fcc:byte
extern unk_858fe4:byte
extern unk_859b50:byte
extern unk_85a5c4:byte
extern unk_85f3c4:byte
extern unk_862f58:byte
extern unk_862f5c:byte
extern unk_8cc4a0:byte
extern unk_8cc5e0:byte
extern unk_8cc5e4:byte
extern unk_8cc5e8:byte
extern unk_8cc5ec:byte
extern unk_8ccb80:byte
extern unk_b6ec24:byte
extern unk_b6ec28:byte
extern unk_b7cf28:byte
public _ZN4CCam21Process_Cam_TwoPlayerEv
public loc_525e87
public loc_525eb1
public loc_525ed5
public loc_525efa
public loc_525f0e
public loc_525f60
public loc_525f6c
public loc_525f7f
public loc_525f83
public loc_525f8d
public loc_525f9e
public loc_525fc7
public loc_525fea
public loc_52600d
public loc_52602a
public loc_526104
public loc_52611b
public loc_52611f
public loc_52613a
public loc_526147
public loc_526170
public loc_526189
public loc_52618b
public loc_5261a8
public loc_5261bb
public loc_5261bd
public loc_5261c7
public loc_5261cb
public loc_526241
public loc_526265
public loc_52626b
public loc_52627d
public loc_5262a4
public loc_5262c1
public loc_5262dc
public loc_5262e2
public loc_526397
public loc_5263ac
public loc_5263f5
public loc_526410
public loc_526414
public loc_52648a
public loc_5264ae
public loc_5264b4
public loc_5264c6
public loc_5264d0
public loc_5264d4
public loc_5264e7
public loc_526502
public loc_5265c9
public loc_526618
public loc_5266a9
public loc_5266d6
public loc_5266d9
public loc_5266fd
public loc_526715
public loc_526718
public loc_52673c
public loc_526769
public loc_52676c
public loc_52678f
public loc_52679b
public loc_52679e
.text segment byte public use32 'CODE'
_ZN4CCam21Process_Cam_TwoPlayerEv:
sub esp, 074h
push ebx
push ebp
push esi
push edi
xor ebx, ebx
push ebx
mov esi, ecx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
test al, al
je short loc_525e87
mov edi, dword ptr ds:[_ZN10CGameLogic18n2PlayerPedInFocusE]
xor eax, eax
cmp edi, ebx
setne al
dec eax
and eax, 2
mov dword ptr ds:[_ZN10CGameLogic18n2PlayerPedInFocusE], eax
jmp short loc_525eb1
loc_525e87:
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
test al, al
je short loc_525eb1
mov edx, dword ptr ds:[_ZN10CGameLogic18n2PlayerPedInFocusE]
xor ecx, ecx
cmp edx, 1
sete cl
inc ecx
mov dword ptr ds:[_ZN10CGameLogic18n2PlayerPedInFocusE], ecx
loc_525eb1:
mov eax, dword ptr ds:[_ZN10CGameLogic18n2PlayerPedInFocusE]
sub eax, ebx
je near ptr loc_52673c
dec eax
je near ptr loc_5266a9
mov dword ptr [esi + 0ACh], 0BF060A92h
mov dword ptr [esi + 0B0h], ebx
loc_525ed5:
lea edi, [ebx + 1]
mov eax, edi
cdq
sub eax, edx
sar eax, 1
test bl, 1
je short loc_525efa
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858fcc]
fadd dword ptr [esi + 0BCh]
jmp short loc_525f0e
loc_525efa:
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858fcc]
fsubr dword ptr [esi + 0BCh]
loc_525f0e:
lea ebp, [esi + 0148h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
push ebp
lea edx, [esp + 044h]
push edx
lea eax, [esp + 03Ch]
push eax
push ecx
mov ecx, esi
call near ptr sub_5132d0
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 038h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 048h]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr sub_513220
test al, al
jne short loc_525f60
mov ebx, edi
cmp ebx, 015h
jl near ptr loc_525ed5
jmp short loc_525f6c
loc_525f60:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_b6ec24], ecx
loc_525f6c:
xor edi, edi
cmp ebx, 015h
jne short loc_525f7f
mov edx, dword ptr [esi + 0BCh]
mov dword ptr [esp + 010h], edx
jmp short loc_525f83
loc_525f7f:
cmp ebx, edi
jle short loc_525f8d
loc_525f83:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_b6ec28], eax
loc_525f8d:
mov al, byte ptr [esi + 0Ah]
test al, al
je short loc_525f9e
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esi + 0BCh], ecx
loc_525f9e:
fld dword ptr [esp + 010h]
fld dword ptr [esi + 0BCh]
fadd dword ptr ds:[_Pi]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_525fc7
fstp st(0)
fld dword ptr [esp + 010h]
fsub dword ptr ds:[_twoPi]
jmp short loc_525fea
loc_525fc7:
fld dword ptr [esi + 0BCh]
fsub dword ptr ds:[_Pi]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_525fea
fstp st(0)
fld dword ptr [esp + 010h]
fadd dword ptr ds:[_twoPi]
loc_525fea:
fsub dword ptr [esi + 0BCh]
fmul dword ptr ds:[unk_862f58]
fcom dword ptr ds:[unk_862f5c]
fnstsw ax
test ah, 041h
jne short loc_52600d
fstp st(0)
fld dword ptr ds:[unk_862f5c]
jmp short loc_52602a
loc_52600d:
fld dword ptr ds:[unk_862f5c]
fchs
fstp dword ptr [esp + 020h]
fcom dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_52602a
fstp st(0)
fld dword ptr [esp + 020h]
loc_52602a:
cmp ebx, edi
fadd dword ptr [esi + 0BCh]
mov dword ptr [esp + 014h], 0
fstp dword ptr [esp + 020h]
jne near ptr loc_52627d
mov edx, dword ptr ds:[unk_b6ec28]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 03E8h
cmp eax, edx
jb near ptr loc_52627d
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr ds:[unk_b7cf28]
fld dword ptr [ecx + 044h]
fadd dword ptr [eax + 044h]
fstp dword ptr [esp + 028h]
fld dword ptr [ecx + 048h]
fadd dword ptr [eax + 048h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [ecx + 04Ch]
fadd dword ptr [eax + 04Ch]
fst dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fcom dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne near ptr loc_5261bb
fld dword ptr ds:[unk_8cc5e8]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr [esp + 01Ch]
fld dword ptr ds:[unk_8cc5ec]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fchs
fld dword ptr [esp + 02Ch]
fpatan
fsub dword ptr ds:[unk_858fe4]
fst dword ptr [esp + 014h]
fsub dword ptr [esp + 020h]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_526104
fstp st(0)
fld dword ptr [esp + 014h]
fsub dword ptr ds:[_twoPi]
jmp short loc_52611b
loc_526104:
fcomp dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_52611f
fld dword ptr [esp + 014h]
fadd dword ptr ds:[_twoPi]
loc_52611b:
fstp dword ptr [esp + 014h]
loc_52611f:
fsqrt
fmul dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_52613a
fld dword ptr ds:[fOne]
jmp short loc_526147
loc_52613a:
lea ecx, [esp + 028h]
call near ptr CVector__Magnitude
fmul dword ptr [esp + 01Ch]
loc_526147:
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 020h]
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_526170
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 014h], eax
jmp short loc_52618b
loc_526170:
fld dword ptr [esp + 018h]
fchs
fld dword ptr [esp + 014h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_526189
fstp dword ptr [esp + 014h]
jmp short loc_52618b
loc_526189:
fstp st(0)
loc_52618b:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne short loc_5261a8
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858fcc]
jmp short loc_5261c7
loc_5261a8:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jp short loc_5261cb
jmp short loc_5261bd
loc_5261bb:
fstp st(0)
loc_5261bd:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858fcc]
loc_5261c7:
fstp dword ptr [esp + 010h]
loc_5261cb:
fld dword ptr [esp + 014h]
fabs
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne near ptr loc_52627d
mov eax, dword ptr [esp + 010h]
push ebp
lea ecx, [esp + 044h]
push ecx
lea edx, [esp + 03Ch]
push edx
push eax
mov ecx, esi
call near ptr sub_5132d0
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr sub_513220
test al, al
jne short loc_52627d
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_526241
fld dword ptr [esi + 0C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_526265
loc_526241:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_52626b
fld dword ptr [esi + 0C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_52626b
loc_526265:
mov dword ptr [esi + 0C0h], edi
loc_52626b:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_b6ec28], eax
mov dword ptr [esp + 014h], 0
loc_52627d:
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 020h]
fld dword ptr [esi + 0BCh]
fadd dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_5262a4
fsub dword ptr ds:[_twoPi]
jmp short loc_5262c1
loc_5262a4:
fld dword ptr [esi + 0BCh]
fsub dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_5262c1
fadd dword ptr ds:[_twoPi]
loc_5262c1:
fld dword ptr ds:[fOne]
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_5262dc
fld dword ptr ds:[fOne]
jmp short loc_5262e2
loc_5262dc:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_5262e2:
fxch st(1)
fsub dword ptr [esi + 0BCh]
fdiv st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr ds:[unk_8cc5e0]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
cmp ebx, edi
mov ecx, dword ptr ds:[unk_8cc5e4]
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], ecx
jne near ptr loc_5264d0
mov edx, dword ptr ds:[unk_b6ec28]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 03E8h
cmp eax, edx
jb near ptr loc_5264d0
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
push eax
push edi
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
mov edx, dword ptr ds:[unk_b7cf28]
movsx ecx, ax
neg ecx
mov dword ptr [esp + 014h], ecx
push edx
push 1
fild dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
movsx eax, ax
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fsubr dword ptr [esp + 014h]
fcom dword ptr ds:[unk_858bf4]
fnstsw ax
test ah, 041h
jne short loc_526397
fstp st(0)
fld dword ptr ds:[unk_858bf4]
jmp short loc_5263ac
loc_526397:
fcom dword ptr ds:[unk_85f3c4]
fnstsw ax
test ah, 5
jp short loc_5263ac
fstp st(0)
fld dword ptr ds:[unk_85f3c4]
loc_5263ac:
fld st(0)
fabs
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fmul dword ptr ds:[unk_859b50]
fmulp st(1), st(0)
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr ds:[unk_8cc4a0]
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne short loc_5263f5
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858fcc]
jmp short loc_526410
loc_5263f5:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jp short loc_526414
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858fcc]
loc_526410:
fstp dword ptr [esp + 010h]
loc_526414:
fld dword ptr [esp + 014h]
fabs
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne near ptr loc_5264c6
mov eax, dword ptr [esp + 010h]
push ebp
lea ecx, [esp + 044h]
push ecx
lea edx, [esp + 03Ch]
push edx
push eax
mov ecx, esi
call near ptr sub_5132d0
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr sub_513220
test al, al
jne short loc_5264c6
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_52648a
fld dword ptr [esi + 0C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_5264ae
loc_52648a:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5264b4
fld dword ptr [esi + 0C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5264b4
loc_5264ae:
mov dword ptr [esi + 0C0h], edi
loc_5264b4:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_b6ec28], eax
mov dword ptr [esp + 014h], 0
loc_5264c6:
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 020h]
jmp short loc_5264d4
loc_5264d0:
fld dword ptr [esp + 020h]
loc_5264d4:
fcom dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_5264e7
fstp st(0)
fld dword ptr [esp + 018h]
jmp short loc_526502
loc_5264e7:
fld dword ptr [esp + 018h]
fchs
fstp dword ptr [esp + 020h]
fcom dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_526502
fstp st(0)
fld dword ptr [esp + 020h]
loc_526502:
fld dword ptr ds:[fOne]
lea eax, [esi + 0148h]
fsub dword ptr [esp + 01Ch]
push eax
lea ebp, [esi + 0190h]
push ebp
fmulp st(1), st(0)
fld dword ptr [esp + 024h]
lea edi, [esi + 019Ch]
fmul dword ptr [esi + 0C0h]
push edi
faddp st(1), st(0)
fst dword ptr [esi + 0C0h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 0BCh]
fst dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
push ecx
fstp dword ptr [esi + 0BCh]
mov ecx, esi
call near ptr sub_5132d0
cmp ebx, 015h
jne near ptr loc_526618
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub edx, dword ptr ds:[unk_b6ec24]
cmp edx, 01F4h
jbe near ptr loc_526618
push 0
push 1
push 1
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 044h]
push eax
lea ecx, [esp + 07Ch]
push ecx
lea eax, [esi + 0148h]
push edi
push eax
mov dword ptr [esp + 054h], 0
mov byte ptr ds:[unk_8ccb80], 5
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_5265c9
mov edx, dword ptr [esp + 058h]
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [edi], edx
mov dword ptr [edi + 4], eax
mov dword ptr [edi + 8], ecx
loc_5265c9:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edx, dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE]
jbe short loc_526618
cmp dword ptr ds:[_ZN10CGameLogic22nPrintFocusHelpCounterE], 6
jae short loc_526618
push 0
push 0
push 0
push offset aWrn2_2p
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 0EA60h
mov dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE], eax
mov eax, dword ptr ds:[_ZN10CGameLogic22nPrintFocusHelpCounterE]
add esp, 010h
inc eax
mov dword ptr ds:[_ZN10CGameLogic22nPrintFocusHelpCounterE], eax
loc_526618:
lea edi, [esi + 01B4h]
mov dword ptr [esp + 034h], 0
mov edx, dword ptr [esp + 034h]
mov ecx, edi
mov dword ptr [ecx], edx
mov dword ptr [esp + 038h], 0
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 03Ch], 03F800000h
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
push ebp
lea eax, [esp + 050h]
push edi
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 04Ch]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 044h]
push ebp
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, edi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esi + 0B4h], 0428C0000h
mov byte ptr [esi + 0Ah], 0
pop edi
pop esi
pop ebp
pop ebx
add esp, 074h
ret
loc_5266a9:
mov ecx, dword ptr ds:[unk_b7cf28]
mov eax, dword ptr [ecx + 046Ch]
test ah, 1
je short loc_5266fd
mov eax, dword ptr [ecx + 058Ch]
cmp eax, ebx
je short loc_5266fd
mov dword ptr [esi + 021Ch], eax
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_5266d6
lea eax, [ecx + 030h]
jmp short loc_5266d9
loc_5266d6:
add eax, 4
loc_5266d9:
push ebx
push ebx
push ebx
push ebx
push eax
mov ecx, esi
call near ptr _ZN4CCam20Process_FollowCar_SAERK7CVectorfffb
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov dword ptr [esi + 021Ch], ecx
mov byte ptr [esi + 0Ah], 0
pop edi
pop esi
pop ebp
pop ebx
add esp, 074h
ret
loc_5266fd:
mov dword ptr [esi + 021Ch], ecx
mov ecx, dword ptr ds:[unk_b7cf28]
mov eax, dword ptr [ecx + 014h]
cmp eax, ebx
je short loc_526715
add eax, 030h
jmp short loc_526718
loc_526715:
lea eax, [ecx + 4]
loc_526718:
push ebx
push ebx
push ebx
push ebx
push eax
mov ecx, esi
call near ptr _ZN4CCam20Process_FollowPed_SAERK7CVectorfffb
mov edx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov dword ptr [esi + 021Ch], edx
mov byte ptr [esi + 0Ah], 0
pop edi
pop esi
pop ebp
pop ebx
add esp, 074h
ret
loc_52673c:
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [ecx + 046Ch]
test ah, 1
je short loc_52678f
mov eax, dword ptr [ecx + 058Ch]
cmp eax, ebx
je short loc_52678f
mov dword ptr [esi + 021Ch], eax
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_526769
lea eax, [ecx + 030h]
jmp short loc_52676c
loc_526769:
add eax, 4
loc_52676c:
push ebx
push ebx
push ebx
push ebx
push eax
mov ecx, esi
call near ptr _ZN4CCam20Process_FollowCar_SAERK7CVectorfffb
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov dword ptr [esi + 021Ch], eax
mov byte ptr [esi + 0Ah], 0
pop edi
pop esi
pop ebp
pop ebx
add esp, 074h
ret
loc_52678f:
mov eax, dword ptr [ecx + 014h]
cmp eax, ebx
je short loc_52679b
add eax, 030h
jmp short loc_52679e
loc_52679b:
lea eax, [ecx + 4]
loc_52679e:
push ebx
push ebx
push ebx
push ebx
push eax
mov ecx, esi
call near ptr _ZN4CCam20Process_FollowPed_SAERK7CVectorfffb
pop edi
mov byte ptr [esi + 0Ah], 0
pop esi
pop ebp
pop ebx
add esp, 074h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
