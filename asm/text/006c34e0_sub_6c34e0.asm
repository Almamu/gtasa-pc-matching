.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh:near
extern _ZN11FxPrtMult_cC2Efffffff:near
extern _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral10LimitAngleEf:near
extern _ZN8CGeneral21GetAngleBetweenPointsEffff:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern _rand:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern pWakeFx:byte
extern pWatersplashFx:byte
extern sub_506f00:near
extern unk_858b34:byte
extern unk_858b8c:byte
extern unk_858bb0:byte
extern unk_858c7c:byte
extern unk_858ee8:byte
extern unk_85a994:byte
extern unk_8d3388:byte
public sub_6c34e0
public loc_6c35f5
public loc_6c3668
public loc_6c3680
public loc_6c3720
public loc_6c37b2
public loc_6c37b5
public loc_6c37f6
public loc_6c394b
public loc_6c3a04
public loc_6c3a18
public loc_6c3a41
public loc_6c3a44
public loc_6c3a85
public loc_6c3a93
public loc_6c3adf
public loc_6c3af1
.text segment byte public use32 'CODE'
sub_6c34e0:
sub esp, 0E0h
fld dword ptr [esp + 0F4h]
push esi
fsub dword ptr [esp + 0ECh]
mov esi, dword ptr [esp + 0E8h]
push edi
lea edi, [esi + 044h]
fstp dword ptr [esp + 01Ch]
mov eax, edi
fld dword ptr [esp + 0100h]
mov ecx, dword ptr [eax]
fsub dword ptr [esp + 0F4h]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 010h], eax
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 0104h]
mov dword ptr [esp + 0Ch], edx
fsub dword ptr [esp + 0F8h]
mov dword ptr [esp + 8], ecx
fst dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[unk_8d3388]
fst dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_6c35f5
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 8]
fmul st(0), st(1)
fld dword ptr [esp + 0Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 010h]
fmul st(0), st(2)
fstp dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_8d3388]
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 8], ecx
fstp st(0)
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_8d3388]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_8d3388]
mov dword ptr [esp + 0Ch], edx
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
fld dword ptr ds:[unk_8d3388]
fst dword ptr [esp + 014h]
mov dword ptr [esp + 010h], eax
loc_6c35f5:
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 041h
jne near ptr loc_6c3af1
push 03E4CCCCDh
push 03F800000h
push 03F000000h
push 03DCCCCCDh
push 03F800000h
push 03F800000h
push 03F800000h
lea ecx, [esp + 0C0h]
call near ptr _ZN11FxPrtMult_cC2Efffffff
mov al, byte ptr [esp + 0114h]
test al, al
je short loc_6c3668
fld dword ptr [esp + 0B4h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0B4h]
fld dword ptr [esp + 0BCh]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0BCh]
loc_6c3668:
fld dword ptr [esp + 018h]
push ebx
db 0DCh,0C0h ; fadd st(0), st(0)
call near ptr __ftol2
cmp eax, 1
mov ebx, 1
jl short loc_6c3680
mov ebx, eax
loc_6c3680:
fld dword ptr [esp + 0Ch]
mov dword ptr [esp + 02Ch], ebx
fmul dword ptr ds:[fZero]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr ds:[unk_858bb0]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858bb0]
fstp dword ptr [esp + 070h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858bb0]
fstp dword ptr [esp + 074h]
fld dword ptr [edi]
fld dword ptr [edi + 4]
fld dword ptr [edi + 8]
xor edi, edi
test ebx, ebx
fmul dword ptr ds:[fZero]
mov dword ptr [esp + 01Ch], edi
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr ds:[fZero]
fstp dword ptr [esp + 060h]
fmul dword ptr ds:[fZero]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[fZero]
fstp dword ptr [esp + 068h]
jle near ptr loc_6c394b
fild dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
jmp short loc_6c3720
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_6c3720:
fild dword ptr [esp + 01Ch]
mov edx, dword ptr [esi + 014h]
lea ecx, [esp + 084h]
push ecx
fdiv dword ptr [esp + 030h]
push edx
lea eax, [esp + 014h]
push eax
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 034h]
fmul st(0), st(2)
fstp dword ptr [esp + 0A4h]
fadd dword ptr [esp + 0100h]
fstp dword ptr [esp + 090h]
fstp st(0)
fld dword ptr [esp + 0A0h]
fadd dword ptr [esp + 0104h]
fstp dword ptr [esp + 094h]
fld dword ptr [esp + 0A4h]
fadd dword ptr [esp + 0108h]
fstp dword ptr [esp + 098h]
call near ptr _ZmlRK7CMatrixRK7CVector
mov cl, byte ptr [esi + 036h]
and cl, 7
add esp, 0Ch
cmp cl, 3
je short loc_6c37f6
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6c37b2
add eax, 030h
jmp short loc_6c37b5
loc_6c37b2:
lea eax, [esi + 4]
loc_6c37b5:
fld dword ptr [esp + 0Ch]
fsub dword ptr [eax]
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 014h]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esp + 040h]
mov dword ptr [esp + 010Ch], edx
mov dword ptr [esp + 0110h], eax
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 0114h], ecx
loc_6c37f6:
lea ecx, [esp + 010Ch]
mov dword ptr [esp + 0114h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010Ch]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 0110h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 0114h]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 0CCh]
fxch st(1)
fmul dword ptr ds:[unk_858b34]
fstp dword ptr [esp + 09Ch]
fmul dword ptr ds:[unk_858b34]
fld dword ptr [esp + 0CCh]
fmul dword ptr ds:[unk_858b34]
fld dword ptr [esp + 09Ch]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 054h]
fxch st(1)
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 058h]
fadd dword ptr [esp + 074h]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
fld dword ptr [esp + 058h]
mov dword ptr [esp + 078h], edx
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 04Ch]
fadd dword ptr [esp + 068h]
mov dword ptr [esp + 07Ch], eax
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [esp + 080h], ecx
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
push 0
push 03F19999Ah
push 03F99999Ah
fmul dword ptr ds:[unk_858c7c]
push 0BF800000h
lea edx, [esp + 0B8h]
push edx
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 0120h]
push 0
lea eax, [esp + 090h]
fmul st(0), st(1)
fld dword ptr [esp + 0128h]
push eax
fmul st(0), st(2)
lea ecx, [esp + 028h]
push ecx
fstp dword ptr [esp + 054h]
fxch st(1)
fmul dword ptr [esp + 0134h]
fstp dword ptr [esp + 058h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr ds:[pWatersplashFx]
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
inc edi
cmp edi, ebx
mov dword ptr [esp + 01Ch], edi
jl near ptr loc_6c3720
loc_6c394b:
mov dl, byte ptr [esi + 036h]
and dl, 7
cmp dl, 3
pop ebx
jne near ptr loc_6c3adf
mov eax, dword ptr [esi + 014h]
add eax, 010h
mov edx, eax
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
push 0
push 0
push ecx
push eax
mov dword ptr [esp + 0B0h], edx
call near ptr _ZN8CGeneral21GetAngleBetweenPointsEffff
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push eax
call near ptr _ZN8CGeneral10LimitAngleEf
fadd dword ptr ds:[unk_85a994]
add esp, 014h
push 03F000000h
push 0
fstp dword ptr [esp + 01Ch]
push 03ECCCCCDh
push 03E4CCCCDh
push 03F800000h
push 03F800000h
push 03F800000h
lea ecx, [esp + 0E8h]
call near ptr _ZN11FxPrtMult_cC2Efffffff
mov eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esp + 050h], 0
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 0
je short loc_6c3a04
lea ecx, [eax + 010h]
mov edx, dword ptr [ecx]
mov dword ptr [esp + 01Ch], edx
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 020h], edx
fld dword ptr [esp + 020h]
mov dword ptr [esp + 024h], ecx
jmp short loc_6c3a18
loc_6c3a04:
fld dword ptr [esi + 010h]
mov dword ptr [esp + 024h], 0
fsin
fchs
fld dword ptr [esi + 010h]
fcos
loc_6c3a18:
test eax, eax
fxch st(1)
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858ee8]
je short loc_6c3a41
add eax, 030h
jmp short loc_6c3a44
loc_6c3a41:
lea eax, [esi + 4]
loc_6c3a44:
fadd dword ptr [eax + 8]
mov ecx, dword ptr [esi + 047Ch]
fld dword ptr [esp + 030h]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 02Ch]
fadd dword ptr [eax]
fstp dword ptr [esp + 8]
fstp dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
jne short loc_6c3adf
mov eax, dword ptr [esi + 0480h]
test eax, eax
je short loc_6c3a85
mov edx, dword ptr [eax + 090h]
mov dword ptr [esp + 010h], edx
jmp short loc_6c3a93
loc_6c3a85:
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
loc_6c3a93:
mov eax, dword ptr [esp + 014h]
push 0
push 03F19999Ah
push 03F99999Ah
push eax
lea ecx, [esp + 0DCh]
push ecx
mov ecx, dword ptr ds:[pWakeFx]
push 0
lea edx, [esp + 068h]
push edx
lea eax, [esp + 024h]
push eax
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
push 0
push 0
push 0
push 0
push 03F800000h
push 0
push 04Ch
lea ecx, [esi + 0138h]
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
loc_6c3adf:
push 0
push 0C2C80000h
push esi
mov ecx, offset AudioEngine
call near ptr sub_506f00
loc_6c3af1:
pop edi
pop esi
add esp, 0E0h
ret 02Ch
db 090h,090h,090h,090h
.text ends
end
