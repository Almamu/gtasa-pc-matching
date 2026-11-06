.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern _ZN15CAEAudioUtility10AudioLog10Ef:near
extern _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f:near
extern _ZN15CAEAudioUtility22GetRandomNumberInRangeEff:near
extern _ZN16CAEAudioHardware17IsSoundBankLoadedEts:near
extern _ZN21CAEVehicleAudioEntity16GetAccelAndBrakeER14cVehicleParams:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_4fe420:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern sub_4f93c0:near
extern unk_858b8c:byte
extern unk_858bf4:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_859000:byte
extern unk_85a5c4:byte
extern unk_862d04:byte
extern unk_862d1c:byte
extern unk_862d28:byte
extern unk_862d38:byte
extern unk_862d40:byte
extern unk_862d48:byte
extern unk_8cbd98:byte
extern unk_8cbdf8:byte
extern unk_8cbdfc:byte
extern unk_8cbe18:byte
extern unk_8cbe40:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
public _ZN21CAEVehicleAudioEntity17ProcessPlayerHeliER14cVehicleParams
public loc_4fe493
public loc_4fe4ac
public loc_4fe4f4
public loc_4fe4fc
public loc_4fe54c
public loc_4fe55b
public loc_4fe55e
public loc_4fe602
public loc_4fe611
public loc_4fe626
public loc_4fe70e
public loc_4fe72b
public loc_4fe76c
public loc_4fe772
public loc_4fe791
public loc_4fe7bb
public loc_4fe7da
public loc_4fe7dc
public loc_4fe7f7
public loc_4fe806
public loc_4fe809
public loc_4fe85d
public loc_4fe89a
public loc_4fe8a9
public loc_4fe8b3
public loc_4fe921
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity17ProcessPlayerHeliER14cVehicleParams:
push -1
push offset _eh_handler_4fe420
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 080h
push esi
mov esi, ecx
mov dword ptr [esp + 07Ch], 0
mov dword ptr [esp + 080h], 0
xor eax, eax
mov ax, word ptr [esi + 0DEh]
push 028h
mov ecx, offset AEAudioHardware
mov dword ptr [esp + 090h], 0
mov dword ptr [esp + 8], 0
push eax
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je short loc_4fe493
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4fe4ac
loc_4fe493:
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 08Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_4fe921
loc_4fe4ac:
push ebx
mov ebx, dword ptr [esp + 098h]
mov eax, dword ptr [ebx + 010h]
fld dword ptr [eax + 084Ch]
push edi
fmul dword ptr ds:[unk_862d1c]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_4fe4f4
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_4fe4fc
mov dword ptr [esp + 010h], 0
jmp short loc_4fe4fc
loc_4fe4f4:
mov dword ptr [esp + 010h], 03F800000h
loc_4fe4fc:
mov edi, dword ptr [esp + 010h]
push offset unk_8cbe40
push 5
push edi
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 020h]
push offset unk_8cbe18
push 5
push edi
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 03Ch]
add esp, 018h
push ebx
mov ecx, esi
call near ptr _ZN21CAEVehicleAudioEntity16GetAccelAndBrakeER14cVehicleParams
push offset unk_b6f99c
lea ecx, [esp + 048h]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4fe54c
mov ecx, offset unk_b6f02c
loc_4fe54c:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4fe55b
lea eax, [edx + 030h]
jmp short loc_4fe55e
loc_4fe55b:
add eax, 4
loc_4fe55e:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
mov ecx, dword ptr [ebx + 010h]
mov eax, dword ptr [ecx + 014h]
fmul dword ptr [eax + 014h]
fld dword ptr [esp + 034h]
fmul dword ptr [eax + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fld dword ptr [eax + 024h]
fadd dword ptr [eax + 020h]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 028h]
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_4fe602
mov dword ptr [esp + 010h], 03F800000h
loc_4fe602:
cmp word ptr [ebx + 020h], 0
jle short loc_4fe611
mov dword ptr [esp + 0Ch], 03DCCCCCDh
loc_4fe611:
cmp word ptr [ebx + 022h], 0
jle short loc_4fe626
fld dword ptr [esp + 0Ch]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 0Ch]
loc_4fe626:
fld dword ptr ds:[unk_8cbd98]
fmul dword ptr [esp + 018h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov edi, dword ptr [esp + 01Ch]
push edi
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 028h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov ecx, dword ptr [ebx + 010h]
add esp, 0Ch
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858cc4]
fadd dword ptr ds:[fOne]
fld dword ptr [esp + 0Ch]
fadd dword ptr ds:[fOne]
fmulp st(1), st(0)
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d28]
fnstsw ax
test ah, 5
jp short loc_4fe70e
mov edx, dword ptr ds:[unk_8cbdfc]
fld dword ptr ds:[unk_8cbdfc]
fmul dword ptr ds:[fMinusOne]
push edx
push ecx
fstp dword ptr [esp]
call near ptr _ZN15CAEAudioUtility22GetRandomNumberInRangeEff
fadd dword ptr ds:[unk_8cbdf8]
add esp, 8
fmul dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
loc_4fe70e:
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4fe72b
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], eax
loc_4fe72b:
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esp + 010h]
fnstsw ax
fcomp qword ptr ds:[unk_862d48]
test ah, 1
fnstsw ax
jne short loc_4fe791
test ah, 5
jp short loc_4fe772
fld dword ptr [esi + 022Ch]
fadd qword ptr ds:[unk_862d40]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_4fe76c
fstp st(0)
fld dword ptr [esp + 0Ch]
loc_4fe76c:
fstp dword ptr [esp + 0Ch]
jmp short loc_4fe7dc
loc_4fe772:
fld dword ptr [esi + 022Ch]
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4fe7da
fstp dword ptr [esp + 0Ch]
jmp short loc_4fe7dc
loc_4fe791:
test ah, 5
jp short loc_4fe7bb
fld dword ptr [esi + 022Ch]
fsub qword ptr ds:[unk_862d40]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4fe76c
fstp st(0)
fld dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
jmp short loc_4fe7dc
loc_4fe7bb:
fld dword ptr [esi + 022Ch]
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
je short loc_4fe7da
fstp dword ptr [esp + 0Ch]
jmp short loc_4fe7dc
loc_4fe7da:
fstp st(0)
loc_4fe7dc:
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], ecx
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4fe7f7
mov edx, offset unk_b6f02c
loc_4fe7f7:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4fe806
lea eax, [ecx + 030h]
jmp short loc_4fe809
loc_4fe806:
add eax, 4
loc_4fe809:
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax]
fsub dword ptr [edx]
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
fsqrt
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858bf4]
fnstsw ax
test ah, 5
jp short loc_4fe89a
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 5
jp short loc_4fe85d
mov dword ptr [esp + 014h], 0C2C80000h
jmp short loc_4fe8b3
loc_4fe85d:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_862d38]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
push edi
fstp dword ptr [esp + 02Ch]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 024h]
jmp short loc_4fe8a9
loc_4fe89a:
push edi
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
loc_4fe8a9:
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 014h]
loc_4fe8b3:
mov edi, dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 028h]
push edi
push eax
push 0
push 028h
push 2
mov ecx, esi
call near ptr sub_4f93c0
mov ecx, dword ptr [esp + 01Ch]
push edi
push ecx
push 1
push 028h
push 4
mov ecx, esi
call near ptr sub_4f93c0
mov edx, dword ptr [esp + 018h]
push 03F800000h
push edx
push 3
push 028h
push 3
mov ecx, esi
call near ptr sub_4f93c0
mov eax, dword ptr [esp + 014h]
push 03F800000h
push eax
push 3
push 013h
push 1
mov ecx, esi
call near ptr sub_4f93c0
lea ecx, [esp + 044h]
mov dword ptr [esp + 094h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
pop ebx
loc_4fe921:
mov ecx, dword ptr [esp + 084h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 08Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
