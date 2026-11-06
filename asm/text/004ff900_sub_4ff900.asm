.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern _ZN15CAEAudioUtility10AudioLog10Ef:near
extern _ZN16CAEAudioHardware17IsSoundBankLoadedEts:near
extern _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_4ff900:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern sub_4f93c0:near
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858fcc:byte
extern unk_85a310:byte
extern unk_862d04:byte
extern unk_862d10:byte
extern unk_8cbd98:byte
extern unk_8cbe68:byte
extern unk_8cbe6c:byte
extern unk_8cbe78:byte
extern unk_8cbe7c:byte
extern unk_8cbe80:byte
extern unk_8cbe8c:byte
extern unk_8cbe90:byte
extern unk_8cbe94:byte
extern unk_8cbe98:byte
extern unk_8cbea4:byte
extern unk_8cbea8:byte
extern unk_8cbeac:byte
extern unk_8cbeb8:byte
extern unk_b6b9f4:byte
extern unk_b6b9f8:byte
extern unk_b6b9fc:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
public sub_4ff900
public loc_4ff975
public loc_4ff9a0
public loc_4ff9bd
public loc_4ff9e5
public loc_4ffa0e
public loc_4ffa29
public loc_4ffa35
public def_4FF999
public loc_4ffa42
public loc_4ffa56
public loc_4ffa75
public loc_4ffa84
public loc_4ffa87
public loc_4ffb29
public loc_4ffb55
public loc_4ffb77
public loc_4ffc00
public loc_4ffc12
public loc_4ffc7a
public loc_4ffca4
public loc_4ffcaa
public loc_4ffcbd
public loc_4ffcbf
public loc_4ffd29
public loc_4ffd3e
public jpt_4FF999
public loc_4ffd6c
.text segment byte public use32 'CODE'
sub_4ff900:
push -1
push offset _eh_handler_4ff900
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 088h
push esi
mov esi, ecx
mov dword ptr [esp + 084h], 0
mov dword ptr [esp + 088h], 0
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
mov dword ptr [esp + 09Ch], 0
mov dword ptr [esp + 024h], 0
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4ff975
lea ecx, [esp + 044h]
mov dword ptr [esp + 094h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
db 0E9h,0C9h,03h,00h,00h ; jmp 0x4ffd3e
loc_4ff975:
push edi
mov edi, dword ptr [esp + 0A4h]
mov eax, dword ptr [edi + 010h]
movsx eax, word ptr [eax + 022h]
add eax, 0FFFFFDF9h
cmp eax, 049h
db 0Fh,087h,0AEh,00h,00h,00h ; ja 0x4ffa40
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x4ffd6c]
dd offset loc_4ffd6c
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4ffd58]
dd offset jpt_4FF999
loc_4ff9a0:
mov edx, dword ptr ds:[unk_8cbe68]
mov eax, dword ptr ds:[unk_8cbe6c]
mov ecx, dword ptr ds:[unk_b6b9f4]
mov dword ptr [esp + 8], edx
mov edx, dword ptr ds:[unk_8cbe78]
jmp short loc_4ffa29
loc_4ff9bd:
mov eax, dword ptr ds:[unk_8cbe7c]
mov ecx, dword ptr ds:[unk_8cbe80]
mov edx, dword ptr ds:[unk_b6b9f8]
mov dword ptr [esp + 8], eax
mov eax, dword ptr ds:[unk_8cbe8c]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 01Ch], eax
jmp short loc_4ffa35
loc_4ff9e5:
mov ecx, dword ptr ds:[unk_8cbe90]
mov edx, dword ptr ds:[unk_8cbe94]
mov eax, dword ptr ds:[unk_8cbe98]
mov dword ptr [esp + 8], ecx
mov ecx, dword ptr ds:[unk_8cbea4]
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 01Ch], ecx
jmp short loc_4ffa35
loc_4ffa0e:
mov edx, dword ptr ds:[unk_8cbea8]
mov eax, dword ptr ds:[unk_8cbeac]
mov ecx, dword ptr ds:[unk_b6b9fc]
mov dword ptr [esp + 8], edx
mov edx, dword ptr ds:[unk_8cbeb8]
loc_4ffa29:
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], edx
loc_4ffa35:
mov al, byte ptr [esp + 0A0h]
test al, al
jne short loc_4ffa56
def_4FF999:
xor edi, edi
loc_4ffa42:
push edi
mov ecx, esi
call near ptr _ZN21CAEVehicleAudioEntity24CancelVehicleEngineSoundEs
inc edi
cmp di, 0Ch
jl short loc_4ffa42
jmp near ptr loc_4ffd29
loc_4ffa56:
push offset unk_b6f99c
lea ecx, [esp + 04Ch]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4ffa75
mov ecx, offset unk_b6f02c
loc_4ffa75:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4ffa84
lea eax, [edx + 030h]
jmp short loc_4ffa87
loc_4ffa84:
add eax, 4
loc_4ffa87:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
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
fld dword ptr [eax + 014h]
fadd dword ptr [eax + 010h]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 018h]
fmul qword ptr ds:[unk_862d10]
fstp dword ptr [esp + 034h]
fld dword ptr [eax + 4]
fadd dword ptr [eax]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 8]
fst dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4ffb29
fld dword ptr [esp + 024h]
fmul qword ptr ds:[unk_862d10]
fstp dword ptr [esp + 024h]
loc_4ffb29:
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 0ACh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4ffb55
mov dword ptr [esp + 020h], 03DCCCCCDh
loc_4ffb55:
fld dword ptr [esp + 0B0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4ffb77
fld dword ptr [esp + 020h]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 020h]
loc_4ffb77:
fld dword ptr ds:[unk_8cbd98]
fmul dword ptr [esp + 010h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 0A8h]
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr [esp + 0Ch]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 0ACh]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 0ACh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4ffc00
mov eax, dword ptr [esp + 014h]
mov dword ptr [esi + 0230h], eax
jmp short loc_4ffc12
loc_4ffc00:
fld dword ptr [esi + 0230h]
fsub qword ptr ds:[unk_85a310]
fstp dword ptr [esi + 0230h]
loc_4ffc12:
mov ecx, dword ptr [esp + 0A8h]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
fadd dword ptr [esi + 0230h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858fcc]
faddp st(1), st(0)
fadd dword ptr [esp + 020h]
fadd dword ptr ds:[fOne]
fmul dword ptr [esp + 0B8h]
fstp dword ptr [esp + 8]
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4ffc7a
mov edx, dword ptr [esp + 8]
mov dword ptr [esi + 022Ch], edx
loc_4ffc7a:
fld dword ptr [esp + 8]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esi + 022Ch]
fnstsw ax
test ah, 1
jne short loc_4ffcaa
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 8]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4ffcbd
loc_4ffca4:
fstp dword ptr [esp + 8]
jmp short loc_4ffcbf
loc_4ffcaa:
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 8]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_4ffca4
loc_4ffcbd:
fstp st(0)
loc_4ffcbf:
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [esp + 044h]
mov edi, eax
push edi
push ecx
push 0Ah
push 013h
push 2
mov ecx, esi
mov dword ptr [esi + 022Ch], eax
call near ptr sub_4f93c0
mov edx, dword ptr [esp + 0Ch]
push edi
push edx
push 0Bh
push 013h
push 4
mov ecx, esi
call near ptr sub_4f93c0
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 0B4h]
push 03F800000h
push ecx
mov ecx, esi
fstp dword ptr [esp]
push 01Ah
push 013h
push 5
call near ptr sub_4f93c0
mov eax, dword ptr [esp + 01Ch]
push 03F800000h
push eax
push 0Eh
push 013h
push 7
mov ecx, esi
call near ptr sub_4f93c0
loc_4ffd29:
lea ecx, [esp + 048h]
mov dword ptr [esp + 098h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
loc_4ffd3e:
mov ecx, dword ptr [esp + 08Ch]
pop esi
mov dword ptr fs:[0], ecx
add esp, 094h
ret 01Ch
mov edi, edi
jpt_4FF999:
dd offset loc_4ff9a0
dd offset loc_4ff9bd
dd offset loc_4ff9e5
dd offset loc_4ffa0e
dd offset def_4FF999
loc_4ffd6c:
db 00h,01h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,02h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,03h,090h,090h,090h,090h,090h,090h
db 090h,090h,090h,090h
.text ends
end
