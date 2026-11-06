.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern _ZN15CAEAudioUtility10AudioLog10Ef:near
extern _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f:near
extern _ZN15CAEAudioUtility18ResolveProbabilityEf:near
extern _ZN15CAEAudioUtility22GetRandomNumberInRangeEii:near
extern _ZN16CAEAudioHardware17IsSoundBankLoadedEts:near
extern _ZN21CAEVehicleAudioEntity16GetAccelAndBrakeER14cVehicleParams:near
extern _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_4fd290:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern sub_4f93c0:near
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858bf4:byte
extern unk_858fcc:byte
extern unk_859000:byte
extern unk_859f80:byte
extern unk_85a5c4:byte
extern unk_862d04:byte
extern unk_862d10:byte
extern unk_862d18:byte
extern unk_862d20:byte
extern unk_862d24:byte
extern unk_862d28:byte
extern unk_862d38:byte
extern unk_8cbd98:byte
extern unk_8cbda4:byte
extern unk_8cbda8:byte
extern unk_8cbdac:byte
extern unk_8cbdb0:byte
extern unk_8cbdb4:byte
extern unk_8cbdb8:byte
extern unk_8cbdbc:byte
extern unk_8cbdc0:byte
extern unk_8cbdc4:byte
extern unk_8cbdc8:byte
extern unk_8cbdcc:byte
extern unk_8cbdd0:byte
extern unk_8cbdd4:byte
extern unk_8cbdd8:byte
extern unk_8cbddc:byte
extern unk_8cbde0:byte
extern unk_8cbde4:byte
extern unk_8cbde8:byte
extern unk_8cbdec:byte
extern unk_8cbdf0:byte
extern unk_8cbdf4:byte
extern unk_8cbe00:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
public _ZN21CAEVehicleAudioEntity17ProcessPlayerPropER14cVehicleParams
public loc_4fd2f9
public loc_4fd312
public loc_4fd330
public loc_4fd344
public loc_4fd380
public loc_4fd388
public loc_4fd3c7
public loc_4fd3d6
public loc_4fd3d9
public loc_4fd47b
public loc_4fd499
public loc_4fd4ad
public loc_4fd53f
public loc_4fd54e
public loc_4fd551
public loc_4fd5a5
public loc_4fd5e2
public loc_4fd5f1
public loc_4fd5fb
public loc_4fd60f
public loc_4fd644
public loc_4fd667
public loc_4fd68f
public loc_4fd6b8
public loc_4fd6da
public loc_4fd6e2
public loc_4fd72d
public loc_4fd73c
public loc_4fd76b
public loc_4fd778
public loc_4fd788
public loc_4fd7ab
public loc_4fd7b3
public loc_4fd7f8
public loc_4fd822
public loc_4fd828
public loc_4fd83b
public loc_4fd83d
public loc_4fd8b9
public loc_4fd8cf
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity17ProcessPlayerPropER14cVehicleParams:
push -1
push offset _eh_handler_4fd290
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 084h
push ebp
xor ebp, ebp
push esi
mov esi, ecx
mov dword ptr [esp + 084h], ebp
mov dword ptr [esp + 088h], ebp
xor eax, eax
mov ax, word ptr [esi + 0DEh]
push 028h
mov ecx, offset AEAudioHardware
mov dword ptr [esp + 098h], ebp
mov dword ptr [esp + 01Ch], ebp
push eax
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je short loc_4fd2f9
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4fd312
loc_4fd2f9:
lea ecx, [esp + 044h]
mov dword ptr [esp + 094h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_4fd8cf
loc_4fd312:
push ebx
push edi
mov edi, dword ptr [esp + 0A4h]
mov ebx, dword ptr [edi + 010h]
test byte ptr [ebx + 0428h], 010h
jne short loc_4fd344
xor edi, edi
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_4fd330:
push edi
mov ecx, esi
call near ptr _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs
inc edi
cmp di, 0Ch
jl short loc_4fd330
jmp near ptr loc_4fd8b9
loc_4fd344:
fld dword ptr [ebx + 09C4h]
fmul dword ptr ds:[unk_862d18]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_4fd380
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_4fd388
mov dword ptr [esp + 010h], 0
jmp short loc_4fd388
loc_4fd380:
mov dword ptr [esp + 010h], 03F800000h
loc_4fd388:
mov ecx, dword ptr [esp + 010h]
push offset unk_8cbe00
push 3
push ecx
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 01Ch]
add esp, 0Ch
push edi
mov ecx, esi
call near ptr _ZN21CAEVehicleAudioEntity16GetAccelAndBrakeER14cVehicleParams
push offset unk_b6f99c
lea ecx, [esp + 050h]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebp
lea ecx, [eax + 030h]
jne short loc_4fd3c7
mov ecx, offset unk_b6f02c
loc_4fd3c7:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
cmp edx, ebp
je short loc_4fd3d6
lea eax, [edx + 030h]
jmp short loc_4fd3d9
loc_4fd3d6:
add eax, 4
loc_4fd3d9:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], edx
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
mov edx, dword ptr [edi + 010h]
mov eax, dword ptr [edx + 014h]
fmul dword ptr [eax + 014h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fld dword ptr [eax + 014h]
fadd dword ptr [eax + 010h]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 018h]
fmul qword ptr ds:[unk_862d10]
fstp dword ptr [esp + 030h]
fld dword ptr [eax + 4]
fadd dword ptr [eax]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 8]
fst dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4fd47b
fld dword ptr [esp + 01Ch]
fmul qword ptr ds:[unk_862d10]
fstp dword ptr [esp + 01Ch]
loc_4fd47b:
cmp word ptr [edi + 020h], bp
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 014h]
jle short loc_4fd499
mov dword ptr [esp + 020h], 03DCCCCCDh
loc_4fd499:
cmp word ptr [edi + 022h], bp
jle short loc_4fd4ad
fld dword ptr [esp + 020h]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 020h]
loc_4fd4ad:
fld dword ptr ds:[unk_8cbd98]
fmul dword ptr [esp + 014h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
push eax
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov ebp, dword ptr [esp + 018h]
push ebp
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 044h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov eax, dword ptr ds:[unk_b6f03c]
add esp, 0Ch
test eax, eax
fadd dword ptr ds:[unk_859000]
lea edx, [eax + 030h]
fstp dword ptr [esp + 048h]
jne short loc_4fd53f
mov edx, offset unk_b6f02c
loc_4fd53f:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4fd54e
lea eax, [ecx + 030h]
jmp short loc_4fd551
loc_4fd54e:
add eax, 4
loc_4fd551:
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
jp short loc_4fd5e2
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 5
jp short loc_4fd5a5
mov dword ptr [esp + 014h], 0C2C80000h
jmp short loc_4fd5fb
loc_4fd5a5:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_862d38]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
push ebp
fstp dword ptr [esp + 01Ch]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 014h]
jmp short loc_4fd5f1
loc_4fd5e2:
push ebp
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
loc_4fd5f1:
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 014h]
loc_4fd5fb:
cmp word ptr [esi + 07Ch], 0
je short loc_4fd60f
mov ax, word ptr ds:[unk_8cbdc4]
mov word ptr [esi + 0B4h], ax
loc_4fd60f:
cmp word ptr [esi + 0B4h], 0
mov dword ptr [esp + 010h], 03F800000h
jle short loc_4fd644
mov al, byte ptr [ebx + 0960h]
test al, al
jne short loc_4fd644
mov ecx, dword ptr ds:[unk_8cbdd0]
mov edx, dword ptr ds:[unk_8cbdd4]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 018h], edx
jmp near ptr loc_4fd6e2
loc_4fd644:
mov ecx, dword ptr [edi + 010h]
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_859f80]
fnstsw ax
test ah, 5
jp short loc_4fd667
mov eax, dword ptr ds:[unk_8cbdd8]
mov ecx, dword ptr ds:[unk_8cbddc]
jmp short loc_4fd6da
loc_4fd667:
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d28]
fnstsw ax
test ah, 5
jp short loc_4fd68f
mov edx, dword ptr ds:[unk_8cbde0]
mov eax, dword ptr ds:[unk_8cbde4]
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 018h], eax
jmp short loc_4fd6e2
loc_4fd68f:
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d24]
fnstsw ax
test ah, 5
jp short loc_4fd6b8
mov ecx, dword ptr ds:[unk_8cbde8]
mov edx, dword ptr ds:[unk_8cbdec]
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 018h], edx
jmp short loc_4fd6e2
loc_4fd6b8:
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d20]
fnstsw ax
test ah, 5
jp near ptr loc_4fd7ab
mov eax, dword ptr ds:[unk_8cbdf0]
mov ecx, dword ptr ds:[unk_8cbdf4]
loc_4fd6da:
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 018h], ecx
loc_4fd6e2:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edx, dword ptr [esi + 0B8h]
jbe near ptr loc_4fd788
mov al, byte ptr [esi + 0BCh]
test al, al
je short loc_4fd73c
mov eax, dword ptr ds:[unk_8cbdc8]
push eax
mov byte ptr [esi + 0BCh], 0
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 4
test al, al
je short loc_4fd72d
mov ecx, dword ptr ds:[unk_8cbda8]
mov edx, dword ptr ds:[unk_8cbda4]
push ecx
push edx
jmp short loc_4fd778
loc_4fd72d:
mov eax, dword ptr ds:[unk_8cbdb0]
mov ecx, dword ptr ds:[unk_8cbdac]
push eax
push ecx
jmp short loc_4fd778
loc_4fd73c:
mov edx, dword ptr ds:[unk_8cbdcc]
push edx
mov byte ptr [esi + 0BCh], 1
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 4
test al, al
je short loc_4fd76b
mov eax, dword ptr ds:[unk_8cbdb8]
mov ecx, dword ptr ds:[unk_8cbdb4]
push eax
push ecx
jmp short loc_4fd778
loc_4fd76b:
mov edx, dword ptr ds:[unk_8cbdc0]
mov eax, dword ptr ds:[unk_8cbdbc]
push edx
push eax
loc_4fd778:
call near ptr _ZN15CAEAudioUtility22GetRandomNumberInRangeEii
add esp, 8
add eax, edi
mov dword ptr [esi + 0B8h], eax
loc_4fd788:
movsx eax, word ptr [esi + 0B4h]
dec eax
xor ecx, ecx
test eax, eax
setl cl
dec ecx
and eax, ecx
mov word ptr [esi + 0B4h], ax
mov al, byte ptr [esi + 0BCh]
test al, al
jne short loc_4fd7b3
loc_4fd7ab:
mov dword ptr [esp + 018h], 0
loc_4fd7b3:
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858fcc]
faddp st(1), st(0)
fadd dword ptr [esp + 020h]
fadd dword ptr ds:[fOne]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4fd7f8
mov edx, dword ptr [esp + 010h]
mov dword ptr [esi + 022Ch], edx
loc_4fd7f8:
fld dword ptr [esp + 010h]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esi + 022Ch]
fnstsw ax
test ah, 1
jne short loc_4fd828
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 010h]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4fd83b
loc_4fd822:
fstp dword ptr [esp + 010h]
jmp short loc_4fd83d
loc_4fd828:
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 010h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4fd822
loc_4fd83b:
fstp st(0)
loc_4fd83d:
mov eax, dword ptr [esp + 010h]
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 034h]
mov edi, eax
push edi
push ecx
fstp dword ptr [esp]
push 0
push 028h
push 2
mov ecx, esi
mov dword ptr [esi + 022Ch], eax
call near ptr sub_4f93c0
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 038h]
push edi
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 1
push 028h
push 4
call near ptr sub_4f93c0
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 048h]
push 03F800000h
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 011h
push 013h
push 3
call near ptr sub_4f93c0
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 014h]
push 03F800000h
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 010h
push 013h
push 1
call near ptr sub_4f93c0
loc_4fd8b9:
lea ecx, [esp + 04Ch]
mov dword ptr [esp + 09Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
pop ebx
loc_4fd8cf:
mov ecx, dword ptr [esp + 08Ch]
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 090h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
