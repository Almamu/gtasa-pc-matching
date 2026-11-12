.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CPlaceable__SetPositionVector:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CTheScripts17bEnableCraneLowerE:byte
extern _ZN11CTheScripts17bEnableCraneRaiseE:byte
extern _ZN11CTheScripts19bEnableCraneReleaseE:byte
extern _ZN4CPad14CarGunJustDownEv:near
extern _ZN4CPad15GetCarGunUpDownEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CRope6RemoveEv:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CMatrix13ForceUpVectorE7CVector:near
extern _ZN7CMatrixC2ERKS_:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical15AddToMovingListEv:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __CIpow:near
extern _ZN6CRopes19PlayerControlsCraneE:byte
extern _eh_handler_557530:near
extern _max_0:near
extern MI_OBJECTFORMAGNOCRANE4:byte
extern MI_OBJECTFORBUILDINGSITECRANE1:byte
extern MI_DEAD_TIED_COP:byte
extern MI_QUARY_ROCK1:byte
extern MI_QUARY_ROCK2:byte
extern MI_QUARY_ROCK3:byte
extern MI_OBJECTFORMAGNOCRANE3:byte
extern MI_OBJECTFORMAGNOCRANE5:byte
extern MI_OBJECTFORMAGNOCRANE1:byte
extern MI_OBJECTFORMAGNOCRANE2:byte
extern MI_WONG_DISH:byte
extern _rand:near
extern fOne:byte
extern fZero:byte
extern sub_5073b0:near
extern sub_556030:near
extern sub_5561b0:near
extern unk_858a48:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858c14:byte
extern unk_858c20:byte
extern unk_858c24:byte
extern unk_858c58:byte
extern unk_858cdc:byte
extern unk_858fa0:byte
extern unk_858fcc:byte
extern unk_859a98:byte
extern unk_859b60:byte
extern unk_863e30:byte
extern unk_863e34:byte
extern unk_863e38:byte
extern unk_863e40:byte
extern unk_8cd734:byte
extern unk_8cd738:byte
extern unk_8cd73c:byte
extern unk_8cd898:byte
extern unk_8cd89c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN5CRope6UpdateEv
public loc_557578
public loc_55757d
public loc_55760c
public loc_55763b
public loc_557689
public loc_55769b
public loc_55769e
public loc_5576ad
public loc_5576e1
public loc_5577f7
public loc_5577fd
public loc_55792d
public loc_557957
public loc_557959
public loc_557966
public loc_55796f
public loc_557978
public loc_557981
public loc_557995
public loc_557a02
public loc_557a44
public loc_557a58
public loc_557aad
public loc_557aef
public loc_557b04
public loc_557b27
public loc_557b33
public loc_557b5c
public loc_557b60
public loc_557b7d
public loc_557b83
public loc_557b87
public loc_557ba4
public loc_557bc1
public loc_557bf1
public loc_557c27
public loc_557c34
public loc_557c4d
public loc_557c61
public loc_557c64
public loc_557cba
public loc_557ccf
public loc_557cfa
public loc_557cfd
public loc_557d52
public loc_557d82
public loc_557db2
public loc_557db5
public loc_557e3b
public loc_5580e2
public loc_558121
public loc_5581c1
public loc_5581ca
public loc_558207
public loc_558210
public loc_558219
public loc_558222
public loc_55822e
public loc_558254
public loc_558293
public loc_5582d4
public loc_5582eb
public loc_55832b
public loc_558332
public loc_55833c
public loc_558343
public loc_55835c
public loc_558375
public loc_5583ae
public loc_5583c7
public loc_5583f5
public loc_55848e
public loc_55849b
public loc_5584c6
public loc_55852d
public loc_558536
public loc_558599
public loc_5585a4
public loc_5585c0
public loc_55860c
public loc_55860f
public loc_558660
public loc_55866d
public loc_558735
public loc_558737
public loc_55873b
public loc_55876f
public loc_558796
public loc_55881f
public loc_55883a
public loc_558872
public loc_55887c
public loc_558893
public loc_5588aa
public loc_5588c1
public loc_5588e0
public loc_558961
public loc_5589d2
public loc_558a5c
public loc_558ae3
public loc_558b28
public loc_558b35
public loc_558bb6
public loc_558bc5
public loc_558c24
public loc_558c2c
public loc_558c2e
public loc_558c32
public loc_558ca1
public def_558324
public loc_558cc7
public loc_558cce
public jpt_558324
.text segment byte public use32 'CODE'
_ZN5CRope6UpdateEv:
push -1
push offset _eh_handler_557530
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0130h
fld qword ptr ds:[unk_863e40]
push ebx
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push ebp
push esi
mov esi, ecx
push edi
mov dword ptr [esp + 020h], esi
call near ptr __CIpow
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
fstp dword ptr [esp + 060h]
je short loc_557578
add eax, 030h
jmp short loc_55757d
loc_557578:
mov eax, offset unk_b6f02c
loc_55757d:
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax]
fsub dword ptr [esi]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_858a48]
fnstsw ax
test ah, 5
db 0Fh,08Ah,026h,017h,00h,00h ; jp 0x558cce
mov al, byte ptr [esi + 0327h]
test al, 1
jne short loc_55760c
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp ecx, dword ptr [esi + 0320h]
jbe short loc_55760c
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_863e38]
fsubr dword ptr [esi + 0188h]
fstp dword ptr [esi + 0188h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 0188h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 0184h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 0180h]
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
loc_55760c:
test al, 4
je short loc_55763b
mov edx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and dl, 7
cmp dl, 2
jne short loc_55763b
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esi + 4]
mov edx, dword ptr [esi]
push 0
push 0
push eax
push ecx
push edx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp dword ptr [esi + 0304h]
add esp, 014h
loc_55763b:
test byte ptr [esi + 0327h], 4
je short loc_5576ad
mov eax, dword ptr [esi + 0318h]
test eax, eax
je short loc_5576ad
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 2
je short loc_557689
movsx eax, word ptr [eax + 022h]
movzx edx, word ptr ds:[MI_OBJECTFORMAGNOCRANE1]
cmp eax, edx
je short loc_557689
movzx ecx, word ptr ds:[MI_OBJECTFORMAGNOCRANE2]
cmp eax, ecx
je short loc_557689
movzx edx, word ptr ds:[MI_OBJECTFORMAGNOCRANE3]
cmp eax, edx
je short loc_557689
movzx ecx, word ptr ds:[MI_OBJECTFORMAGNOCRANE5]
cmp eax, ecx
jne short loc_5576ad
loc_557689:
mov eax, dword ptr [esi + 0314h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_55769b
lea eax, [ecx + 030h]
jmp short loc_55769e
loc_55769b:
add eax, 4
loc_55769e:
fld dword ptr [eax + 8]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esi + 0304h]
loc_5576ad:
movzx eax, byte ptr [esi + 0324h]
inc eax
cmp eax, 020h
jge near ptr loc_55792d
fld dword ptr ds:[fOne]
mov ecx, dword ptr [esp + 020h]
fsub dword ptr [esp + 060h]
lea edx, [eax + eax*2]
mov ebx, 020h
lea esi, [ecx + edx*4 + 0184h]
fstp dword ptr [esp + 050h]
sub ebx, eax
loc_5576e1:
lea ebp, [esi - 0184h]
mov edx, ebp
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
lea edi, [esi - 4]
call near ptr _rand
and eax, 0Fh
sub eax, 8
mov dword ptr [esp + 034h], eax
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858cdc]
fadd dword ptr [edi]
fstp dword ptr [edi]
call near ptr _rand
and eax, 0Fh
sub eax, 8
mov dword ptr [esp + 034h], eax
fild dword ptr [esp + 034h]
mov eax, edi
fmul dword ptr ds:[unk_858cdc]
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr [esp + 060h]
fmul dword ptr [esi + 4]
fld dword ptr [esp + 060h]
fmul dword ptr [esi]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 060h]
fmul dword ptr [edi]
fstp dword ptr [esp + 08Ch]
fld dword ptr [esp + 050h]
fmul dword ptr [esi - 8]
fld dword ptr [esp + 050h]
fmul dword ptr [esi - 0Ch]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 050h]
fmul dword ptr [esi - 010h]
fstp dword ptr [esp + 074h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 074h]
fadd dword ptr [esp + 08Ch]
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [eax + 8], ecx
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858fcc]
fsubr dword ptr [esi - 017Ch]
fst dword ptr [esp + 010h]
fstp dword ptr [esi - 017Ch]
mov al, byte ptr [edx + 0327h]
test al, 4
je short loc_5577fd
mov eax, edx
fld dword ptr [eax + 0304h]
fadd dword ptr ds:[unk_858c24]
fld dword ptr [esp + 010h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5577f7
fstp st(0)
fld dword ptr [esp + 010h]
loc_5577f7:
fstp dword ptr [esi - 017Ch]
loc_5577fd:
fld dword ptr [esi - 017Ch]
mov ecx, dword ptr [esp + 020h]
fsub dword ptr [esi - 0188h]
mov edx, ebp
fst dword ptr [esp + 010h]
fld dword ptr [esi - 0180h]
fsub dword ptr [esi - 018Ch]
fld st(0)
fld dword ptr [ebp]
fsub dword ptr [esi - 0190h]
fst dword ptr [esp + 034h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
fstp st(0)
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fld dword ptr [esp + 010h]
fsqrt
fdivr dword ptr [ecx + 030Ch]
fld dword ptr [esp + 030h]
fmul st(0), st(1)
fstp dword ptr [esp + 030h]
fxch st(2)
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 080h]
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [esi - 0188h]
fld dword ptr [esp + 034h]
fadd dword ptr [esi - 018Ch]
fld dword ptr [esp + 080h]
fadd dword ptr [esi - 0190h]
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [edx + 8], eax
fld dword ptr [esi - 017Ch]
fsub dword ptr [esp + 02Ch]
fld dword ptr [esi - 0180h]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 030h]
fld dword ptr [ebp]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 068h]
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fst dword ptr [esp + 010h]
fmulp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 068h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [edi], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [edi + 4], edx
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [edi + 8], eax
add esi, 0Ch
dec ebx
jne near ptr loc_5576e1
loc_55792d:
mov edx, dword ptr [esp + 020h]
mov al, byte ptr [edx + 0325h]
cmp al, 1
je short loc_557957
cmp al, 2
je short loc_557957
cmp al, 4
je short loc_557959
cmp al, 5
je short loc_557957
cmp al, 7
je short loc_557957
cmp al, 6
je short loc_557957
cmp al, 3
db 0Fh,085h,04Ch,013h,00h,00h ; jne 0x558ca3
loc_557957:
cmp al, 4
loc_557959:
mov ecx, dword ptr ds:[_ZN6CRopes19PlayerControlsCraneE]
jne short loc_557966
cmp ecx, 1
je short loc_557995
loc_557966:
cmp al, 5
jne short loc_55796f
cmp ecx, 2
je short loc_557995
loc_55796f:
cmp al, 7
jne short loc_557978
cmp ecx, 3
je short loc_557995
loc_557978:
cmp al, 6
jne short loc_557981
cmp ecx, 4
je short loc_557995
loc_557981:
cmp al, 1
je near ptr loc_557b04
cmp al, 3
je short loc_557995
cmp al, 2
jne near ptr loc_557b87
loc_557995:
cmp al, 1
je near ptr loc_557b04
cmp al, 2
je near ptr loc_557b04
cmp al, 3
je near ptr loc_557b04
mov al, byte ptr ds:[_ZN11CTheScripts17bEnableCraneRaiseE]
test al, al
je near ptr loc_557a58
mov ecx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push 0
mov dword ptr [esp + 038h], ecx
call near ptr _ZN4CPad6GetPadEi
movsx edx, word ptr [eax + 01Ch]
mov esi, dword ptr [esp + 024h]
mov al, byte ptr [esi + 0325h]
mov dword ptr [esp + 034h], edx
add esp, 4
cmp al, 4
fild dword ptr [esp + 030h]
fmul dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858c14]
fstp dword ptr [esp + 010h]
je short loc_557a02
cmp al, 5
je short loc_557a02
cmp al, 7
je short loc_557a02
cmp al, 6
jne short loc_557a44
loc_557a02:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_557a44
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 031Ch]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 5
jp short loc_557a44
mov eax, dword ptr [esi + 0310h]
push 03F800000h
push 0
push eax
push 068h
mov ecx, offset AudioEngine
call near ptr sub_5073b0
loc_557a44:
fld dword ptr [esp + 010h]
mov edx, dword ptr [esp + 020h]
fadd dword ptr [esi + 031Ch]
fstp dword ptr [esi + 031Ch]
loc_557a58:
mov al, byte ptr ds:[_ZN11CTheScripts17bEnableCraneLowerE]
test al, al
je near ptr loc_557b87
mov ecx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push 0
mov dword ptr [esp + 038h], ecx
call near ptr _ZN4CPad6GetPadEi
movsx edx, word ptr [eax + 020h]
mov esi, dword ptr [esp + 024h]
mov al, byte ptr [esi + 0325h]
mov dword ptr [esp + 034h], edx
add esp, 4
cmp al, 4
fild dword ptr [esp + 030h]
fmul dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858c14]
fstp dword ptr [esp + 010h]
je short loc_557aad
cmp al, 5
je short loc_557aad
cmp al, 7
je short loc_557aad
cmp al, 6
jne short loc_557aef
loc_557aad:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_557aef
fld dword ptr [esi + 031Ch]
fsub dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne short loc_557aef
mov eax, dword ptr [esi + 0310h]
push 03F800000h
push 0
push eax
push 068h
mov ecx, offset AudioEngine
call near ptr sub_5073b0
loc_557aef:
fld dword ptr [esi + 031Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 031Ch]
jmp near ptr loc_557b83
loc_557b04:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad15GetCarGunUpDownEv
test ax, ax
jge short loc_557b27
mov cl, byte ptr ds:[_ZN11CTheScripts17bEnableCraneRaiseE]
test cl, cl
jne short loc_557b33
test ax, ax
loc_557b27:
jle short loc_557b5c
mov cl, byte ptr ds:[_ZN11CTheScripts17bEnableCraneLowerE]
test cl, cl
je short loc_557b5c
loc_557b33:
movsx ecx, ax
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr [esp + 020h]
fild dword ptr [esp + 030h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858c14]
fsubr dword ptr [ecx + 031Ch]
fstp dword ptr [ecx + 031Ch]
jmp short loc_557b60
loc_557b5c:
mov ecx, dword ptr [esp + 020h]
loc_557b60:
fld dword ptr [ecx + 031Ch]
fld dword ptr ds:[unk_863e34]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_557b7d
fstp st(0)
fld dword ptr ds:[unk_863e34]
loc_557b7d:
fstp dword ptr [ecx + 031Ch]
loc_557b83:
mov edx, dword ptr [esp + 020h]
loc_557b87:
fld dword ptr [edx + 031Ch]
fld dword ptr ds:[unk_858c58]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_557ba4
fstp st(0)
fld dword ptr ds:[unk_858c58]
loc_557ba4:
fst dword ptr [edx + 031Ch]
fld dword ptr ds:[unk_858c20]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_557bc1
fstp st(0)
fld dword ptr ds:[unk_858c20]
loc_557bc1:
mov esi, dword ptr [edx + 0318h]
fstp dword ptr [edx + 031Ch]
test esi, esi
lea ebp, [edx + 0318h]
mov dword ptr [esp + 060h], ebp
je short loc_557c34
cmp word ptr [esi + 022h], 01ACh
fld dword ptr [esi + 08Ch]
jne short loc_557bf1
fstp st(0)
fld dword ptr ds:[unk_859a98]
loc_557bf1:
fld dword ptr ds:[unk_8cd89c]
fmul dword ptr ds:[unk_863e30]
fmulp st(1), st(0)
fadd dword ptr ds:[unk_8cd898]
fld dword ptr ds:[unk_858b8c]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_557c27
fstp st(0)
mov dword ptr [esp + 010h], 03F000000h
mov byte ptr [esi + 0B8h], 0
jmp short loc_557c4d
loc_557c27:
fstp dword ptr [esp + 010h]
mov byte ptr [esi + 0B8h], 0
jmp short loc_557c4d
loc_557c34:
mov esi, dword ptr [edx + 0314h]
mov eax, dword ptr [esi + 01Ch]
mov edx, dword ptr ds:[unk_8cd898]
or eax, 1
mov dword ptr [esp + 010h], edx
mov dword ptr [esi + 01Ch], eax
loc_557c4d:
test esi, esi
je near ptr loc_5581ca
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_557c61
add eax, 030h
jmp short loc_557c64
loc_557c61:
lea eax, [esi + 4]
loc_557c64:
mov ebx, dword ptr [esp + 020h]
lea ecx, [esp + 024h]
push ecx
mov ecx, dword ptr [eax]
push 03DCCCCCDh
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, ebx
mov dword ptr [edx + 8], eax
call near ptr sub_5561b0
test al, al
je near ptr loc_558121
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_557cba
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 034h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [ecx + 038h], edx
jmp short loc_557ccf
loc_557cba:
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esi + 4], eax
mov dword ptr [esi + 8], ecx
mov dword ptr [esi + 0Ch], edx
loc_557ccf:
lea edi, [esi + 044h]
mov eax, edi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr [ebx + 0310h]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr [ecx + 014h]
test eax, eax
mov dword ptr [esp + 028h], edx
je short loc_557cfa
add eax, 030h
jmp short loc_557cfd
loc_557cfa:
lea eax, [ecx + 4]
loc_557cfd:
fld dword ptr [ebx + 8]
sub esp, 0Ch
fsub dword ptr [eax + 8]
mov edx, esp
fld dword ptr [ebx + 4]
fsub dword ptr [eax + 4]
fld dword ptr [ebx]
fsub dword ptr [eax]
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 8], eax
lea edx, [esp + 060h]
push edx
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov al, byte ptr [ebx + 0325h]
cmp al, 4
je short loc_557d52
cmp al, 5
je short loc_557d52
cmp al, 6
je short loc_557d52
cmp al, 7
jne short loc_557d82
loc_557d52:
mov dword ptr [esp + 014h], 0
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 0
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 0
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 054h], eax
mov dword ptr [esp + 058h], ecx
mov dword ptr [esp + 05Ch], edx
loc_557d82:
fld dword ptr [esp + 024h]
mov eax, dword ptr [esi + 014h]
test eax, eax
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 05Ch]
fstp dword ptr [esp + 02Ch]
je short loc_557db2
add eax, 030h
jmp short loc_557db5
loc_557db2:
lea eax, [esi + 4]
loc_557db5:
fld dword ptr [eax + 8]
lea ecx, [esp + 040h]
fsub dword ptr [ebx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ebx + 4]
fld dword ptr [eax]
fsub dword ptr [ebx]
fstp dword ptr [esp + 040h]
fstp dword ptr [esp + 044h]
fstp dword ptr [esp + 048h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 024h]
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 040h]
fmul st(0), st(2)
faddp st(1), st(0)
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fst dword ptr [esp + 050h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_557e3b
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 050h]
fsubp st(3), st(0)
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
fstp st(0)
fld dword ptr [esp + 02Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 02Ch]
fstp st(0)
loc_557e3b:
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 028h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 02Ch]
fsub dword ptr [edi + 8]
fstp dword ptr [esp + 050h]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 034h]
fsub dword ptr [edi]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 010h]
fld dword ptr [esp + 050h]
fmul st(0), st(1)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 064h]
fld st(1)
fmul st(0), st(1)
fstp dword ptr [esp + 068h]
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [edi + 8]
fld dword ptr [esp + 064h]
fadd dword ptr [edi + 4]
fld dword ptr [esp + 068h]
fadd dword ptr [edi]
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
mov dword ptr [edi], eax
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [edi + 4], ecx
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [esp + 050h]
mov dword ptr [edi + 8], edx
fmul dword ptr [esp + 010h]
mov eax, dword ptr [ebx + 0310h]
add eax, 044h
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 030h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 068h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 064h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 030h]
fld dword ptr [eax]
fsub dword ptr [esp + 068h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 8], ecx
cmp dword ptr [ebp], 0
je near ptr loc_5580e2
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esp + 0F0h]
call near ptr _ZN7CMatrixC2ERKS_
fld dword ptr [esp + 048h]
mov ecx, dword ptr [esi + 014h]
fchs
fld dword ptr [esp + 044h]
sub esp, 0Ch
fchs
mov edx, esp
fld dword ptr [esp + 04Ch]
mov dword ptr [esp + 0154h], 0
fchs
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CMatrix13ForceUpVectorE7CVector
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esp + 0A8h]
call near ptr _ZN7CMatrixC2ERKS_
fld dword ptr [esp + 0ECh]
fmul dword ptr ds:[unk_858c20]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0A4h]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0F0h]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0A8h]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax + 4]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0F4h]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0ACh]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax + 8]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0FCh]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0B4h]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax + 010h]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0100h]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0B8h]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax + 014h]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0104h]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0BCh]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
lea ecx, [esp + 0A4h]
fstp dword ptr [eax + 018h]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 010Ch]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0C4h]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax + 020h]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 0110h]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0C8h]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [eax + 024h]
mov esi, dword ptr [esi + 014h]
fld dword ptr [esp + 0114h]
fmul dword ptr ds:[unk_858c20]
fld dword ptr [esp + 0CCh]
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
fstp dword ptr [esi + 028h]
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 0ECh]
mov dword ptr [esp + 0148h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp short loc_558121
loc_5580e2:
fld dword ptr [esp + 040h]
sub esp, 0Ch
fchs
mov ecx, esp
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fld dword ptr [esp + 050h]
mov dword ptr [ecx], edx
fchs
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 054h]
mov eax, dword ptr [esp + 024h]
fchs
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esi + 014h]
call near ptr _ZN7CMatrix13ForceUpVectorE7CVector
loc_558121:
mov eax, dword ptr [ebp]
test eax, eax
je near ptr loc_5581ca
mov eax, dword ptr [eax + 014h]
mov ecx, dword ptr [ebx + 0314h]
mov ecx, dword ptr [ecx + 014h]
push eax
call near ptr _ZN7CMatrixaSERKS_
mov edx, dword ptr [ebp]
mov eax, dword ptr [ebx + 0314h]
add edx, 044h
mov ecx, dword ptr [edx]
add eax, 044h
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
mov eax, dword ptr [ebp]
movsx ecx, word ptr [eax + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [edx + 014h]
lea edx, [esp + 014h]
push edx
fld dword ptr [ecx + 014h]
mov dword ptr [esp + 018h], 0
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 01Ch], 0
mov eax, dword ptr [eax + 014h]
push eax
lea eax, [esp + 070h]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [eax + 8]
mov ecx, dword ptr [ebx + 0314h]
fld dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [eax]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_5581c1
fstp dword ptr [eax + 030h]
mov edx, dword ptr [ecx + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [ecx + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_5581ca
loc_5581c1:
fstp dword ptr [ecx + 4]
fstp dword ptr [ecx + 8]
fstp dword ptr [ecx + 0Ch]
loc_5581ca:
mov esi, dword ptr [esp + 020h]
lea ecx, [esi + 0174h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 044h], eax
cmp dword ptr [ebp], 0
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 048h], ecx
je near ptr loc_5582d4
mov al, byte ptr [esi + 0325h]
cmp al, 4
mov ecx, dword ptr ds:[_ZN6CRopes19PlayerControlsCraneE]
jne short loc_558207
cmp ecx, 1
je short loc_55822e
loc_558207:
cmp al, 5
jne short loc_558210
cmp ecx, 2
je short loc_55822e
loc_558210:
cmp al, 7
jne short loc_558219
cmp ecx, 3
je short loc_55822e
loc_558219:
cmp al, 6
jne short loc_558222
cmp ecx, 4
je short loc_55822e
loc_558222:
cmp al, 1
je short loc_55822e
cmp al, 3
je short loc_55822e
cmp al, 2
jne short loc_558254
loc_55822e:
mov al, byte ptr ds:[_ZN11CTheScripts19bEnableCraneReleaseE]
test al, al
je short loc_558254
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad14CarGunJustDownEv
test ax, ax
je short loc_558254
mov ecx, esi
call near ptr sub_556030
loc_558254:
mov eax, dword ptr [ebp]
test eax, eax
je short loc_558293
mov ecx, dword ptr [eax + 040h]
test ecx, 020000000h
je short loc_558293
mov edi, ecx
and edi, 0FDFFFFFFh
mov dword ptr [eax + 040h], edi
mov eax, dword ptr [ebp]
and dword ptr [eax + 040h], 07FFFFFFFh
mov eax, dword ptr [esi + 0314h]
mov dword ptr [ebp], 0
or dword ptr [eax + 01Ch], 1
mov byte ptr [esi + 0326h], 03Ch
loc_558293:
mov eax, dword ptr [ebp]
test eax, eax
db 0Fh,084h,05h,0Ah,00h,00h ; je 0x558ca3
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
db 0Fh,085h,0F6h,09h,00h,00h ; jne 0x558ca3
cmp dword ptr [eax + 0594h], 9
db 0Fh,085h,0E9h,09h,00h,00h ; jne 0x558ca3
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
db 0Fh,084h,0DBh,09h,00h,00h ; je 0x558ca3
mov ecx, esi
call near ptr sub_556030
db 0E9h,0CFh,09h,00h,00h ; jmp 0x558ca3
loc_5582d4:
mov al, byte ptr [esi + 0326h]
test al, al
je short loc_5582eb
dec al
mov byte ptr [esi + 0326h], al
db 0E9h,0B8h,09h,00h,00h ; jmp 0x558ca3
loc_5582eb:
movzx eax, byte ptr [esi + 0325h]
dec eax
cmp eax, 6
mov byte ptr [esp + 04Fh], 0
mov byte ptr [esp + 03Dh], 0
mov byte ptr [esp + 04Eh], 0
mov byte ptr [esp + 03Eh], 0
mov byte ptr [esp + 03Bh], 0
mov byte ptr [esp + 03Ah], 0
mov byte ptr [esp + 03Ch], 0
mov byte ptr [esp + 03Fh], 0
db 0Fh,087h,07Fh,09h,00h,00h ; ja 0x558ca3
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x558ce8]
dd offset jpt_558324
loc_55832b:
mov byte ptr [esp + 03Dh], 1
jmp short loc_55835c
loc_558332:
mov byte ptr [esp + 04Eh], 1
jmp near ptr loc_55876f
loc_55833c:
mov byte ptr [esp + 03Eh], 1
jmp short loc_55835c
loc_558343:
mov byte ptr [esp + 03Bh], 1
mov byte ptr [esp + 03Ah], 1
mov byte ptr [esp + 03Ch], 1
mov byte ptr [esp + 03Fh], 1
mov byte ptr [esp + 04Fh], 1
loc_55835c:
mov ebx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov edi, dword ptr [ebx + 8]
test edi, edi
je near ptr loc_55873b
mov ebp, edi
imul ebp, ebp, 0A18h
loc_558375:
mov eax, dword ptr [ebx + 4]
mov cl, byte ptr [edi + eax*1 - 1]
dec edi
sub ebp, 0A18h
test cl, cl
js near ptr loc_55848e
mov esi, dword ptr [ebx]
add esi, ebp
je near ptr loc_55848e
mov eax, dword ptr [esi + 0594h]
test eax, eax
je short loc_5583c7
cmp eax, 9
jne short loc_5583ae
mov ecx, dword ptr [esi + 0460h]
test ecx, ecx
je short loc_5583c7
loc_5583ae:
cmp eax, 1
je short loc_5583c7
mov ax, word ptr [esi + 022h]
cmp ax, 01D9h
je short loc_5583c7
cmp ax, 021Bh
jne near ptr loc_55848e
loc_5583c7:
test dword ptr [esi + 040h], 020000000h
jne near ptr loc_55848e
test byte ptr [esi + 042Dh], 010h
je near ptr loc_55848e
mov al, byte ptr [esp + 04Fh]
test al, al
je short loc_5583f5
cmp word ptr [esi + 022h], 0234h
jne near ptr loc_55848e
loc_5583f5:
test byte ptr [esi + 04A8h], 060h
jne near ptr loc_55848e
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
lea ecx, [esp + 014h]
push ecx
fld dword ptr [eax + 014h]
mov eax, dword ptr [esi + 014h]
push eax
lea edx, [esp + 070h]
push edx
fstp dword ptr [esp + 028h]
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], ecx
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 04Ch]
mov dword ptr [esp + 034h], edx
fld dword ptr [esp + 034h]
mov dword ptr [esp + 038h], eax
fsub dword ptr [esp + 050h]
add esp, 0Ch
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 048h]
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
fcomp dword ptr ds:[unk_858fa0]
fnstsw ax
test ah, 5
jnp short loc_55849b
loc_55848e:
test edi, edi
jne near ptr loc_558375
jmp near ptr loc_558737
loc_55849b:
mov edi, dword ptr [esp + 060h]
push edi
mov ecx, esi
mov dword ptr [edi], esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr [edi]
or dword ptr [eax + 040h], 080000000h
mov al, byte ptr [esi + 036h]
mov cl, al
and cl, 0F8h
cmp cl, 010h
jne short loc_5584c6
and al, 7
or al, 018h
mov byte ptr [esi + 036h], al
loc_5584c6:
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [edi]
fld dword ptr [ecx + 014h]
lea ecx, [esp + 014h]
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 018h], 0
mov eax, dword ptr [edx + 014h]
push ecx
push eax
lea edx, [esp + 070h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [eax + 4]
mov ecx, dword ptr [edx + 0314h]
fld dword ptr [eax]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
test eax, eax
je short loc_55852d
fstp dword ptr [eax + 030h]
mov eax, dword ptr [ecx + 014h]
fstp dword ptr [eax + 034h]
mov ecx, dword ptr [ecx + 014h]
fstp dword ptr [ecx + 038h]
jmp short loc_558536
loc_55852d:
fstp dword ptr [ecx + 4]
fstp dword ptr [ecx + 8]
fstp dword ptr [ecx + 0Ch]
loc_558536:
fld dword ptr [esp + 048h]
mov eax, dword ptr [edx + 0314h]
fsub dword ptr [esp + 02Ch]
mov ecx, dword ptr [eax + 01Ch]
and ecx, 0FFFFFFFEh
mov dword ptr [eax + 01Ch], ecx
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_558735
fld dword ptr ds:[fOne]
fdiv dword ptr [edx + 0308h]
fxch st(1)
fmul st(0), st(1)
fsubr dword ptr [edx + 031Ch]
fxch st(1)
fmul dword ptr [edx + 030Ch]
fsubp st(1), st(0)
fcom dword ptr ds:[unk_858c58]
fst dword ptr [edx + 031Ch]
fnstsw ax
test ah, 041h
je short loc_558599
fstp st(0)
fld dword ptr ds:[unk_858c58]
loc_558599:
fstp dword ptr [edx + 031Ch]
jmp near ptr loc_558737
loc_5585a4:
mov ebp, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edi, dword ptr [ebp + 8]
test edi, edi
je near ptr def_558324
mov ebx, edi
imul ebx, ebx, 07C4h
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5585c0:
mov edx, dword ptr [ebp + 4]
mov al, byte ptr [edi + edx*1 - 1]
dec edi
sub ebx, 07C4h
test al, al
js near ptr loc_558660
mov esi, dword ptr [ebp]
add esi, ebx
je near ptr loc_558660
cmp dword ptr [esi + 0530h], 037h
je short loc_558660
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_558660
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne short loc_558660
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_55860c
add eax, 030h
jmp short loc_55860f
loc_55860c:
lea eax, [esi + 4]
loc_55860f:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 040h]
mov dword ptr [esp + 018h], edx
fld dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], eax
fsub dword ptr [esp + 044h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 048h]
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
fcomp dword ptr ds:[unk_858fa0]
fnstsw ax
test ah, 5
jnp short loc_55866d
loc_558660:
test edi, edi
jne near ptr loc_5585c0
jmp near ptr def_558324
loc_55866d:
mov edi, dword ptr [esp + 060h]
push edi
mov ecx, esi
mov dword ptr [edi], esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr [edi]
or dword ptr [eax + 040h], 080000000h
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [edi]
lea edx, [esp + 014h]
fld dword ptr [eax + 014h]
mov dword ptr [esp + 014h], 0
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], 0
mov eax, dword ptr [ecx + 014h]
push edx
push eax
lea eax, [esp + 070h]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov esi, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esi + 0314h]
add esp, 0Ch
push eax
call near ptr CPlaceable__SetPositionVector
fld dword ptr [esp + 048h]
mov eax, dword ptr [esi + 0314h]
fsub dword ptr [esp + 02Ch]
mov ecx, dword ptr [eax + 01Ch]
and ecx, 0FFFFFFFEh
fcom dword ptr ds:[fZero]
mov dword ptr [eax + 01Ch], ecx
fnstsw ax
test ah, 041h
jne near ptr loc_558ca1
fld dword ptr ds:[fOne]
push 03C23D70Ah
fdiv dword ptr [esi + 0308h]
push ecx
fxch st(1)
fmul st(0), st(1)
fsubr dword ptr [esi + 031Ch]
fxch st(1)
fmul dword ptr [esi + 030Ch]
fsubp st(1), st(0)
fstp dword ptr [esp]
call near ptr _max_0
fstp dword ptr [esi + 031Ch]
add esp, 8
jmp near ptr def_558324
loc_558735:
fstp st(0)
loc_558737:
mov ebp, dword ptr [esp + 060h]
loc_55873b:
mov al, byte ptr [esp + 03Dh]
test al, al
jne short loc_55876f
mov al, byte ptr [esp + 03Eh]
test al, al
jne short loc_55876f
mov al, byte ptr [esp + 03Bh]
test al, al
jne short loc_55876f
mov al, byte ptr [esp + 03Ah]
test al, al
jne short loc_55876f
mov al, byte ptr [esp + 03Ch]
test al, al
jne short loc_55876f
mov al, byte ptr [esp + 03Fh]
test al, al
je near ptr def_558324
loc_55876f:
cmp dword ptr [ebp], 0
jne near ptr def_558324
mov edx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov ebx, dword ptr [edx + 8]
test ebx, ebx
mov dword ptr [esp + 030h], edx
je near ptr def_558324
mov ecx, ebx
imul ecx, ecx, 019Ch
loc_558796:
mov eax, dword ptr [edx + 4]
dec ebx
sub ecx, 019Ch
test byte ptr [ebx + eax*1], 080h
mov dword ptr [esp + 064h], ecx
jne near ptr loc_558b28
mov esi, dword ptr [edx]
add esi, ecx
je near ptr loc_558b28
test dword ptr [esi + 0140h], 040000h
je near ptr loc_558b28
mov al, byte ptr [esp + 03Dh]
test al, al
je short loc_55881f
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[MI_OBJECTFORMAGNOCRANE1]
cmp eax, edi
je near ptr loc_5588e0
movzx edi, word ptr ds:[MI_OBJECTFORMAGNOCRANE2]
cmp eax, edi
je near ptr loc_5588e0
movzx edi, word ptr ds:[MI_OBJECTFORMAGNOCRANE3]
cmp eax, edi
je near ptr loc_5588e0
movzx edi, word ptr ds:[MI_OBJECTFORMAGNOCRANE4]
cmp eax, edi
je near ptr loc_5588e0
movzx edi, word ptr ds:[MI_OBJECTFORMAGNOCRANE5]
cmp eax, edi
je near ptr loc_5588e0
loc_55881f:
mov al, byte ptr [esp + 04Eh]
test al, al
je short loc_55883a
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[MI_OBJECTFORBUILDINGSITECRANE1]
cmp eax, edi
je near ptr loc_5588e0
loc_55883a:
mov al, byte ptr [esp + 03Eh]
test al, al
je short loc_55887c
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[MI_QUARY_ROCK1]
cmp eax, edi
je short loc_558872
movzx edi, word ptr ds:[MI_QUARY_ROCK2]
cmp eax, edi
je short loc_558872
movzx edi, word ptr ds:[MI_QUARY_ROCK3]
cmp eax, edi
je short loc_558872
movzx edi, word ptr ds:[MI_DEAD_TIED_COP]
cmp eax, edi
jne short loc_55887c
loc_558872:
mov edi, dword ptr [esi + 0FCh]
test edi, edi
je short loc_5588e0
loc_55887c:
mov al, byte ptr [esp + 03Bh]
test al, al
je short loc_558893
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[MI_WONG_DISH]
cmp eax, edi
je short loc_5588e0
loc_558893:
mov al, byte ptr [esp + 03Ah]
test al, al
je short loc_5588aa
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[unk_8cd734]
cmp eax, edi
je short loc_5588e0
loc_5588aa:
mov al, byte ptr [esp + 03Ch]
test al, al
je short loc_5588c1
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[unk_8cd738]
cmp eax, edi
je short loc_5588e0
loc_5588c1:
mov al, byte ptr [esp + 03Fh]
test al, al
je near ptr loc_558b28
movsx eax, word ptr [esi + 022h]
movzx edi, word ptr ds:[unk_8cd73c]
cmp eax, edi
jne near ptr loc_558b28
loc_5588e0:
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
fld dword ptr [edx + 014h]
mov eax, dword ptr [esi + 014h]
lea ecx, [esp + 014h]
push ecx
push eax
lea edx, [esp + 070h]
fstp dword ptr [esp + 024h]
push edx
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], ecx
movzx ecx, word ptr ds:[MI_OBJECTFORMAGNOCRANE1]
mov dword ptr [esp + 038h], eax
movsx eax, word ptr [esi + 022h]
add esp, 0Ch
xor edi, edi
cmp eax, ecx
mov dword ptr [esp + 028h], edx
je short loc_558961
movzx edx, word ptr ds:[MI_OBJECTFORMAGNOCRANE2]
cmp eax, edx
je short loc_558961
movzx ecx, word ptr ds:[MI_OBJECTFORMAGNOCRANE3]
cmp eax, ecx
je short loc_558961
movzx edx, word ptr ds:[MI_OBJECTFORMAGNOCRANE5]
cmp eax, edx
jne near ptr loc_558ae3
loc_558961:
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [eax + 014h]
fld dword ptr [ecx + 014h]
mov eax, dword ptr [esi + 014h]
lea edx, [esp + 080h]
push edx
push eax
lea ecx, [esp + 05Ch]
fchs
push ecx
fstp dword ptr [esp + 094h]
mov dword ptr [esp + 08Ch], 0
mov dword ptr [esp + 090h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [esp + 068h]
fcomp dword ptr [esp + 038h]
add esp, 0Ch
fnstsw ax
test ah, 041h
jne short loc_5589d2
mov edx, dword ptr [esp + 054h]
mov eax, dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
mov edi, 2
loc_5589d2:
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [eax + 014h]
mov eax, dword ptr [esi + 014h]
lea edx, [esp + 08Ch]
fld dword ptr [ecx + 014h]
push edx
push eax
lea eax, [esp + 013Ch]
push eax
fstp dword ptr [esp + 098h]
mov dword ptr [esp + 09Ch], 0
mov dword ptr [esp + 0A0h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, eax
mov edx, eax
mov eax, dword ptr [edx]
mov dword ptr [esp + 060h], eax
mov eax, dword ptr [edx + 4]
mov dword ptr [esp + 064h], eax
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 068h], edx
fld dword ptr [esp + 068h]
fcomp dword ptr [esp + 038h]
add esp, 0Ch
fnstsw ax
test ah, 041h
jne short loc_558a5c
mov eax, dword ptr [ecx]
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 024h], eax
mov eax, dword ptr [ecx + 8]
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
mov edi, 3
loc_558a5c:
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
lea ecx, [esp + 074h]
push ecx
fld dword ptr [eax + 014h]
mov eax, dword ptr [esi + 014h]
push eax
lea edx, [esp + 0A0h]
push edx
fchs
mov dword ptr [esp + 084h], 0
fstp dword ptr [esp + 080h]
mov dword ptr [esp + 088h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, eax
mov edx, dword ptr [eax]
mov dword ptr [esp + 060h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 064h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 068h], eax
fld dword ptr [esp + 068h]
fcomp dword ptr [esp + 038h]
add esp, 0Ch
fnstsw ax
test ah, 041h
jne short loc_558ae3
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
mov edi, 1
loc_558ae3:
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 040h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 044h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 048h]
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
fcomp dword ptr ds:[unk_858fa0]
fnstsw ax
test ah, 5
jnp short loc_558b35
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 030h]
loc_558b28:
test ebx, ebx
jne near ptr loc_558796
jmp near ptr def_558324
loc_558b35:
push ebp
mov ecx, esi
mov dword ptr [ebp], esi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr [ebp]
or dword ptr [eax + 040h], 080000000h
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [ebp]
fld dword ptr [ecx + 014h]
lea ecx, [esp + 074h]
fstp dword ptr [esp + 07Ch]
mov dword ptr [esp + 074h], 0
mov dword ptr [esp + 078h], 0
mov eax, dword ptr [edx + 014h]
push ecx
push eax
lea edx, [esp + 0A0h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov esi, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esi + 0314h]
add esp, 0Ch
push eax
call near ptr CPlaceable__SetPositionVector
mov eax, dword ptr [esi + 0314h]
and dword ptr [eax + 01Ch], 0FFFFFFFEh
mov ecx, dword ptr [ebp]
mov eax, dword ptr [ecx + 01Ch]
test al, 4
jne short loc_558bb6
test eax, 040000h
je short loc_558bc5
loc_558bb6:
mov eax, dword ptr [ecx]
push 0
call dword ptr [eax + 010h]
mov ecx, dword ptr [ebp]
call near ptr _ZN9CPhysical15AddToMovingListEv
loc_558bc5:
fld dword ptr [esp + 048h]
mov eax, dword ptr [ebp]
fsub dword ptr [esp + 02Ch]
mov ecx, dword ptr [eax + 040h]
or ecx, 02000000h
mov dword ptr [eax + 040h], ecx
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_558c2c
fld dword ptr ds:[fOne]
fdiv dword ptr [esi + 0308h]
fxch st(1)
fmul st(0), st(1)
fsubr dword ptr [esi + 031Ch]
fxch st(1)
fmul dword ptr [esi + 030Ch]
fsubp st(1), st(0)
fcom dword ptr ds:[unk_858c58]
fst dword ptr [esi + 031Ch]
fnstsw ax
test ah, 041h
je short loc_558c24
fstp st(0)
fld dword ptr ds:[unk_858c58]
loc_558c24:
fstp dword ptr [esi + 031Ch]
jmp short loc_558c2e
loc_558c2c:
fstp st(0)
loc_558c2e:
test edi, edi
jle short def_558324
loc_558c32:
mov ecx, dword ptr [ebp]
mov eax, dword ptr [ecx + 014h]
mov edx, eax
mov ecx, dword ptr [edx]
mov dword ptr [esp + 014h], ecx
fld dword ptr [esp + 014h]
mov ecx, dword ptr [edx + 4]
fchs
mov edx, dword ptr [edx + 8]
fstp dword ptr [esp + 054h]
mov dword ptr [esp + 018h], ecx
fld dword ptr [esp + 018h]
lea ecx, [eax + 020h]
fchs
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [ecx]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
mov edx, dword ptr [ebp]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [esp + 054h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 058h]
add eax, 020h
fchs
dec edi
mov dword ptr [eax], ecx
fstp dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
jne short loc_558c32
jmp short def_558324
loc_558ca1:
fstp st(0)
def_558324:
mov esi, dword ptr [esp + 020h]
test byte ptr [esi + 0327h], 1
jne short loc_558cc7
fld dword ptr [esi + 8]
fcomp dword ptr ds:[unk_859b60]
fnstsw ax
test ah, 5
jp short loc_558cc7
mov ecx, esi
call near ptr _ZN5CRope6RemoveEv
loc_558cc7:
and byte ptr [esi + 0327h], 0FEh
loc_558cce:
mov ecx, dword ptr [esp + 0140h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 013Ch
ret
nop
jpt_558324:
dd offset loc_55835c
dd offset loc_5585a4
dd offset loc_558343
dd offset loc_55832b
dd offset def_558324
dd offset loc_55833c
dd offset loc_558332
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
