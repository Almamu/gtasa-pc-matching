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
extern _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _eh_handler_4fd8f0:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern sniperZoomValue:byte
extern sub_4f93c0:near
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858bf4:byte
extern unk_858c24:byte
extern unk_858cb0:byte
extern unk_858fcc:byte
extern unk_859000:byte
extern unk_859a3c:byte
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
public _ZN21CAEVehicleAudioEntity16ProcessDummyPropER14cVehicleParams
public loc_4fd959
public loc_4fd972
public loc_4fd9a0
public loc_4fd9b4
public loc_4fd9f6
public loc_4fda2f
public loc_4fda37
public loc_4fda4b
public loc_4fda57
public loc_4fda87
public loc_4fda8f
public loc_4fdac6
public loc_4fdad5
public loc_4fdad8
public loc_4fdb81
public loc_4fdba0
public loc_4fdbb5
public loc_4fdc47
public loc_4fdc56
public loc_4fdc59
public loc_4fdcad
public loc_4fdcea
public loc_4fdcf9
public loc_4fdd03
public loc_4fdd18
public loc_4fdd43
public loc_4fdd6b
public loc_4fdd94
public loc_4fddb6
public loc_4fddbe
public loc_4fde09
public loc_4fde18
public loc_4fde47
public loc_4fde54
public loc_4fde64
public loc_4fde87
public loc_4fde8f
public loc_4fded4
public loc_4fdefe
public loc_4fdf04
public loc_4fdf17
public loc_4fdf19
public loc_4fdf95
public loc_4fdfab
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity16ProcessDummyPropER14cVehicleParams:
push -1
push offset _eh_handler_4fd8f0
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
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
mov dword ptr [esp + 09Ch], ebp
mov dword ptr [esp + 020h], ebp
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je short loc_4fd959
xor eax, eax
mov ax, word ptr [esi + 0DEh]
push 028h
mov ecx, offset AEAudioHardware
push eax
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4fd972
loc_4fd959:
lea ecx, [esp + 044h]
mov dword ptr [esp + 094h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_4fdfab
loc_4fd972:
mov ecx, dword ptr [esp + 09Ch]
push ebx
push edi
mov edi, dword ptr [ecx + 010h]
mov cl, byte ptr [edi + 0424h]
mov al, byte ptr [edi + 0428h]
test cl, cl
setge bl
test al, 010h
jne short loc_4fd9b4
test bl, bl
jne short loc_4fd9b4
xor edi, edi
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_4fd9a0:
push edi
mov ecx, esi
call near ptr _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs
inc edi
cmp di, 0Ch
jl short loc_4fd9a0
jmp near ptr loc_4fdf95
loc_4fd9b4:
fld dword ptr [edi + 049Ch]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
mov edx, dword ptr [esp + 0A4h]
mov bp, ax
mov word ptr [edx + 020h], bp
fld dword ptr [edi + 04A0h]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
cmp bp, ax
mov ecx, dword ptr [esp + 0A4h]
mov word ptr [ecx + 022h], ax
jle short loc_4fd9f6
mov eax, ebp
loc_4fd9f6:
movsx edx, ax
mov dword ptr [esp + 018h], edx
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_859a3c]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4fda2f
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4fda37
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_4fda37
loc_4fda2f:
fstp st(0)
fld dword ptr ds:[fOne]
loc_4fda37:
test bl, bl
jne short loc_4fda4b
fstp st(0)
fld dword ptr [edi + 09C4h]
fmul dword ptr ds:[unk_862d18]
jmp short loc_4fda57
loc_4fda4b:
fmul dword ptr ds:[unk_858c24]
fadd dword ptr ds:[unk_858cb0]
loc_4fda57:
fstp dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_4fda87
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_4fda8f
mov dword ptr [esp + 010h], 0
jmp short loc_4fda8f
loc_4fda87:
mov dword ptr [esp + 010h], 03F800000h
loc_4fda8f:
mov eax, dword ptr [esp + 010h]
push offset unk_8cbe00
push 3
push eax
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 01Ch]
add esp, 0Ch
push offset unk_b6f99c
lea ecx, [esp + 050h]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4fdac6
mov ecx, offset unk_b6f02c
loc_4fdac6:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4fdad5
lea eax, [edx + 030h]
jmp short loc_4fdad8
loc_4fdad5:
add eax, 4
loc_4fdad8:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 044h]
mov eax, dword ptr [esp + 044h]
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
mov edi, dword ptr [esp + 0A4h]
mov ecx, dword ptr [edi + 010h]
mov eax, dword ptr [ecx + 014h]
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
jp short loc_4fdb81
fld dword ptr [esp + 01Ch]
fmul qword ptr ds:[unk_862d10]
fstp dword ptr [esp + 01Ch]
loc_4fdb81:
cmp word ptr [edi + 020h], 0
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jle short loc_4fdba0
mov dword ptr [esp + 020h], 03DCCCCCDh
loc_4fdba0:
cmp word ptr [edi + 022h], 0
jle short loc_4fdbb5
fld dword ptr [esp + 020h]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 020h]
loc_4fdbb5:
fld dword ptr ds:[unk_8cbd98]
fmul dword ptr [esp + 018h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
push eax
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov ebx, dword ptr [esp + 018h]
push ebx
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
jne short loc_4fdc47
mov edx, offset unk_b6f02c
loc_4fdc47:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4fdc56
lea eax, [ecx + 030h]
jmp short loc_4fdc59
loc_4fdc56:
add eax, 4
loc_4fdc59:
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
jp short loc_4fdcea
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 5
jp short loc_4fdcad
mov dword ptr [esp + 018h], 0C2C80000h
jmp short loc_4fdd03
loc_4fdcad:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_862d38]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
push ebx
fstp dword ptr [esp + 020h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 018h]
jmp short loc_4fdcf9
loc_4fdcea:
push ebx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
loc_4fdcf9:
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 018h]
loc_4fdd03:
cmp word ptr [esi + 07Ch], 0
je short loc_4fdd18
mov dx, word ptr ds:[unk_8cbdc4]
mov word ptr [esi + 0B4h], dx
loc_4fdd18:
mov ecx, dword ptr [edi + 010h]
fld dword ptr [ecx + 04C0h]
mov dword ptr [esp + 014h], 03F800000h
fcomp dword ptr ds:[unk_859f80]
fnstsw ax
test ah, 5
jp short loc_4fdd43
mov eax, dword ptr ds:[unk_8cbdd8]
mov ecx, dword ptr ds:[unk_8cbddc]
jmp short loc_4fddb6
loc_4fdd43:
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d28]
fnstsw ax
test ah, 5
jp short loc_4fdd6b
mov edx, dword ptr ds:[unk_8cbde0]
mov eax, dword ptr ds:[unk_8cbde4]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 010h], eax
jmp short loc_4fddbe
loc_4fdd6b:
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d24]
fnstsw ax
test ah, 5
jp short loc_4fdd94
mov ecx, dword ptr ds:[unk_8cbde8]
mov edx, dword ptr ds:[unk_8cbdec]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 010h], edx
jmp short loc_4fddbe
loc_4fdd94:
fld dword ptr [ecx + 04C0h]
fcomp dword ptr ds:[unk_862d20]
fnstsw ax
test ah, 5
jp near ptr loc_4fde87
mov eax, dword ptr ds:[unk_8cbdf0]
mov ecx, dword ptr ds:[unk_8cbdf4]
loc_4fddb6:
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 010h], ecx
loc_4fddbe:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edx, dword ptr [esi + 0B8h]
jbe near ptr loc_4fde64
mov al, byte ptr [esi + 0BCh]
test al, al
je short loc_4fde18
mov eax, dword ptr ds:[unk_8cbdc8]
push eax
mov byte ptr [esi + 0BCh], 0
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 4
test al, al
je short loc_4fde09
mov ecx, dword ptr ds:[unk_8cbda8]
mov edx, dword ptr ds:[unk_8cbda4]
push ecx
push edx
jmp short loc_4fde54
loc_4fde09:
mov eax, dword ptr ds:[unk_8cbdb0]
mov ecx, dword ptr ds:[unk_8cbdac]
push eax
push ecx
jmp short loc_4fde54
loc_4fde18:
mov edx, dword ptr ds:[unk_8cbdcc]
push edx
mov byte ptr [esi + 0BCh], 1
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 4
test al, al
je short loc_4fde47
mov eax, dword ptr ds:[unk_8cbdb8]
mov ecx, dword ptr ds:[unk_8cbdb4]
push eax
push ecx
jmp short loc_4fde54
loc_4fde47:
mov edx, dword ptr ds:[unk_8cbdc0]
mov eax, dword ptr ds:[unk_8cbdbc]
push edx
push eax
loc_4fde54:
call near ptr _ZN15CAEAudioUtility22GetRandomNumberInRangeEii
add esp, 8
add eax, edi
mov dword ptr [esi + 0B8h], eax
loc_4fde64:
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
jne short loc_4fde8f
loc_4fde87:
mov dword ptr [esp + 010h], 0
loc_4fde8f:
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858fcc]
faddp st(1), st(0)
fadd dword ptr [esp + 020h]
fadd dword ptr ds:[fOne]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4fded4
mov edx, dword ptr [esp + 014h]
mov dword ptr [esi + 022Ch], edx
loc_4fded4:
fld dword ptr [esp + 014h]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esi + 022Ch]
fnstsw ax
test ah, 1
jne short loc_4fdf04
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 014h]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4fdf17
loc_4fdefe:
fstp dword ptr [esp + 014h]
jmp short loc_4fdf19
loc_4fdf04:
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 014h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4fdefe
loc_4fdf17:
fstp st(0)
loc_4fdf19:
mov eax, dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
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
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 038h]
push edi
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 1
push 028h
push 4
call near ptr sub_4f93c0
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 048h]
push 03F800000h
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 011h
push 013h
push 3
call near ptr sub_4f93c0
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 018h]
push 03F800000h
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 010h
push 013h
push 1
call near ptr sub_4f93c0
loc_4fdf95:
lea ecx, [esp + 04Ch]
mov dword ptr [esp + 09Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
pop ebx
loc_4fdfab:
mov ecx, dword ptr [esp + 08Ch]
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 090h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
