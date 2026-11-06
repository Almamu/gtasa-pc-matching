.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh:near
extern _ZN11FxPrtMult_cC2Efffffff:near
extern _ZN25CAEWaterCannonAudioEntity13SetSplashInfoE7CVectorf:near
extern _ZN25CAEWaterCannonAudioEntity15ClearSplashInfoEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _rand:near
extern g_blendDistInv_:byte
extern pSmokeII_3_expandFx:byte
extern pWatersplashFx:byte
extern unk_858b38:byte
extern unk_858b3c:byte
extern unk_858c4c:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_858fe8:byte
extern unk_859a44:byte
extern unk_864e10:byte
extern unk_872a64:byte
extern unk_b6f9ac:byte
extern unk_c80550:byte
extern unk_c80554:byte
extern unk_c80558:byte
extern unk_c80568:byte
extern unk_c80574:byte
extern unk_c80578:byte
extern unk_c8057c:byte
extern unk_c80598:byte
extern unk_c8059c:byte
extern unk_c805a0:byte
extern unk_c805bc:byte
extern unk_c805c0:byte
extern unk_c805c4:byte
extern unk_c805e0:byte
extern unk_c805e4:byte
extern unk_c805e8:byte
extern unk_c80604:byte
extern unk_c80608:byte
extern unk_c8060c:byte
extern unk_c80628:byte
extern unk_c8062c:byte
extern unk_c80630:byte
extern unk_c8064c:byte
extern unk_c80650:byte
extern unk_c80654:byte
extern unk_c80670:byte
extern unk_c80674:byte
extern unk_c80678:byte
extern unk_c80694:byte
extern unk_c80698:byte
extern unk_c8069c:byte
extern unk_c806b8:byte
extern unk_c806bc:byte
extern unk_c806c0:byte
extern unk_c806dc:byte
extern unk_c806e0:byte
extern unk_c806e4:byte
extern unk_c80700:byte
extern unk_c80718:byte
extern unk_c8c8ff:byte
public _ZN12CWaterCannon6RenderEv
public loc_728e3e
public loc_728e51
public loc_728e70
public loc_7290c2
public loc_729110
public loc_729440
public loc_729469
public loc_729546
public loc_729573
public loc_72957b
public loc_729597
public loc_7295a3
.text segment byte public use32 'CODE'
_ZN12CWaterCannon6RenderEv:
sub esp, 0D0h
mov eax, dword ptr ds:[_RwEngineInstance]
push ebx
push ebp
push esi
push edi
mov ebx, ecx
push 0
push 8
mov dword ptr [esp + 038h], ebx
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Ch
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Eh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 0
push 1
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 5
push 01Dh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
add esp, 040h
push 0
push 01Eh
call dword ptr [edx + 020h]
add esp, 8
call near ptr _rand
movsx edi, word ptr [ebx + 4]
and edi, 08000001Fh
jns short loc_728e3e
dec edi
or edi, 0FFFFFFE0h
inc edi
loc_728e3e:
lea esi, [edi - 1]
test si, si
mov dword ptr [esp + 01Ch], esi
jge short loc_728e51
add esi, 020h
mov dword ptr [esp + 01Ch], esi
loc_728e51:
lea ecx, [ebx + 032Ch]
mov byte ptr [esp + 017h], 0
mov byte ptr [esp + 016h], 0
call near ptr _ZN25CAEWaterCannonAudioEntity15ClearSplashInfoEv
mov dword ptr [esp + 02Ch], 0
mov edi, edi
loc_728e70:
mov al, byte ptr [esp + 016h]
test al, al
jne near ptr loc_7295a3
movsx ecx, di
mov al, byte ptr [ecx + ebx*1 + 030Ch]
test al, al
je near ptr loc_72957b
movsx eax, si
mov dl, byte ptr [eax + ebx*1 + 030Ch]
test dl, dl
je near ptr loc_72957b
lea edx, [eax + eax*2]
lea ecx, [ecx + ecx*2]
lea ebp, [ebx + ecx*4]
lea ebx, [ebx + edx*4]
fld dword ptr [ebx + 0Ch]
lea edi, [ebx + 0Ch]
fsub dword ptr [ebp + 0Ch]
lea esi, [ebp + 0Ch]
fstp dword ptr [esp + 058h]
mov eax, dword ptr [esp + 058h]
fld dword ptr [edi + 4]
mov dword ptr [esp + 064h], eax
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 05Ch]
fld dword ptr [edi + 8]
mov ecx, dword ptr [esp + 05Ch]
fsub dword ptr [esi + 8]
mov dword ptr [esp + 068h], ecx
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
mov edx, dword ptr [esp + 060h]
fmul dword ptr [esp + 058h]
mov dword ptr [esp + 06Ch], edx
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 05Ch]
faddp st(1), st(0)
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 060h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858fe8]
fnstsw ax
test ah, 5
jp near ptr loc_729573
mov al, byte ptr [esp + 017h]
test al, al
jne near ptr loc_7290c2
fld dword ptr [edi]
push offset unk_b6f9ac
fsub dword ptr [esi]
fstp dword ptr [esp + 074h]
mov eax, dword ptr [esp + 074h]
fld dword ptr [edi + 4]
mov dword ptr [esp + 068h], eax
fsub dword ptr [esi + 4]
lea eax, [esp + 068h]
push eax
fstp dword ptr [esp + 07Ch]
fld dword ptr [edi + 8]
mov ecx, dword ptr [esp + 07Ch]
fsub dword ptr [esi + 8]
mov dword ptr [esp + 070h], ecx
lea ecx, [esp + 0DCh]
push ecx
fstp dword ptr [esp + 084h]
mov edx, dword ptr [esp + 084h]
mov dword ptr [esp + 078h], edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 040h], edx
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 040h]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 048h], edx
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 048h]
add esp, 0Ch
mov byte ptr [esp + 017h], 1
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fsqrt
fdivr dword ptr ds:[g_blendDistInv_]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 03Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 03Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 040h]
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 044h]
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
lea ecx, [esp + 040h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 048h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 048h]
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 04Ch]
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 050h]
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
lea ecx, [esp + 04Ch]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 054h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 054h]
fmul dword ptr ds:[g_blendDistInv_]
fstp dword ptr [esp + 054h]
loc_7290c2:
movsx eax, word ptr [esp + 02Ch]
mov ecx, eax
imul ecx, eax
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_864e10]
fadd dword ptr ds:[unk_858b3c]
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_864e10]
fmul dword ptr ds:[unk_859a44]
fsubr dword ptr ds:[unk_859a44]
call near ptr __ftol2
shl eax, 018h
mov ecx, eax
or ecx, offset unk_c8c8ff
mov eax, offset unk_c80568
nop
loc_729110:
mov dword ptr [eax], ecx
add eax, 024h
cmp eax, offset unk_c80718
jl short loc_729110
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fld dword ptr [esi]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c80550]
fld dword ptr [esp + 038h]
fmul st(0), st(2)
fld dword ptr [ebp + 010h]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c80554]
fld dword ptr [esp + 03Ch]
fmul st(0), st(3)
fstp dword ptr [esp + 010h]
fld dword ptr [ebp + 014h]
fsub dword ptr [esp + 010h]
fstp dword ptr ds:[unk_c80558]
fld st(1)
fadd dword ptr [esi]
fstp dword ptr ds:[unk_c80574]
fld st(0)
fadd dword ptr [ebp + 010h]
fstp dword ptr ds:[unk_c80578]
fld dword ptr [esp + 010h]
fadd dword ptr [ebp + 014h]
fstp dword ptr ds:[unk_c8057c]
fld dword ptr [edi]
fsub st(0), st(2)
fstp dword ptr ds:[unk_c80598]
fld dword ptr [ebx + 010h]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c8059c]
fld dword ptr [ebx + 014h]
fsub dword ptr [esp + 010h]
fstp dword ptr ds:[unk_c805a0]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr ds:[unk_c805bc]
fadd dword ptr [ebx + 010h]
fstp dword ptr ds:[unk_c805c0]
fld dword ptr [esp + 010h]
fadd dword ptr [ebx + 014h]
fstp dword ptr ds:[unk_c805c4]
fld dword ptr [esp + 040h]
fmul st(0), st(1)
fld dword ptr [esi]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c805e0]
fld st(1)
fmul dword ptr [esp + 044h]
fld dword ptr [ebp + 010h]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c805e4]
fld st(2)
fmul dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
fld dword ptr [ebp + 014h]
fsub dword ptr [esp + 010h]
fstp dword ptr ds:[unk_c805e8]
fld st(1)
fadd dword ptr [esi]
fstp dword ptr ds:[unk_c80604]
fld st(0)
fadd dword ptr [ebp + 010h]
fstp dword ptr ds:[unk_c80608]
fld dword ptr [esp + 010h]
fadd dword ptr [ebp + 014h]
fstp dword ptr ds:[unk_c8060c]
fld dword ptr [edi]
fsub st(0), st(2)
fstp dword ptr ds:[unk_c80628]
fld dword ptr [ebx + 010h]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c8062c]
fld dword ptr [ebx + 014h]
fsub dword ptr [esp + 010h]
fstp dword ptr ds:[unk_c80630]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr ds:[unk_c8064c]
fadd dword ptr [ebx + 010h]
fstp dword ptr ds:[unk_c80650]
fld dword ptr [esp + 010h]
push 0
fadd dword ptr [ebx + 014h]
push 0
push 0
push 0
fstp dword ptr ds:[unk_c80654]
push 0
fld dword ptr [esp + 060h]
push 0
fmul st(0), st(1)
push 1
fld dword ptr [esi]
push 1
lea edx, [esp + 0A8h]
fsub st(0), st(1)
push edx
lea eax, [esp + 0B0h]
push eax
fstp dword ptr ds:[unk_c80670]
push esi
fld st(1)
push edi
fmul dword ptr [esp + 080h]
fld dword ptr [ebp + 010h]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c80674]
fxch st(2)
fmul dword ptr [esp + 084h]
fstp dword ptr [esp + 040h]
fld dword ptr [ebp + 014h]
fsub dword ptr [esp + 040h]
fstp dword ptr ds:[unk_c80678]
fld st(0)
fadd dword ptr [esi]
fstp dword ptr ds:[unk_c80694]
fxch st(1)
fld st(0)
fadd dword ptr [ebp + 010h]
fstp dword ptr ds:[unk_c80698]
fld dword ptr [esp + 040h]
fadd dword ptr [ebp + 014h]
fstp dword ptr ds:[unk_c8069c]
fld dword ptr [edi]
fsub st(0), st(2)
fstp dword ptr ds:[unk_c806b8]
fld dword ptr [ebx + 010h]
fsub st(0), st(1)
fstp dword ptr ds:[unk_c806bc]
fld dword ptr [ebx + 014h]
fsub dword ptr [esp + 040h]
fstp dword ptr ds:[unk_c806c0]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr ds:[unk_c806dc]
fadd dword ptr [ebx + 010h]
fstp dword ptr ds:[unk_c806e0]
fld dword ptr [esp + 040h]
fadd dword ptr [ebx + 014h]
fstp dword ptr ds:[unk_c806e4]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_729546
push 03E4CCCCDh
push 03F800000h
push 03F400000h
push 03E19999Ah
push 03F800000h
push 03F800000h
push 03F800000h
lea ecx, [esp + 0D4h]
call near ptr _ZN11FxPrtMult_cC2Efffffff
fld dword ptr [esp + 09Ch]
fmul dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 0A0h]
fmul dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0A4h]
fmul dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 028h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_872a64]
fadd dword ptr ds:[unk_858cc4]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_872a64]
fadd dword ptr ds:[unk_858cc4]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
xor esi, esi
mov dword ptr [esp + 010h], esi
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_872a64]
fadd dword ptr ds:[unk_858cc4]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858cc8]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858cc8]
fstp dword ptr [esp + 080h]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858cc8]
fstp dword ptr [esp + 084h]
jmp short loc_729440
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_729440:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
test eax, eax
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
jge short loc_729469
fadd dword ptr ds:[unk_858c54]
loc_729469:
fild dword ptr [esp + 010h]
push 0
push 03F19999Ah
push 03F99999Ah
fdiv st(0), st(1)
push 0BF800000h
lea ecx, [esp + 0C8h]
push ecx
mov ecx, dword ptr ds:[pWatersplashFx]
lea edx, [esp + 034h]
lea eax, [esp + 0A0h]
fstp dword ptr [esp + 02Ch]
mov edi, dword ptr [esp + 02Ch]
push edi
fstp st(0)
push edx
push eax
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
push 0
push 03F19999Ah
push 03F99999Ah
push 0BF800000h
lea ecx, [esp + 0C8h]
push ecx
mov ecx, dword ptr ds:[pSmokeII_3_expandFx]
push edi
lea edx, [esp + 094h]
push edx
lea eax, [esp + 0A8h]
push eax
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
inc esi
cmp esi, 2
mov dword ptr [esp + 010h], esi
jl near ptr loc_729440
fld dword ptr [esp + 028h]
mov edx, dword ptr [esp + 08Ch]
fmul dword ptr [esp + 028h]
mov eax, dword ptr [esp + 090h]
fld dword ptr [esp + 024h]
sub esp, 010h
fmul dword ptr [esp + 034h]
mov ecx, esp
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 0Ch]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 040h]
add ecx, 032Ch
call near ptr _ZN25CAEWaterCannonAudioEntity13SetSplashInfoE7CVectorf
mov byte ptr [esp + 016h], 1
loc_729546:
push 010h
push 0
push 0Ch
push offset unk_c80550
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_729573
push 012h
push offset unk_c80700
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_729573:
mov esi, dword ptr [esp + 01Ch]
mov ebx, dword ptr [esp + 030h]
loc_72957b:
mov edx, dword ptr [esp + 02Ch]
inc edx
mov edi, esi
dec esi
test si, si
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 01Ch], esi
jge short loc_729597
add esi, 020h
mov dword ptr [esp + 01Ch], esi
loc_729597:
cmp word ptr [esp + 02Ch], 01Fh
jl near ptr loc_728e70
loc_7295a3:
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 0
push 0Ch
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push 0Eh
call dword ptr [edx + 020h]
add esp, 018h
pop edi
pop esi
pop ebp
pop ebx
add esp, 0D0h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
