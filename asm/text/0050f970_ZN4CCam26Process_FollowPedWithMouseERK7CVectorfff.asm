.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Magnitude:near
extern Camera:byte
extern _Pi:byte
extern _Z17FindPlayerVehicleib:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN4CPad16LookAroundUpDownEv:near
extern _ZN4CPad17ClearMouseHistoryEv:near
extern _ZN4CPad19LookAroundLeftRightEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CDraw15ms_fAspectRatioE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb:near
extern _ZN7CCamera20m_fMouseAccelHorzntlE:byte
extern _ZN7CCamera21m_fMouseAccelVerticalE:byte
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern __CIpow:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern sub_509c50:near
extern sub_509ce0:near
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c20:byte
extern unk_858c24:byte
extern unk_858cac:byte
extern unk_858cc8:byte
extern unk_858ee8:byte
extern unk_858f9c:byte
extern unk_858fe4:byte
extern unk_85901c:byte
extern unk_8595ec:byte
extern unk_859ab0:byte
extern unk_859b50:byte
extern unk_85a5c4:byte
extern unk_862f10:byte
extern unk_862f14:byte
extern unk_8630f4:byte
extern unk_8631ac:byte
extern unk_8631b0:byte
extern unk_8cc38c:byte
extern unk_8cc7c0:byte
extern unk_8cc7c4:byte
extern unk_8cc7c8:byte
extern unk_8cc7cc:byte
extern unk_8cc7d0:byte
extern unk_8cc7d4:byte
extern unk_8cc7d8:byte
extern unk_b6f042:byte
extern unk_b6f043:byte
extern unk_b6f05f:byte
extern unk_b6f079:byte
extern unk_b6f148:byte
extern unk_b6f980:byte
extern unk_b6fc58:byte
extern unk_b73424:byte
extern unk_b73428:byte
extern unk_b9b250:byte
extern unk_b9b254:byte
extern unk_b9b258:byte
extern unk_ba6793:byte
extern unk_c3efab:byte
public _ZN4CCam26Process_FollowPedWithMouseERK7CVectorfff
public loc_50f9c4
public loc_50f9f0
public loc_50fa82
public loc_50fa8c
public loc_50faa3
public loc_50fae2
public loc_50fb34
public loc_50fbb2
public loc_50fbb4
public loc_50fbd9
public loc_50fbf5
public loc_50fc16
public loc_50fc37
public loc_50fc52
public loc_50fc73
public loc_50fc7b
public loc_50fc7f
public loc_50fcc1
public loc_50fcde
public loc_50fd1a
public loc_50fd1e
public loc_50fd26
public loc_50fd49
public loc_50fd64
public loc_50fd78
public loc_50fd8d
public loc_50ffb3
public loc_50ffc0
public loc_50fffc
public loc_510016
public loc_510062
public loc_510066
public loc_51006a
public loc_51007c
public loc_51007e
public loc_510150
public loc_5101e9
public loc_5101ed
public loc_510208
public loc_51021f
public loc_510242
public loc_5102c3
public loc_510378
public loc_5103c4
public loc_51049c
public loc_5104da
public loc_5104f4
public loc_5104f6
public loc_510577
public loc_51057e
public loc_5105ab
public loc_5105b3
.text segment byte public use32 'CODE'
_ZN4CCam26Process_FollowPedWithMouseERK7CVectorfff:
sub esp, 0B4h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov eax, dword ptr [edi + 021Ch]
mov dword ptr [edi + 0B4h], 0428C0000h
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
mov byte ptr [esp + 01Bh], 0
jne near ptr loc_5105b3
mov al, byte ptr [edi + 0Ah]
test al, al
je short loc_50f9c4
push 0
mov byte ptr [edi + 0Bh], 0
mov byte ptr [edi + 3], 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad17ClearMouseHistoryEv
mov byte ptr [edi + 0Ah], 0
loc_50f9c4:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_50f9f0
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 6
jne short loc_50f9f0
mov byte ptr [esp + 01Bh], 1
loc_50f9f0:
mov edx, dword ptr [esp + 0C8h]
fld dword ptr ds:[unk_8cc7d0]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 030h], edx
fadd dword ptr [esp + 030h]
push 0
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 034h]
mov dword ptr [esp + 030h], ecx
call near ptr _ZN4CPad6GetPadEi
mov cl, byte ptr [eax + 010Eh]
mov bl, 020h
add esp, 4
db 084h,0CBh ; test bl, cl
je short loc_50faa3
fld dword ptr [edi + 019Ch]
lea ecx, [esp + 01Ch]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [edi + 01A0h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [edi + 01A4h]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[unk_858cac]
fnstsw ax
test ah, 5
jp short loc_50fa82
fld dword ptr [esp + 0CCh]
fadd dword ptr ds:[_Pi]
jmp short loc_50fa8c
loc_50fa82:
fld dword ptr [esp + 020h]
fld dword ptr [esp + 01Ch]
fpatan
loc_50fa8c:
fsub dword ptr [edi + 0BCh]
mov dword ptr [esp + 010h], 0
fstp dword ptr [esp + 014h]
jmp near ptr loc_50fbb4
loc_50faa3:
push 0
call near ptr _ZN4CPad6GetPadEi
mov eax, dword ptr ds:[unk_b73424]
mov ecx, dword ptr ds:[unk_b73428]
mov dword ptr [esp + 020h], eax
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
add esp, 4
mov dword ptr [esp + 020h], ecx
fnstsw ax
test ah, 044h
jp short loc_50fae2
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_50fb34
loc_50fae2:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 010Eh], 0
jne short loc_50fb34
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_8631b0]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b90]
fld dword ptr [edi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fld dword ptr ds:[_ZN7CCamera20m_fMouseAccelHorzntlE]
fmul st(0), st(1)
fmul st(0), st(3)
fstp dword ptr [esp + 014h]
fmul st(0), st(1)
fmul dword ptr ds:[_ZN7CCamera21m_fMouseAccelVerticalE]
fstp dword ptr [esp + 010h]
fstp st(0)
jmp short loc_50fbb2
loc_50fb34:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19LookAroundLeftRightEv
movsx edx, ax
neg edx
mov dword ptr [esp + 010h], edx
push 0
fild dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad16LookAroundUpDownEv
movsx eax, ax
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fld dword ptr [edi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fld dword ptr ds:[unk_859b50]
fmul st(0), st(1)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc7cc]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fmul dword ptr ds:[unk_8631ac]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul st(0), st(1)
fmul dword ptr ds:[unk_8cc7cc]
fstp dword ptr [esp + 010h]
loc_50fbb2:
fstp st(0)
loc_50fbb4:
mov al, byte ptr ds:[unk_b6f079]
test al, al
mov al, byte ptr ds:[unk_c3efab]
je short loc_50fbd9
cmp word ptr ds:[unk_b6fc58], 1
jne short loc_50fbd9
movzx cx, al
cmp cx, word ptr ds:[unk_8cc7d4]
ja short loc_50fbf5
loc_50fbd9:
cmp al, 0C8h
ja short loc_50fbf5
push 0
call near ptr _ZN4CPad6GetPadEi
mov cl, byte ptr [eax + 010Eh]
add esp, 4
db 084h,0CBh ; test bl, cl
je near ptr loc_50fc7b
loc_50fbf5:
fld dword ptr ds:[unk_8cc7d8]
fsub dword ptr ds:[g_blendDistInv_]
fcomp dword ptr [edi + 0ACh]
fnstsw ax
test ah, 041h
jne short loc_50fc16
fld dword ptr ds:[g_blendDistInv_]
jmp short loc_50fc7f
loc_50fc16:
fld dword ptr [edi + 0ACh]
fcomp dword ptr ds:[unk_8cc7d8]
fld dword ptr ds:[unk_8cc7d8]
fnstsw ax
test ah, 5
jp short loc_50fc37
fsub dword ptr [edi + 0ACh]
jmp short loc_50fc7f
loc_50fc37:
fadd dword ptr ds:[g_blendDistInv_]
fcomp dword ptr [edi + 0ACh]
fnstsw ax
test ah, 5
jp short loc_50fc52
fld dword ptr ds:[unk_85901c]
jmp short loc_50fc7f
loc_50fc52:
fld dword ptr [edi + 0ACh]
fcomp dword ptr ds:[unk_8cc7d8]
fnstsw ax
test ah, 041h
jne short loc_50fc73
fld dword ptr ds:[unk_8cc7d8]
fsub dword ptr [edi + 0ACh]
jmp short loc_50fc7f
loc_50fc73:
fld dword ptr ds:[fZero]
jmp short loc_50fc7f
loc_50fc7b:
fld dword ptr [esp + 010h]
loc_50fc7f:
fld dword ptr [esp + 014h]
mov ecx, edi
fadd dword ptr [edi + 0BCh]
fstp dword ptr [edi + 0BCh]
fadd dword ptr [edi + 0ACh]
fstp dword ptr [edi + 0ACh]
call near ptr sub_509c50
fld dword ptr [edi + 0ACh]
fcomp dword ptr ds:[unk_859ab0]
fnstsw ax
test ah, 041h
jne short loc_50fcc1
mov dword ptr [edi + 0ACh], 03F490FDBh
jmp short loc_50fcde
loc_50fcc1:
fld dword ptr [edi + 0ACh]
fcomp dword ptr ds:[unk_8630f4]
fnstsw ax
test ah, 5
jp short loc_50fcde
mov dword ptr [edi + 0ACh], 0BFC7F1E7h
loc_50fcde:
fld dword ptr ds:[unk_8cc7c0]
fld dword ptr [edi + 0ACh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_50fd1e
fld dword ptr ds:[unk_8cc7c8]
fmul dword ptr [edi + 0ACh]
fld dword ptr ds:[unk_858fe4]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_50fd1a
fstp st(0)
fld dword ptr ds:[unk_858fe4]
loc_50fd1a:
fcos
jmp short loc_50fd26
loc_50fd1e:
fld dword ptr [edi + 0ACh]
fcos
loc_50fd26:
cmp byte ptr ds:[unk_b6f05f], 1
fmul dword ptr ds:[unk_8cc7c4]
fadd st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
jne short loc_50fd49
mov edx, dword ptr [edi + 09Ch]
mov dword ptr [edi + 0BCh], edx
loc_50fd49:
cmp byte ptr ds:[unk_b6f042], 1
jne short loc_50fd64
fld dword ptr ds:[unk_b6f148]
fadd dword ptr ds:[_Pi]
fstp dword ptr [edi + 0BCh]
loc_50fd64:
cmp byte ptr ds:[unk_b6f043], 1
jne short loc_50fd78
mov eax, dword ptr ds:[unk_b6f148]
mov dword ptr [edi + 0BCh], eax
loc_50fd78:
mov al, byte ptr [esp + 01Bh]
test al, al
je short loc_50fd8d
mov ecx, dword ptr [esp + 0CCh]
mov dword ptr [edi + 0BCh], ecx
loc_50fd8d:
fld dword ptr [edi + 0ACh]
lea ebp, [edi + 0190h]
fcos
mov edx, ebp
push 0
push 1
lea esi, [edi + 019Ch]
push 0
push 0
push 1
push 1
push 1
push 1
mov dword ptr [esp + 060h], 0
fld dword ptr [edi + 0BCh]
fcos
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
fld dword ptr [edi + 0BCh]
mov dword ptr [edx], eax
fsin
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [edx + 4], ecx
fstp st(0)
mov ecx, esi
fld dword ptr [edi + 0ACh]
fsin
fstp dword ptr [esp + 044h]
mov eax, dword ptr [esp + 044h]
fld dword ptr [esp + 030h]
mov dword ptr [edx + 8], eax
fmul dword ptr [ebp]
fld dword ptr [esp + 030h]
fmul dword ptr [ebp + 4]
fld dword ptr [esp + 030h]
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 048h]
fsub st(0), st(2)
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
fld dword ptr [esp + 04Ch]
mov dword ptr [ecx], edx
fsub st(0), st(1)
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
fstp st(0)
mov dword ptr [ecx + 4], eax
fstp st(0)
lea eax, [edi + 0148h]
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 048h]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [edi + 021Ch]
mov dword ptr [eax + 8], ecx
lea eax, [esp + 060h]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edx
push eax
lea ecx, [esp + 08Ch]
push ecx
lea edx, [esp + 050h]
push esi
push edx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_51007e
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 040h]
fsub dword ptr [esp + 068h]
mov cl, byte ptr [eax + 036h]
fld dword ptr [esp + 02Ch]
and cl, 7
cmp cl, 3
fsub dword ptr [esp + 06Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 070h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 010h]
jne near ptr loc_510016
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858ee8]
fnstsw ax
test ah, 041h
jne near ptr loc_510016
push 0
push 1
push 0
push 0
push 1
push 1
push 1
push 1
lea edx, [esp + 060h]
push edx
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 090h]
push esi
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_50ffc0
fld dword ptr [esp + 028h]
lea ecx, [esp + 034h]
fsub dword ptr [esp + 068h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 06Ch]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 070h]
fstp dword ptr [esp + 03Ch]
call near ptr CVector__Magnitude
fcom dword ptr ds:[unk_858cc8]
mov eax, dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 06Ch]
mov edx, esi
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 070h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
fnstsw ax
test ah, 5
jp near ptr loc_51007c
fsub dword ptr ds:[unk_858c24]
fld dword ptr ds:[g_blendDistInv_]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_50ffb3
mov dword ptr [esp + 010h], 03D4CCCCDh
fstp st(0)
mov ecx, dword ptr [esp + 010h]
jmp near ptr loc_51006a
loc_50ffb3:
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
jmp near ptr loc_51006a
loc_50ffc0:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858f9c]
fld dword ptr ds:[unk_858c20]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_50fffc
mov ecx, dword ptr ds:[Camera]
fstp st(0)
mov dword ptr [esp + 010h], 03F666666h
mov eax, dword ptr [esp + 010h]
push eax
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp near ptr loc_51007e
loc_50fffc:
mov ecx, dword ptr ds:[Camera]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
push eax
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp short loc_51007e
loc_510016:
mov eax, dword ptr [esp + 068h]
fld dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 06Ch]
fcomp dword ptr ds:[unk_858cc8]
mov edx, esi
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 070h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
fnstsw ax
test ah, 5
jp short loc_51007e
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858c24]
fld dword ptr ds:[g_blendDistInv_]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_510062
fstp st(0)
mov dword ptr [esp + 010h], 03D4CCCCDh
jmp short loc_510066
loc_510062:
fstp dword ptr [esp + 010h]
loc_510066:
mov ecx, dword ptr [esp + 010h]
loc_51006a:
mov edx, dword ptr ds:[Camera]
push ecx
push edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp short loc_51007e
loc_51007c:
fstp st(0)
loc_51007e:
xor ebx, ebx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
fld dword ptr [edi + 0B4h]
fmul dword ptr ds:[unk_8595ec]
mov al, byte ptr ds:[unk_ba6793]
mov eax, dword ptr ds:[Camera]
push ebx
fmul dword ptr ds:[unk_858b8c]
push ebx
push 1
fptan
push ebx
push 1
push 1
push ebx
sub esp, 010h
mov ecx, esp
fstp st(0)
fld dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
fmul st(0), st(1)
fmul dword ptr ds:[unk_862f10]
fstp dword ptr [esp + 03Ch]
fstp st(0)
fld dword ptr [eax + 080h]
fst dword ptr [esp + 040h]
fmul dword ptr [ebp]
fld dword ptr [esp + 040h]
fmul dword ptr [ebp + 4]
fld dword ptr [esp + 040h]
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 084h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 084h]
mov eax, dword ptr [esp + 04Ch]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 03Ch]
fstp dword ptr [esp + 0Ch]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
je near ptr loc_510378
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
jmp short loc_510150
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_510150:
fld dword ptr ds:[unk_b9b250]
fsub dword ptr [esi]
fld dword ptr ds:[unk_b9b254]
fsub dword ptr [esi + 4]
fld dword ptr ds:[unk_b9b258]
fsub dword ptr [esi + 8]
fst dword ptr [esp + 0B4h]
fmul dword ptr [ebp + 8]
fld st(1)
fmul dword ptr [ebp + 4]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [ebp]
faddp st(1), st(0)
fld st(0)
fmul dword ptr [ebp]
fld st(1)
fmul dword ptr [ebp + 4]
fstp dword ptr [esp + 048h]
fxch st(1)
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 04Ch]
fxch st(2)
fsub st(0), st(2)
fstp dword ptr [esp + 050h]
fstp st(1)
fsub dword ptr [esp + 048h]
fld dword ptr [esp + 0B4h]
fsub dword ptr [esp + 04Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 050h]
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_5101e9
fld dword ptr [esp + 014h]
jmp short loc_5101ed
loc_5101e9:
fld dword ptr [esp + 010h]
loc_5101ed:
fld dword ptr ds:[unk_858b1c]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_510208
mov dword ptr [esp + 010h], 03DCCCCCDh
jmp short loc_51021f
loc_510208:
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_51021f
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 010h], eax
loc_51021f:
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_510242
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr ds:[Camera]
push ecx
push edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_510242:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 044h
jp short loc_5102c3
fld dword ptr [esp + 028h]
mov eax, esi
fsub dword ptr [esi]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esi + 4]
fld dword ptr [esp + 030h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 0C0h]
fxch st(1)
fmul dword ptr ds:[unk_858c24]
fstp dword ptr [esp + 0A0h]
fmul dword ptr ds:[unk_858c24]
fld dword ptr [esp + 0C0h]
fmul dword ptr ds:[unk_858c24]
fld dword ptr [esp + 0A0h]
fadd dword ptr [esi]
fstp dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 05Ch]
fxch st(1)
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
fadd dword ptr [esi + 8]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [eax + 8], ecx
loc_5102c3:
mov edx, dword ptr ds:[Camera]
fld dword ptr [edx + 080h]
push 0
fstp dword ptr [esp + 018h]
fld dword ptr [edi + 0B4h]
push 0
fmul dword ptr ds:[unk_8595ec]
push 1
push 0
push 1
fmul dword ptr ds:[unk_858b8c]
push 1
push 0
fptan
fstp st(0)
fmul dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
fmul dword ptr [esp + 030h]
fmul dword ptr ds:[unk_862f10]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
mov eax, dword ptr [esp + 02Ch]
fmul dword ptr [ebp]
push eax
fld dword ptr [esp + 034h]
sub esp, 0Ch
fmul dword ptr [ebp + 4]
mov ecx, esp
fld dword ptr [esp + 040h]
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 0C8h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
mov dword ptr [ecx], edx
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 0C8h]
mov eax, dword ptr [esp + 064h]
fadd dword ptr [esi + 8]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 068h]
mov edx, dword ptr [esp + 068h]
mov dword ptr [ecx + 8], edx
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
inc ebx
cmp ebx, 5
jg short loc_510378
test eax, eax
jne near ptr loc_510150
loc_510378:
fld dword ptr [esp + 028h]
fsub dword ptr [esi]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esi + 4]
fld dword ptr [esp + 030h]
fsub dword ptr [esi + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fst dword ptr [esp + 010h]
fcomp dword ptr [edi + 0C4h]
fnstsw ax
test ah, 5
jp short loc_5103c4
mov eax, dword ptr [esp + 010h]
mov dword ptr [edi + 0C4h], eax
jmp near ptr loc_5104f6
loc_5103c4:
fld dword ptr ds:[unk_862f14]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [esp + 010h]
fxch st(1)
fmul dword ptr [edi + 0C4h]
faddp st(1), st(0)
fst dword ptr [edi + 0C4h]
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 041h
jne near ptr loc_51049c
fld dword ptr [esi]
fsub dword ptr [esp + 028h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 02Ch]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 09Ch]
fld st(2)
fstp dword ptr [esp + 014h]
fxch st(1)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 0A0h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 09Ch]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 010h]
fld dword ptr [esp + 0A0h]
fmul st(0), st(1)
fstp dword ptr [esp + 044h]
fxch st(2)
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fmul st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
fld dword ptr [esp + 048h]
mov dword ptr [esi], ecx
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
fadd dword ptr [esp + 030h]
mov dword ptr [esi + 4], edx
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esi + 8], eax
loc_51049c:
fsub dword ptr ds:[unk_8cc38c]
mov ecx, dword ptr ds:[Camera]
fld dword ptr [ecx + 080h]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_5104f4
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_5104da
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
push edx
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp short loc_5104f6
loc_5104da:
mov dword ptr [esp + 010h], 03DCCCCCDh
fstp st(0)
mov edx, dword ptr [esp + 010h]
push edx
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp short loc_5104f6
loc_5104f4:
fstp st(0)
loc_5104f6:
mov ecx, edi
mov byte ptr ds:[unk_b6f042], 0
mov byte ptr ds:[unk_b6f043], 0
call near ptr sub_509ce0
mov al, byte ptr ds:[unk_b6f079]
test al, al
je near ptr loc_5105b3
cmp word ptr ds:[unk_b6fc58], 1
jne near ptr loc_5105b3
cmp byte ptr ds:[unk_c3efab], 080h
jbe near ptr loc_5105b3
fld dword ptr [ebp]
mov eax, dword ptr ds:[unk_b6f980]
fchs
fld dword ptr [edi + 0194h]
fpatan
fst dword ptr [esp + 010h]
fstp dword ptr [eax + 0558h]
mov ecx, dword ptr ds:[unk_b6f980]
fld dword ptr [esp + 010h]
fstp dword ptr [ecx + 055Ch]
mov eax, dword ptr ds:[unk_b6f980]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_510577
mov edx, dword ptr [esp + 010h]
push edx
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_51057e
loc_510577:
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + 010h], ecx
loc_51057e:
mov edx, dword ptr ds:[unk_b6f980]
mov eax, dword ptr [edx + 018h]
test eax, eax
je short loc_5105b3
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [edx + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_5105ab
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
pop edi
pop esi
pop ebp
pop ebx
add esp, 0B4h
ret 010h
loc_5105ab:
lea ecx, [edx + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_5105b3:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0B4h
ret 010h
.text ends
end
