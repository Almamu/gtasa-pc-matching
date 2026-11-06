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
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_4fe940:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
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
public _ZN21CAEVehicleAudioEntity16ProcessDummyHeliER14cVehicleParams
public loc_4fe9a5
public loc_4fe9be
public loc_4fea06
public loc_4fea0e
public loc_4fea56
public loc_4fea65
public loc_4fea68
public loc_4feb0c
public loc_4febe8
public loc_4fec05
public loc_4fec46
public loc_4fec4c
public loc_4fec6b
public loc_4fec95
public loc_4fecb4
public loc_4fecb6
public loc_4fecd1
public loc_4fece0
public loc_4fece3
public loc_4fed37
public loc_4fed74
public loc_4fed83
public loc_4fed8d
public loc_4fedfb
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity16ProcessDummyHeliER14cVehicleParams:
push -1
push offset _eh_handler_4fe940
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 07Ch
push esi
mov esi, ecx
mov dword ptr [esp + 078h], 0
mov dword ptr [esp + 07Ch], 0
xor eax, eax
mov ax, word ptr [esi + 0DEh]
push 028h
mov ecx, offset AEAudioHardware
mov dword ptr [esp + 08Ch], 0
push eax
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je short loc_4fe9a5
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4fe9be
loc_4fe9a5:
lea ecx, [esp + 038h]
mov dword ptr [esp + 088h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_4fedfb
loc_4fe9be:
push ebx
mov ebx, dword ptr [esp + 094h]
mov eax, dword ptr [ebx + 010h]
fld dword ptr [eax + 084Ch]
push edi
fmul dword ptr ds:[unk_862d1c]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_4fea06
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_4fea0e
mov dword ptr [esp + 010h], 0
jmp short loc_4fea0e
loc_4fea06:
mov dword ptr [esp + 010h], 03F800000h
loc_4fea0e:
mov edi, dword ptr [esp + 010h]
push offset unk_8cbe40
push 5
push edi
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 018h]
push offset unk_8cbe18
push 5
push edi
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 038h]
add esp, 018h
push offset unk_b6f99c
lea ecx, [esp + 044h]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4fea56
mov ecx, offset unk_b6f02c
loc_4fea56:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4fea65
lea eax, [edx + 030h]
jmp short loc_4fea68
loc_4fea65:
add eax, 4
loc_4fea68:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 028h], ecx
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
lea ecx, [esp + 028h]
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [ebx + 010h]
mov eax, dword ptr [ecx + 014h]
fmul dword ptr [eax + 014h]
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fld dword ptr [eax + 024h]
fadd dword ptr [eax + 020h]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 028h]
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 01Ch]
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_4feb0c
mov dword ptr [esp + 010h], 03F800000h
loc_4feb0c:
fld dword ptr ds:[unk_8cbd98]
fmul dword ptr [esp + 014h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 0Ch]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
push eax
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov edi, dword ptr [esp + 014h]
push edi
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 024h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov ecx, dword ptr [ebx + 010h]
add esp, 0Ch
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858cc4]
fadd dword ptr ds:[fOne]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d28]
fnstsw ax
test ah, 5
jp short loc_4febe8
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
loc_4febe8:
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4fec05
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], eax
loc_4fec05:
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esp + 010h]
fnstsw ax
fcomp qword ptr ds:[unk_862d48]
test ah, 1
fnstsw ax
jne short loc_4fec6b
test ah, 5
jp short loc_4fec4c
fld dword ptr [esi + 022Ch]
fadd qword ptr ds:[unk_862d40]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_4fec46
fstp st(0)
fld dword ptr [esp + 0Ch]
loc_4fec46:
fstp dword ptr [esp + 0Ch]
jmp short loc_4fecb6
loc_4fec4c:
fld dword ptr [esi + 022Ch]
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4fecb4
fstp dword ptr [esp + 0Ch]
jmp short loc_4fecb6
loc_4fec6b:
test ah, 5
jp short loc_4fec95
fld dword ptr [esi + 022Ch]
fsub qword ptr ds:[unk_862d40]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4fec46
fstp st(0)
fld dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
jmp short loc_4fecb6
loc_4fec95:
fld dword ptr [esi + 022Ch]
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
je short loc_4fecb4
fstp dword ptr [esp + 0Ch]
jmp short loc_4fecb6
loc_4fecb4:
fstp st(0)
loc_4fecb6:
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], ecx
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4fecd1
mov edx, offset unk_b6f02c
loc_4fecd1:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4fece0
lea eax, [ecx + 030h]
jmp short loc_4fece3
loc_4fece0:
add eax, 4
loc_4fece3:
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
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858bf4]
fnstsw ax
test ah, 5
jp short loc_4fed74
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 5
jp short loc_4fed37
mov dword ptr [esp + 010h], 0C2C80000h
jmp short loc_4fed8d
loc_4fed37:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_862d38]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
push edi
fstp dword ptr [esp + 028h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 020h]
jmp short loc_4fed83
loc_4fed74:
push edi
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
loc_4fed83:
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 010h]
loc_4fed8d:
mov edi, dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 024h]
push edi
push eax
push 0
push 028h
push 2
mov ecx, esi
call near ptr sub_4f93c0
mov ecx, dword ptr [esp + 018h]
push edi
push ecx
push 1
push 028h
push 4
mov ecx, esi
call near ptr sub_4f93c0
mov edx, dword ptr [esp + 014h]
push 03F800000h
push edx
push 3
push 028h
push 3
mov ecx, esi
call near ptr sub_4f93c0
mov eax, dword ptr [esp + 010h]
push 03F800000h
push eax
push 3
push 013h
push 1
mov ecx, esi
call near ptr sub_4f93c0
lea ecx, [esp + 040h]
mov dword ptr [esp + 090h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
pop ebx
loc_4fedfb:
mov ecx, dword ptr [esp + 080h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 088h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
