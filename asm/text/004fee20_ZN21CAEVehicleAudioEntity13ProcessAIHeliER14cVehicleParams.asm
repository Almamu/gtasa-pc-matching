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
extern _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather14UnderWaternessE:byte
extern _eh_handler_4fee20:near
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
extern unk_8cbda0:byte
extern unk_8cbdf8:byte
extern unk_8cbdfc:byte
extern unk_8cbe18:byte
extern unk_8cbe40:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
public _ZN21CAEVehicleAudioEntity13ProcessAIHeliER14cVehicleParams
public loc_4fee72
public loc_4fee87
public loc_4feea0
public loc_4feee8
public loc_4feef0
public loc_4fef38
public loc_4fef47
public loc_4fef4a
public loc_4ff0ab
public loc_4ff0c8
public loc_4ff0f8
public loc_4ff111
public loc_4ff113
public loc_4ff12e
public loc_4ff13d
public loc_4ff140
public loc_4ff194
public loc_4ff1d1
public loc_4ff1e0
public loc_4ff1ea
public loc_4ff200
public loc_4ff20e
public loc_4ff23d
public loc_4ff295
public loc_4ff2e0
public loc_4ff2e4
public loc_4ff303
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity13ProcessAIHeliER14cVehicleParams:
push -1
push offset _eh_handler_4fee20
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 07Ch
push esi
mov esi, ecx
mov dword ptr [esp + 078h], 0
mov dword ptr [esp + 07Ch], 0
cmp word ptr [esi + 0DEh], 0Ch
mov dword ptr [esp + 088h], 0
jne short loc_4fee72
push 012h
push 0Dh
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je short loc_4fee87
loc_4fee72:
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4feea0
loc_4fee87:
lea ecx, [esp + 038h]
mov dword ptr [esp + 088h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_4ff303
loc_4feea0:
push ebx
push edi
mov edi, dword ptr [esp + 098h]
mov eax, dword ptr [edi + 010h]
fld dword ptr [eax + 084Ch]
fmul dword ptr ds:[unk_862d1c]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_4feee8
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_4feef0
mov dword ptr [esp + 010h], 0
jmp short loc_4feef0
loc_4feee8:
mov dword ptr [esp + 010h], 03F800000h
loc_4feef0:
mov ebx, dword ptr [esp + 010h]
push offset unk_8cbe40
push 5
push ebx
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 01Ch]
push offset unk_8cbe18
push 5
push ebx
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 034h]
add esp, 018h
push offset unk_b6f99c
lea ecx, [esp + 044h]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4fef38
mov ecx, offset unk_b6f02c
loc_4fef38:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4fef47
lea eax, [edx + 030h]
jmp short loc_4fef4a
loc_4fef47:
add eax, 4
loc_4fef4a:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
lea ecx, [esp + 028h]
mov dword ptr [esp + 030h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [edi + 010h]
mov eax, dword ptr [eax + 014h]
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
fstp dword ptr [esp + 018h]
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 0Ch]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov ebx, dword ptr [esp + 018h]
push ebx
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 020h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 0Ch
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858cc4]
fadd dword ptr ds:[fOne]
mov eax, dword ptr [edi + 010h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 04C0h]
fcomp dword ptr ds:[unk_862d28]
fnstsw ax
test ah, 5
jp short loc_4ff0ab
mov ecx, dword ptr ds:[unk_8cbdfc]
fld dword ptr ds:[unk_8cbdfc]
fmul dword ptr ds:[fMinusOne]
push ecx
push ecx
fstp dword ptr [esp]
call near ptr _ZN15CAEAudioUtility22GetRandomNumberInRangeEff
fadd dword ptr ds:[unk_8cbdf8]
add esp, 8
fmul dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
loc_4ff0ab:
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4ff0c8
mov edx, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], edx
loc_4ff0c8:
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esi + 022Ch]
fnstsw ax
test ah, 1
jne short loc_4ff0f8
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4ff111
fstp dword ptr [esp + 0Ch]
jmp short loc_4ff113
loc_4ff0f8:
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
je short loc_4ff111
fstp dword ptr [esp + 0Ch]
jmp short loc_4ff113
loc_4ff111:
fstp st(0)
loc_4ff113:
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], eax
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4ff12e
mov edx, offset unk_b6f02c
loc_4ff12e:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4ff13d
lea eax, [ecx + 030h]
jmp short loc_4ff140
loc_4ff13d:
add eax, 4
loc_4ff140:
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
jp short loc_4ff1d1
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 5
jp short loc_4ff194
mov dword ptr [esp + 010h], 0C2C80000h
jmp short loc_4ff1ea
loc_4ff194:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_862d38]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
push ebx
fstp dword ptr [esp + 024h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 01Ch]
jmp short loc_4ff1e0
loc_4ff1d1:
push ebx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
loc_4ff1e0:
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 010h]
loc_4ff1ea:
fld dword ptr ds:[_ZN8CWeather14UnderWaternessE]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 1
jne short loc_4ff23d
xor edi, edi
nop
loc_4ff200:
cmp di, 1
je short loc_4ff20e
push edi
mov ecx, esi
call near ptr _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs
loc_4ff20e:
inc edi
cmp di, 0Ch
jl short loc_4ff200
push ebx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
push 03F800000h
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
push edx
jmp near ptr loc_4ff2e0
loc_4ff23d:
cmp word ptr [esi + 0DEh], 0Ch
jne short loc_4ff295
push ebx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov eax, dword ptr [esp + 010h]
add esp, 4
fadd dword ptr ds:[unk_859000]
fld dword ptr ds:[unk_8cbda0]
push eax
push ecx
fadd st(0), st(1)
mov ecx, esi
fstp dword ptr [esp]
push 1
push 012h
push 2
fstp st(0)
call near ptr sub_4f93c0
fld dword ptr ds:[unk_8cbda0]
fadd dword ptr [esp + 010h]
push 03F800000h
push ecx
fstp dword ptr [esp]
push 0
push 012h
jmp short loc_4ff2e4
loc_4ff295:
mov edi, dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 020h]
push edi
push ecx
push 5
push 013h
push 2
mov ecx, esi
call near ptr sub_4f93c0
mov edx, dword ptr [esp + 014h]
push edi
push edx
push 012h
push 013h
push 4
mov ecx, esi
call near ptr sub_4f93c0
mov eax, dword ptr [esp + 024h]
push 03F800000h
push eax
push 017h
push 013h
push 3
mov ecx, esi
call near ptr sub_4f93c0
mov ecx, dword ptr [esp + 010h]
push 03F800000h
push ecx
loc_4ff2e0:
push 3
push 013h
loc_4ff2e4:
mov ecx, esi
push 1
call near ptr sub_4f93c0
lea ecx, [esp + 040h]
mov dword ptr [esp + 090h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
pop ebx
loc_4ff303:
mov ecx, dword ptr [esp + 080h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 088h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
