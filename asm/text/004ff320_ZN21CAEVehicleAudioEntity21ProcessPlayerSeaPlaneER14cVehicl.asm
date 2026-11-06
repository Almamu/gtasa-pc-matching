.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern _ZN15CAEAudioUtility10AudioLog10Ef:near
extern _ZN16CAEAudioHardware17IsSoundBankLoadedEts:near
extern _ZN21CAEVehicleAudioEntity16GetAccelAndBrakeER14cVehicleParams:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _eh_handler_4ff320:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern sub_4f93c0:near
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858bf4:byte
extern unk_858cc4:byte
extern unk_858fcc:byte
extern unk_859000:byte
extern unk_8595f0:byte
extern unk_85a5c4:byte
extern unk_862d04:byte
extern unk_862d08:byte
extern unk_862d10:byte
extern unk_862d1c:byte
extern unk_862d38:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
public _ZN21CAEVehicleAudioEntity21ProcessPlayerSeaPlaneER14cVehicleParams
public loc_4ff393
public loc_4ff3ac
public loc_4ff3ee
public loc_4ff3fd
public loc_4ff400
public loc_4ff4a2
public loc_4ff4cb
public loc_4ff4db
public loc_4ff4f2
public loc_4ff50b
public loc_4ff511
public loc_4ff52a
public loc_4ff53d
public loc_4ff552
public loc_4ff60e
public loc_4ff63e
public loc_4ff657
public loc_4ff659
public loc_4ff674
public loc_4ff683
public loc_4ff686
public loc_4ff6da
public loc_4ff71b
public loc_4ff72e
public loc_4ff738
public loc_4ff7a5
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity21ProcessPlayerSeaPlaneER14cVehicleParams:
push -1
push offset _eh_handler_4ff320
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
mov dword ptr [esp + 010h], 0
push eax
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je short loc_4ff393
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4ff3ac
loc_4ff393:
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 08Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_4ff7a5
loc_4ff3ac:
push edi
mov edi, dword ptr [esp + 098h]
mov eax, dword ptr [edi + 010h]
fld dword ptr [eax + 05A4h]
push edi
fmul dword ptr ds:[unk_862d1c]
mov ecx, esi
fstp dword ptr [esp + 0Ch]
call near ptr _ZN21CAEVehicleAudioEntity16GetAccelAndBrakeER14cVehicleParams
push offset unk_b6f99c
lea ecx, [esp + 044h]
call near ptr _ZN7CMatrixaSERKS_
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4ff3ee
mov ecx, offset unk_b6f02c
loc_4ff3ee:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4ff3fd
lea eax, [edx + 030h]
jmp short loc_4ff400
loc_4ff3fd:
add eax, 4
loc_4ff400:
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
mov ecx, dword ptr [edi + 010h]
mov eax, dword ptr [ecx + 014h]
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
fstp dword ptr [esp + 020h]
fld dword ptr [eax + 4]
fadd dword ptr [eax]
fmul dword ptr ds:[fZero]
fadd dword ptr [eax + 8]
fst dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4ff4a2
fld dword ptr [esp + 0Ch]
fmul qword ptr ds:[unk_862d10]
fstp dword ptr [esp + 0Ch]
loc_4ff4a2:
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 8]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_4ff4f2
mov dword ptr [esp + 8], 03F800000h
loc_4ff4cb:
fld dword ptr [esp + 8]
fsub dword ptr ds:[unk_858cc4]
fmul dword ptr ds:[unk_8595f0]
loc_4ff4db:
fld dword ptr [esp + 8]
fcomp qword ptr ds:[unk_862d08]
fnstsw ax
test ah, 041h
jne short loc_4ff50b
fld dword ptr [esp + 8]
jmp short loc_4ff511
loc_4ff4f2:
fld dword ptr [esp + 8]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 5
jp short loc_4ff4cb
fld dword ptr ds:[fZero]
jmp short loc_4ff4db
loc_4ff50b:
fld qword ptr ds:[unk_862d08]
loc_4ff511:
fstp dword ptr [esp + 8]
fcom qword ptr ds:[unk_862d08]
fnstsw ax
test ah, 041h
je short loc_4ff52a
fstp st(0)
fld qword ptr ds:[unk_862d08]
loc_4ff52a:
cmp word ptr [edi + 020h], 0
fstp dword ptr [esp + 014h]
jle short loc_4ff53d
mov dword ptr [esp + 010h], 03DCCCCCDh
loc_4ff53d:
cmp word ptr [edi + 022h], 0
jle short loc_4ff552
fld dword ptr [esp + 010h]
fsub dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 010h]
loc_4ff552:
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 018h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
push edx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858b8c]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov ecx, dword ptr [esp + 01Ch]
push ecx
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 028h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 0Ch
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858fcc]
faddp st(1), st(0)
fadd dword ptr [esp + 010h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esi + 022Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4ff60e
mov edx, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], edx
loc_4ff60e:
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esi + 022Ch]
fld dword ptr [esi + 022Ch]
fnstsw ax
test ah, 1
jne short loc_4ff63e
fadd dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_4ff657
fstp dword ptr [esp + 0Ch]
jmp short loc_4ff659
loc_4ff63e:
fsub dword ptr ds:[unk_862d04]
fld dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
je short loc_4ff657
fstp dword ptr [esp + 0Ch]
jmp short loc_4ff659
loc_4ff657:
fstp st(0)
loc_4ff659:
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [esi + 022Ch], eax
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4ff674
mov edx, offset unk_b6f02c
loc_4ff674:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4ff683
lea eax, [ecx + 030h]
jmp short loc_4ff686
loc_4ff683:
add eax, 4
loc_4ff686:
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
jp short loc_4ff71b
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 5
jp short loc_4ff6da
mov dword ptr [esp + 014h], 0C2C80000h
jmp short loc_4ff738
loc_4ff6da:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_862d38]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
push ecx
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
mov edx, dword ptr [esp + 0Ch]
push edx
fstp dword ptr [esp + 028h]
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 8
fadd dword ptr [esp + 020h]
jmp short loc_4ff72e
loc_4ff71b:
mov eax, dword ptr [esp + 8]
push eax
call near ptr _ZN15CAEAudioUtility10AudioLog10Ef
fmul dword ptr ds:[g_blendDist_]
add esp, 4
loc_4ff72e:
fadd dword ptr ds:[unk_859000]
fstp dword ptr [esp + 014h]
loc_4ff738:
mov edi, dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 024h]
push edi
push ecx
push 0
push 028h
push 2
mov ecx, esi
call near ptr sub_4f93c0
mov edx, dword ptr [esp + 01Ch]
push edi
push edx
push 1
push 028h
push 4
mov ecx, esi
call near ptr sub_4f93c0
mov eax, dword ptr [esp + 018h]
push 03F800000h
push eax
push 011h
push 013h
push 3
mov ecx, esi
call near ptr sub_4f93c0
mov ecx, dword ptr [esp + 014h]
push 03F800000h
push ecx
push 010h
push 013h
push 1
mov ecx, esi
call near ptr sub_4f93c0
lea ecx, [esp + 040h]
mov dword ptr [esp + 090h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
pop edi
loc_4ff7a5:
mov ecx, dword ptr [esp + 084h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 08Ch
ret 4
db 090h,090h,090h
.text ends
end
