.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlaceable__GetMatrix:near
extern CVector__Sub:near
extern Camera:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN5CDraw15ms_fAspectRatioE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern __CIpow:near
extern fZero:byte
extern sub_509ae0:near
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_8595ec:byte
extern unk_8cc38c:byte
extern unk_8cc390:byte
extern unk_8cc81c:byte
extern unk_8cc820:byte
extern unk_b6ec38:byte
extern unk_b6ec3c:byte
extern unk_b6ec65:byte
extern unk_b9b250:byte
extern unk_b9b254:byte
extern unk_b9b258:byte
extern unk_b9b260:byte
extern unk_b9b264:byte
extern unk_b9b268:byte
extern unk_ba6793:byte
public sub_514030
public loc_5140f1
public loc_5140fb
public loc_514129
public loc_51413d
public loc_514141
public loc_5142b6
public loc_514305
public loc_514391
public loc_5143ab
public loc_5143ad
public loc_5144f7
public loc_514510
public loc_514519
public loc_5145fd
public loc_5146e9
public loc_5146f7
public loc_514743
public loc_51474f
public loc_514755
public loc_514770
public loc_514773
public loc_5147b0
public loc_5147b9
.text segment byte public use32 'CODE'
sub_514030:
sub esp, 07Ch
mov eax, dword ptr [esp + 080h]
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 094h]
fld dword ptr [edi]
mov ebp, ecx
fsub dword ptr [eax]
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], 0
fst dword ptr [esp + 030h]
mov edx, dword ptr [esp + 040h]
fld dword ptr [edi + 4]
mov dword ptr [esp + 044h], 0
fsub dword ptr [eax + 4]
mov dword ptr [esp + 020h], 0
fstp dword ptr [esp + 034h]
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
lea eax, [ebp + 08FCh]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 034h]
mov dword ptr [eax + 4], edx
fmul dword ptr [esp + 034h]
mov dword ptr [eax + 8], ecx
fld st(1)
fmul st(0), st(2)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
fadd st(0), st(1)
fadd st(0), st(2)
fsqrt
fstp dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5140f1
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5140f1
mov edx, dword ptr [ebp + 0988h]
mov eax, dword ptr [ebp + 0984h]
push edx
push eax
jmp short loc_5140fb
loc_5140f1:
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 030h]
push ecx
push edx
loc_5140fb:
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 020h]
add esp, 8
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_514129
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_51413d
loc_514129:
mov eax, dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 018h]
push eax
push ecx
call near ptr _ZN8CGeneral11GetATanOfXYEff
add esp, 8
jmp short loc_514141
loc_51413d:
fld dword ptr [esp + 020h]
loc_514141:
fld st(0)
mov esi, dword ptr [esp + 098h]
fcos
mov edx, esi
fld dword ptr [esp + 010h]
fcos
fmul st(0), st(1)
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 010h]
fsin
fmul st(0), st(1)
fstp dword ptr [esp + 040h]
fstp st(0)
fsin
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [edi]
fsub st(0), st(2)
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fld dword ptr [edi + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
fstp st(0)
fstp st(0)
fld dword ptr [edi + 8]
mov dword ptr [edx], eax
fsub dword ptr [esp + 05Ch]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 03Ch]
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [ebp + 0958h]
xor ebx, ebx
push ebx
push 1
push ebx
push ebx
push 1
push ebx
push ebx
push 1
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 084h]
push eax
push esi
push edi
mov dword ptr [esp + 04Ch], ebx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_514305
mov eax, dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 068h]
mov ebx, esi
mov dword ptr [ebx], eax
mov dword ptr [ebx + 4], ecx
mov dword ptr [ebx + 8], edx
mov dword ptr [esp + 030h], eax
mov al, byte ptr ds:[unk_b6ec65]
xor ebx, ebx
db 03Ah,0C3h ; cmp al, bl
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
je near ptr loc_514305
push ebx
push 1
push ebx
push ebx
push 1
push 1
push 1
push ebx
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 084h]
push edx
push edi
push esi
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_514305
fld dword ptr [esi]
mov ecx, dword ptr ds:[Camera]
fsub dword ptr [esp + 060h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 064h]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 068h]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [ecx + 080h]
fnstsw ax
test ah, 5
jp short loc_5142b6
mov ecx, dword ptr [esp + 060h]
mov edx, dword ptr [esp + 064h]
mov eax, esi
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 068h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
jmp short loc_514305
loc_5142b6:
fld dword ptr [esi]
fsub dword ptr [esp + 030h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 034h]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 038h]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [ecx + 080h]
fnstsw ax
test ah, 5
jp short loc_514305
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 034h]
mov edx, esi
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
loc_514305:
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
fld dword ptr [edi]
fsub dword ptr [esi]
push -1
fstp dword ptr [esp + 034h]
fld dword ptr [edi + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 038h]
fld dword ptr [edi + 8]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 03Ch]
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_5143ad
fld dword ptr [esp + 030h]
mov ecx, dword ptr ds:[Camera]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fsqrt
fsub dword ptr ds:[unk_8cc38c]
fld dword ptr [ecx + 080h]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_5143ab
fcom dword ptr ds:[unk_8cc390]
fnstsw ax
test ah, 041h
jne short loc_514391
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
push eax
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp short loc_5143ad
loc_514391:
mov edx, dword ptr ds:[unk_8cc390]
fstp st(0)
mov eax, edx
push eax
push ecx
mov dword ptr [esp + 020h], edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
jmp short loc_5143ad
loc_5143ab:
fstp st(0)
loc_5143ad:
fld dword ptr [esp + 09Ch]
mov ecx, dword ptr ds:[Camera]
fmul dword ptr ds:[unk_8595ec]
mov al, byte ptr ds:[unk_ba6793]
push 1
push ebx
fmul dword ptr ds:[unk_858b8c]
push 1
push ebx
fptan
push ebx
push 1
push ebx
mov dword ptr [esp + 02Ch], 0
fstp st(0)
fmul dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
fmul dword ptr ds:[unk_8cc820]
fld dword ptr [ecx + 080h]
fld st(0)
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 058h]
mov edx, dword ptr [esp + 034h]
fmul st(0), st(1)
push edx
sub esp, 0Ch
mov eax, esp
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 06Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 070h]
fmul st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 074h]
fadd dword ptr [esi]
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
fld dword ptr [esp + 078h]
mov dword ptr [eax], ecx
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 054h]
mov edx, dword ptr [esp + 054h]
fadd dword ptr [esi + 8]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 058h]
mov dword ptr [eax + 8], ecx
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
je near ptr loc_5147b9
fld dword ptr ds:[unk_b9b250]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 030h]
fld dword ptr ds:[unk_b9b254]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 034h]
fld dword ptr ds:[unk_b9b258]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 038h]
fld dword ptr ds:[unk_b9b250]
fsub dword ptr [esi]
fld dword ptr ds:[unk_b9b254]
fsub dword ptr [esi + 4]
fld dword ptr ds:[unk_b9b258]
fsub dword ptr [esi + 8]
fxch st(2)
fmul dword ptr [esp + 03Ch]
fxch st(2)
fmul dword ptr [esp + 044h]
faddp st(2), st(0)
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_8cc390]
fst dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_5144f7
fcom dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 5
jp short loc_5144f7
mov ecx, dword ptr ds:[Camera]
fld dword ptr [ecx + 080h]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_514519
mov edx, dword ptr [esp + 020h]
push edx
jmp short loc_514510
loc_5144f7:
fcomp dword ptr ds:[unk_8cc390]
fnstsw ax
test ah, 5
jp short loc_514519
mov eax, dword ptr ds:[unk_8cc390]
mov ecx, dword ptr ds:[Camera]
push eax
loc_514510:
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_514519:
fld dword ptr [esp + 030h]
lea ecx, [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fsqrt
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr ds:[unk_b9b268]
mov edx, dword ptr ds:[unk_b9b260]
mov eax, dword ptr ds:[unk_b9b264]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 024h]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 030h]
fchs
fld dword ptr [esp + 034h]
fchs
fld dword ptr [esp + 038h]
fchs
fxch st(2)
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(1)
test ah, 5
fstp st(0)
jp short loc_5145fd
fld dword ptr [esp + 024h]
fchs
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
fld dword ptr [esp + 028h]
mov dword ptr [esp + 024h], edx
fchs
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 04Ch]
fchs
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [esp + 02Ch], ecx
loc_5145fd:
fchs
lea eax, [ebp + 08FCh]
fld dword ptr [esp + 058h]
mov dword ptr [esp + 010h], 03F800000h
fchs
fld dword ptr [esp + 05Ch]
fchs
fxch st(2)
fmul dword ptr [esp + 024h]
fld st(2)
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
fld dword ptr [esp + 028h]
mov dword ptr [eax], edx
fmul st(0), st(1)
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 04Ch]
fmul st(0), st(1)
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [ebp + 0958h]
cmp ecx, ebx
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
fstp st(0)
mov dword ptr [eax + 8], edx
je near ptr loc_5147b9
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne near ptr loc_5147b9
mov edx, dword ptr ds:[Camera]
fld dword ptr [edx + 080h]
fld dword ptr ds:[unk_8cc390]
db 0DCh,0C0h ; fadd st(0), st(0)
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_5147b9
call near ptr CPlaceable__GetMatrix
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [esp + 028h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5146f7
fld dword ptr [ebp + 0164h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5146e9
mov dword ptr [ebp + 0164h], ebx
loc_5146e9:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [ebp + 0164h]
jmp short loc_51474f
loc_5146f7:
mov ecx, dword ptr [ebp + 0958h]
call near ptr CPlaceable__GetMatrix
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [esp + 028h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short loc_514755
fld dword ptr [ebp + 0164h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_514743
mov dword ptr [ebp + 0164h], ebx
loc_514743:
fld dword ptr [ebp + 0164h]
fsub dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_51474f:
fstp dword ptr [ebp + 0164h]
loc_514755:
cmp word ptr [ebp + 0168h], bx
jne short loc_5147b9
mov eax, dword ptr [ebp + 0958h]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_514770
lea eax, [ecx + 030h]
jmp short loc_514773
loc_514770:
add eax, 4
loc_514773:
lea ecx, [esp + 024h]
push ecx
push esi
push eax
lea edx, [esp + 060h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea eax, [esp + 050h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
add esp, 0Ch
fnstsw ax
test ah, 041h
jne short loc_5147b0
mov word ptr [ebp + 0168h], 0FFFFh
jmp short loc_5147b9
loc_5147b0:
mov word ptr [ebp + 0168h], 1
loc_5147b9:
fld dword ptr ds:[unk_8cc81c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
mov ecx, dword ptr [esp + 010h]
push ebx
push 03D4CCCCDh
push 03E4CCCCDh
push offset unk_b6ec3c
fmul dword ptr [ebp + 0164h]
push offset unk_b6ec38
push ecx
fstp dword ptr [ebp + 0164h]
call near ptr sub_509ae0
fld dword ptr ds:[unk_b6ec38]
add esp, 018h
fmul dword ptr [ebp + 08FCh]
pop edi
pop esi
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
fld dword ptr ds:[unk_b6ec38]
fmul dword ptr [ebp + 0900h]
fstp dword ptr [esp + 044h]
fld dword ptr ds:[unk_b6ec38]
mov eax, dword ptr [esp + 044h]
fmul dword ptr [ebp + 0904h]
mov dword ptr [ebp + 08FCh], edx
mov dword ptr [ebp + 0900h], eax
mov byte ptr [ebp + 02Dh], 1
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
mov dword ptr [ebp + 0904h], ecx
pop ebp
pop ebx
add esp, 07Ch
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
