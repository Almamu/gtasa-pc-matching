.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Sub:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN10CExplosion22m_ExplosionAudioEntityE:byte
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10FxSystem_c11PlayAndKillEv:near
extern _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN12CFireManager9StartFireE7CVectorfhP7CEntityjah:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN4CPad19StartShake_DistanceEshfff:near
extern _ZN4CPad6GetPadEi:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN6CStats13IncrementStatEtf:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld16TriggerExplosionERK7CVectorffP7CEntityS4_bf:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN7CCamera8CamShakeEffff:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf:near
extern __ftol2:near
extern _rand:near
extern gpShadowHeliTex:byte
extern aExplosion_larg:byte
extern aExplosion_medi:byte
extern aExplosion_molo:byte
extern aExplosion_smal:byte
extern aExplosion_tiny:byte
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern gFireManager:byte
extern g_InterestingEvents:byte
extern g_blendDist_:byte
extern g_fxMan:byte
extern sub_4dcbe0:near
extern unk_85862c:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_858c80:byte
extern unk_858c98:byte
extern unk_858cc4:byte
extern unk_858ce8:byte
extern unk_858f48:byte
extern unk_859000:byte
extern unk_872820:byte
extern unk_872b68:byte
extern unk_872b6c:byte
extern unk_b7ced8:byte
extern unk_b7cee0:byte
extern unk_c88950:byte
extern unk_c88978:byte
extern unk_c89138:byte
public _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh
public loc_736a95
public loc_736aa5
public loc_736ab7
public loc_736ac0
public loc_736b07
public loc_736b15
public loc_736b25
public loc_736b35
public loc_736b50
public loc_736b6c
public loc_736c0d
public loc_736c35
public loc_736c38
public loc_736c51
public loc_736c60
public loc_736c6e
public loc_736c87
public loc_736cc2
public loc_736cc5
public loc_736cea
public loc_736cf9
public loc_736d00
public loc_736d19
public loc_736d58
public loc_736d5a
public loc_736d97
public loc_736dc8
public loc_736dcb
public loc_736de8
public loc_736df1
public loc_736e1f
public loc_736e2e
public loc_736e38
public loc_736e51
public loc_736e6e
public loc_736ea2
public loc_736eaa
public loc_736eb9
public loc_736ec7
public loc_736ee0
public loc_736f09
public loc_736f68
public loc_736f77
public loc_736f85
public loc_736f9e
public loc_736faf
public loc_736fb2
public loc_736fd7
public loc_736fe6
public loc_736ff0
public loc_737009
public loc_73703b
public loc_73704a
public loc_737054
public loc_73706d
public loc_737077
public loc_73709c
public loc_7370ab
public loc_7370b5
public loc_7370ce
public loc_7370d1
public loc_73710c
public loc_73711f
public loc_73712e
public loc_73713c
public loc_737155
public loc_737193
public loc_7371a6
public loc_7371b5
public loc_7371c3
public loc_7371dc
public loc_73720b
public loc_73720e
public loc_73722b
public loc_737234
public loc_737239
public loc_737252
public loc_737265
public loc_73726c
public loc_737283
public loc_7372ab
public loc_7372b5
public loc_7372bb
public loc_7372d4
public loc_737345
public loc_7373df
public loc_7373ec
public loc_73741d
public loc_737422
public loc_7374ba
public loc_7374be
public loc_7374e4
public loc_7374e8
public loc_737506
public loc_73752e
public loc_73753b
public loc_7375b6
public loc_7375c0
public loc_7375c4
public loc_7375d0
public loc_737604
public loc_737610
.text segment byte public use32 'CODE'
_ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh:
sub esp, 01Ch
push ebx
push ebp
push esi
push edi
xor ebx, ebx
push -1
mov byte ptr [esp + 017h], bl
call near ptr _Z13FindPlayerPedi
mov ebp, dword ptr [esp + 038h]
add esp, 4
cmp ebp, eax
jne short loc_736a95
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul eax, eax, 0190h
add dword ptr [eax + unk_b7ced8], 5
fld dword ptr [eax + unk_b7cee0]
fadd dword ptr ds:[unk_858f48]
fstp dword ptr [eax + unk_b7cee0]
loc_736a95:
mov al, byte ptr ds:[unk_c88978]
xor esi, esi
test al, al
je short loc_736ac0
mov eax, offset unk_c88978
loc_736aa5:
cmp eax, offset unk_c89138
jge short loc_736ab7
mov cl, byte ptr [eax + 07Ch]
add eax, 07Ch
inc esi
test cl, cl
jne short loc_736aa5
loc_736ab7:
cmp esi, 010h
db 0Fh,084h,04h,0Bh,00h,00h ; je 0x7375c4
loc_736ac0:
mov eax, dword ptr [esp + 038h]
imul esi, esi, 07Ch
mov ecx, dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 040h]
add esi, offset unk_c88950
mov dword ptr [esi], eax
lea eax, [esi + 4]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esi + 018h]
cmp ecx, ebx
lea edi, [esi + 018h]
mov eax, 03F800000h
mov dword ptr [esi + 010h], eax
mov dword ptr [esi + 034h], ebx
mov dword ptr [esi + 038h], ebx
mov dword ptr [esi + 024h], eax
je short loc_736b07
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_736b07:
cmp ebp, ebx
mov dword ptr [edi], ebp
je short loc_736b15
push edi
mov ecx, ebp
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_736b15:
mov ecx, dword ptr [esi + 01Ch]
cmp ecx, ebx
lea edi, [esi + 01Ch]
je short loc_736b25
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_736b25:
mov ecx, dword ptr [esp + 030h]
cmp ecx, ebx
mov dword ptr [edi], ecx
je short loc_736b35
push edi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_736b35:
mov dl, byte ptr [esp + 04Ch]
xor edi, edi
mov byte ptr [esi + 028h], 1
mov byte ptr [esi + 029h], 1
mov byte ptr [esi + 02Ah], dl
mov dword ptr [esi + 03Ch], edi
lea ebp, [esi + 064h]
lea ebx, [esi + 044h]
nop
loc_736b50:
test edi, edi
je short loc_736b6c
call near ptr _rand
cmp eax, 03FFFh
jl short loc_736b6c
mov dword ptr [ebp], 0
jmp near ptr loc_736c0d
loc_736b6c:
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [ebx - 4]
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [ebx]
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858c98]
fadd dword ptr ds:[unk_858cc4]
fstp dword ptr [ebx + 4]
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858ce8]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [ebp]
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_85862c]
fadd dword ptr ds:[g_blendDist_]
fstp dword ptr [ebp + 0Ch]
loc_736c0d:
inc edi
add ebp, 4
add ebx, 0Ch
cmp edi, 3
jl near ptr loc_736b50
mov eax, dword ptr [esp + 048h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
xor edx, edx
cmp eax, edx
je short loc_736c35
lea edi, [ecx + eax*1]
mov dword ptr [esi + 030h], edi
jmp short loc_736c38
loc_736c35:
mov dword ptr [esi + 030h], edx
loc_736c38:
mov edi, dword ptr [esp + 038h]
cmp edi, 0Ch
mov ebx, 041200000h
db 0Fh,087h,022h,06h,00h,00h ; ja 0x73726c
db 0FFh,024h,0BDh ; jmp dword ptr [edi*4 + 0x7375d0]
dd offset loc_7375d0
loc_736c51:
cmp byte ptr [esp + 054h], 0
je short loc_736c60
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_736c6e
loc_736c60:
mov dword ptr [esi + 010h], 041100000h
mov dword ptr [esi + 034h], 043960000h
loc_736c6e:
lea eax, [ecx + eax*1 + 02EEh]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_736c87
fadd dword ptr ds:[unk_858c54]
loc_736c87:
mov eax, dword ptr [esp + 030h]
fstp dword ptr [esi + 020h]
cmp eax, edx
mov dword ptr [esi + 014h], 03F000000h
je near ptr loc_737193
mov ecx, dword ptr [eax + 018h]
cmp ecx, edx
je near ptr loc_73726c
mov edi, dword ptr [ecx + 4]
add edi, 010h
cmp edi, edx
je near ptr loc_73726c
mov ecx, dword ptr [eax + 014h]
cmp ecx, edx
je short loc_736cc2
lea eax, [ecx + 030h]
jmp short loc_736cc5
loc_736cc2:
add eax, 4
loc_736cc5:
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 028h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push 0
push edi
lea eax, [esp + 028h]
push eax
push offset aExplosion_smal
jmp near ptr loc_737239
loc_736cea:
cmp byte ptr [esp + 054h], 0
mov dword ptr [esi + 034h], edx
je short loc_736cf9
mov dword ptr [esi + 010h], edx
jmp short loc_736d00
loc_736cf9:
mov dword ptr [esi + 010h], 040C00000h
loc_736d00:
lea edx, [ecx + eax*1 + 0BB8h]
test edx, edx
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
jge short loc_736d19
fadd dword ptr ds:[unk_858c54]
loc_736d19:
mov edx, dword ptr [esp + 03Ch]
fstp dword ptr [esi + 020h]
fld dword ptr [esp + 044h]
push 0
fadd dword ptr ds:[unk_858b3c]
lea eax, [esp + 016h]
push eax
push ecx
mov ecx, dword ptr [esp + 04Ch]
fstp dword ptr [esp]
push ecx
push edx
mov dword ptr [esi + 014h], 03F000000h
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 026h]
add esp, 014h
test al, al
je short loc_736d58
fstp dword ptr [esp + 044h]
jmp short loc_736d5a
loc_736d58:
fstp st(0)
loc_736d5a:
mov ecx, dword ptr [esp + 044h]
mov edx, dword ptr [esp + 040h]
push 0
push 0
lea eax, [esp + 020h]
push eax
mov eax, dword ptr [esp + 048h]
push ecx
push edx
push eax
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_736d97
fld dword ptr [esp + 044h]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_736d97
mov byte ptr [esp + 013h], 1
jmp near ptr loc_73726c
loc_736d97:
mov eax, dword ptr [esp + 030h]
test eax, eax
je short loc_736de8
mov eax, dword ptr [eax + 018h]
test eax, eax
je near ptr loc_73726c
mov edi, dword ptr [eax + 4]
add edi, 010h
test edi, edi
je near ptr loc_73726c
mov ecx, dword ptr [esp + 030h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_736dc8
add eax, 030h
jmp short loc_736dcb
loc_736dc8:
lea eax, [ecx + 4]
loc_736dcb:
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 028h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push 0
push edi
lea eax, [esp + 028h]
push eax
jmp short loc_736df1
loc_736de8:
push 0
push 0
lea ecx, [esp + 044h]
push ecx
loc_736df1:
mov ecx, offset g_fxMan
push offset aExplosion_molo
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
mov edi, eax
test edi, edi
je near ptr loc_73726c
mov al, byte ptr [esi + 02Ah]
test al, al
je near ptr loc_737265
push 0C2100000h
jmp near ptr loc_737252
loc_736e1f:
cmp byte ptr [esp + 054h], 0
je short loc_736e2e
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_736e38
loc_736e2e:
mov dword ptr [esi + 010h], ebx
mov dword ptr [esi + 034h], 043960000h
loc_736e38:
lea eax, [ecx + eax*1 + 02EEh]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_736e51
fadd dword ptr ds:[unk_858c54]
loc_736e51:
cmp edi, 3
fstp dword ptr [esi + 020h]
mov dword ptr [esi + 014h], 03F000000h
jne short loc_736e6e
mov dword ptr [esi + 034h], 043480000h
mov dword ptr [esi + 024h], 03E4CCCCDh
loc_736e6e:
mov ecx, dword ptr [esp + 030h]
cmp ecx, edx
je near ptr loc_737193
mov eax, dword ptr [ecx + 018h]
cmp eax, edx
je near ptr loc_73726c
mov edi, dword ptr [eax + 4]
add edi, 010h
cmp edi, edx
je near ptr loc_73726c
mov eax, dword ptr [ecx + 014h]
cmp eax, edx
je short loc_736ea2
add eax, 030h
jmp near ptr loc_736cc5
loc_736ea2:
lea eax, [ecx + 4]
jmp near ptr loc_736cc5
loc_736eaa:
cmp byte ptr [esp + 054h], 0
je short loc_736eb9
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_736ec7
loc_736eb9:
mov dword ptr [esi + 010h], 041100000h
mov dword ptr [esi + 034h], 043960000h
loc_736ec7:
lea eax, [ecx + eax*1 + 0109Ah]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_736ee0
fadd dword ptr ds:[unk_858c54]
loc_736ee0:
mov eax, dword ptr [esi + 01Ch]
fstp dword ptr [esi + 020h]
cmp eax, edx
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 014h], 03F000000h
fstp dword ptr [esi + 02Ch]
je short loc_736f09
push 0
push eax
push 011h
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
xor edx, edx
loc_736f09:
mov eax, dword ptr [esi + 01Ch]
cmp eax, edx
je near ptr loc_73726c
movsx ecx, word ptr [eax + 022h]
mov eax, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 05Ch]
add eax, 054h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], ecx
mov eax, dword ptr [eax + 8]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [ecx + 018h]
cmp eax, edx
je near ptr loc_73726c
mov eax, dword ptr [eax + 4]
add eax, 010h
cmp eax, edx
je near ptr loc_73726c
push 0
push eax
lea edx, [esp + 028h]
push edx
push offset aExplosion_medi
jmp near ptr loc_737239
loc_736f68:
cmp byte ptr [esp + 054h], 0
je short loc_736f77
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_736f85
loc_736f77:
mov dword ptr [esi + 010h], 041C80000h
mov dword ptr [esi + 034h], 044160000h
loc_736f85:
lea eax, [ecx + eax*1 + 0BB8h]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_736f9e
fadd dword ptr ds:[unk_858c54]
loc_736f9e:
fstp dword ptr [esi + 020h]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fstp dword ptr [esi + 02Ch]
jmp near ptr loc_7370d1
loc_736faf:
add eax, 4
loc_736fb2:
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 028h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push 0
push edi
lea eax, [esp + 028h]
push eax
push offset aExplosion_larg
jmp near ptr loc_737239
loc_736fd7:
cmp byte ptr [esp + 054h], 0
je short loc_736fe6
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_736ff0
loc_736fe6:
mov dword ptr [esi + 010h], ebx
mov dword ptr [esi + 034h], 043160000h
loc_736ff0:
lea edx, [ecx + eax*1 + 02EEh]
test edx, edx
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
jge short loc_737009
fadd dword ptr ds:[unk_858c54]
loc_737009:
mov eax, dword ptr [esp + 040h]
fstp dword ptr [esi + 020h]
fld dword ptr [esp + 044h]
push 0
fadd dword ptr ds:[unk_858b90]
push 0
push ecx
mov ecx, dword ptr [esp + 048h]
fstp dword ptr [esp]
push eax
push ecx
mov dword ptr [esi + 014h], 03F000000h
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp st(0)
add esp, 014h
jmp short loc_737077
loc_73703b:
cmp byte ptr [esp + 054h], 0
je short loc_73704a
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_737054
loc_73704a:
mov dword ptr [esi + 010h], ebx
mov dword ptr [esi + 034h], 043160000h
loc_737054:
lea edx, [ecx + eax*1 + 02EEh]
test edx, edx
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
jge short loc_73706d
fadd dword ptr ds:[unk_858c54]
loc_73706d:
fstp dword ptr [esi + 020h]
mov dword ptr [esi + 014h], 03F000000h
loc_737077:
mov al, byte ptr [esi + 02Ah]
test al, al
je near ptr loc_73726c
push 0
lea eax, [esi + 4]
push eax
push 081h
mov ecx, offset _ZN10CExplosion22m_ExplosionAudioEntityE
call near ptr sub_4dcbe0
jmp near ptr loc_73726c
loc_73709c:
cmp byte ptr [esp + 054h], 0
je short loc_7370ab
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_7370b5
loc_7370ab:
mov dword ptr [esi + 010h], ebx
mov dword ptr [esi + 034h], 043160000h
loc_7370b5:
lea eax, [ecx + eax*1 + 02EEh]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_7370ce
fadd dword ptr ds:[unk_858c54]
loc_7370ce:
fstp dword ptr [esi + 020h]
loc_7370d1:
mov eax, dword ptr [esp + 030h]
cmp eax, edx
mov dword ptr [esi + 014h], 03F000000h
je short loc_73710c
mov ecx, dword ptr [eax + 018h]
cmp ecx, edx
je near ptr loc_73726c
mov edi, dword ptr [ecx + 4]
add edi, 010h
cmp edi, edx
je near ptr loc_73726c
mov ecx, dword ptr [eax + 014h]
cmp ecx, edx
je near ptr loc_736faf
lea eax, [ecx + 030h]
jmp near ptr loc_736fb2
loc_73710c:
push 0
push 0
lea ecx, [esp + 044h]
push ecx
push offset aExplosion_larg
jmp near ptr loc_737239
loc_73711f:
cmp byte ptr [esp + 054h], 0
je short loc_73712e
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_73713c
loc_73712e:
mov dword ptr [esi + 010h], 040400000h
mov dword ptr [esi + 034h], 042B40000h
loc_73713c:
lea eax, [ecx + eax*1 + 02EEh]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_737155
fadd dword ptr ds:[unk_858c54]
loc_737155:
mov eax, dword ptr [esp + 030h]
fstp dword ptr [esi + 020h]
cmp eax, edx
mov dword ptr [esi + 014h], 03F000000h
je short loc_737193
mov ecx, dword ptr [eax + 018h]
cmp ecx, edx
je near ptr loc_73726c
mov edi, dword ptr [ecx + 4]
add edi, 010h
cmp edi, edx
je near ptr loc_73726c
mov ecx, dword ptr [eax + 014h]
cmp ecx, edx
je near ptr loc_736cc2
lea eax, [ecx + 030h]
jmp near ptr loc_736cc5
loc_737193:
push 0
push 0
lea ecx, [esp + 044h]
push ecx
push offset aExplosion_smal
jmp near ptr loc_737239
loc_7371a6:
cmp byte ptr [esp + 054h], 0
je short loc_7371b5
mov dword ptr [esi + 010h], edx
mov dword ptr [esi + 034h], edx
jmp short loc_7371c3
loc_7371b5:
mov dword ptr [esi + 010h], 040400000h
mov dword ptr [esi + 034h], 042B40000h
loc_7371c3:
lea eax, [ecx + eax*1 + 02EEh]
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
jge short loc_7371dc
fadd dword ptr ds:[unk_858c54]
loc_7371dc:
mov eax, dword ptr [esp + 030h]
fstp dword ptr [esi + 020h]
cmp eax, edx
mov dword ptr [esi + 014h], 03F000000h
je short loc_73722b
mov ecx, dword ptr [eax + 018h]
cmp ecx, edx
je short loc_73726c
mov edi, dword ptr [ecx + 4]
add edi, 010h
cmp edi, edx
je short loc_73726c
mov ecx, dword ptr [eax + 014h]
cmp ecx, edx
je short loc_73720b
lea eax, [ecx + 030h]
jmp short loc_73720e
loc_73720b:
add eax, 4
loc_73720e:
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 028h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
push 0
push edi
lea eax, [esp + 028h]
push eax
jmp short loc_737234
loc_73722b:
push 0
push 0
lea ecx, [esp + 044h]
push ecx
loc_737234:
push offset aExplosion_tiny
loc_737239:
mov ecx, offset g_fxMan
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
mov edi, eax
test edi, edi
je short loc_73726c
mov al, byte ptr [esi + 02Ah]
test al, al
je short loc_737265
push 0
loc_737252:
lea eax, [esi + 4]
push eax
mov ecx, offset _ZN10CExplosion22m_ExplosionAudioEntityE
push 081h
call near ptr sub_4dcbe0
loc_737265:
mov ecx, edi
call near ptr _ZN10FxSystem_c11PlayAndKillEv
loc_73726c:
mov eax, dword ptr [esp + 030h]
test eax, eax
je short loc_737283
mov edx, eax
push edx
push 01Bh
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
loc_737283:
mov al, byte ptr [esp + 013h]
test al, al
db 0Fh,085h,031h,03h,00h,00h ; jne 0x7375c0
mov eax, dword ptr [esp + 038h]
dec eax
cmp eax, 8
db 0Fh,087h,085h,01h,00h,00h ; ja 0x737422
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x737610]
dd offset loc_737610
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x737604]
dd offset loc_737604
loc_7372ab:
call near ptr _rand
sub eax, 2
jmp short loc_7372bb
loc_7372b5:
call near ptr _rand
inc eax
loc_7372bb:
and eax, 3
test eax, eax
mov dword ptr [esp + 014h], eax
je near ptr loc_73741d
xor ebx, ebx
test eax, eax
jle near ptr loc_7373ec
loc_7372d4:
test ebx, ebx
lea eax, [esi + 4]
mov ebp, dword ptr [eax]
mov edi, dword ptr [eax + 4]
mov ecx, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ebp
mov dword ptr [esp + 024h], edi
mov dword ptr [esp + 028h], ecx
je short loc_737345
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_859000]
fadd dword ptr [esp + 020h]
fsub dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 020h]
call near ptr _rand
mov ebp, dword ptr [esp + 020h]
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_859000]
fadd dword ptr [esp + 024h]
fsub dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 024h]
mov edi, dword ptr [esp + 024h]
loc_737345:
fld dword ptr [esp + 028h]
push 0
fadd dword ptr ds:[unk_858b3c]
lea edx, [esp + 016h]
push edx
push ecx
fstp dword ptr [esp]
push edi
push ebp
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp dword ptr [esp + 03Ch]
mov al, byte ptr [esp + 026h]
add esp, 014h
test al, al
je short loc_7373df
fld dword ptr [esp + 028h]
fsub dword ptr [esi + 0Ch]
fabs
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
jp short loc_7373df
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
push 1
push 3
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_872820]
fmul dword ptr ds:[unk_872b6c]
fadd dword ptr ds:[unk_872b68]
call near ptr __ftol2
push eax
mov eax, dword ptr [esi + 018h]
test ebx, ebx
setne cl
push eax
mov eax, dword ptr [esp + 038h]
push ecx
push 03F4CCCCDh
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ebp
mov dword ptr [edx + 4], edi
mov ecx, offset gFireManager
mov dword ptr [edx + 8], eax
call near ptr _ZN12CFireManager9StartFireE7CVectorfhP7CEntityjah
loc_7373df:
mov eax, dword ptr [esp + 014h]
inc ebx
cmp ebx, eax
jl near ptr loc_7372d4
loc_7373ec:
mov eax, dword ptr [esp + 034h]
test eax, eax
je short loc_73741d
mov ecx, eax
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_73741d
mov ecx, dword ptr [eax + 0598h]
test ecx, ecx
jne short loc_73741d
push 03F800000h
push 0D8h
call near ptr _ZN6CStats13IncrementStatEtf
add esp, 8
loc_73741d:
mov ebx, 041200000h
loc_737422:
mov ecx, dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
mov edx, dword ptr [esp + 040h]
fadd dword ptr ds:[unk_858c80]
push 03F800000h
mov eax, dword ptr [esp + 048h]
push 07530h
push ebx
push 0
push 0
push 0
push 0C8h
push 0C1000000h
push 0
push 0
mov dword ptr [esp + 048h], ecx
push 041000000h
lea ecx, [esp + 04Ch]
mov dword ptr [esp + 050h], edx
mov edx, dword ptr ds:[gpShadowHeliTex]
push ecx
push edx
mov dword ptr [esp + 05Ch], eax
fstp dword ptr [esp + 05Ch]
push 1
call near ptr _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf
fld dword ptr [esi + 034h]
fcomp dword ptr ds:[fZero]
add esp, 038h
fnstsw ax
test ah, 044h
jnp short loc_7374e4
mov eax, dword ptr [esi + 030h]
test eax, eax
jne short loc_7374e4
mov edi, dword ptr [esp + 038h]
cmp edi, 2
je short loc_7374ba
cmp edi, 5
je short loc_7374ba
cmp edi, 8
je short loc_7374ba
cmp edi, 9
je short loc_7374ba
cmp edi, 0Ah
je short loc_7374ba
xor al, al
jmp short loc_7374be
loc_7374ba:
xor eax, eax
mov al, 1
loc_7374be:
mov ecx, dword ptr [esi + 024h]
mov edx, dword ptr [esp + 034h]
push ecx
mov ecx, dword ptr [esi + 034h]
push eax
mov eax, dword ptr [esp + 038h]
push edx
mov edx, dword ptr [esi + 010h]
push eax
push ecx
push edx
lea eax, [esp + 054h]
push eax
call near ptr _ZN6CWorld16TriggerExplosionERK7CVectorffP7CEntityS4_bf
add esp, 01Ch
jmp short loc_7374e8
loc_7374e4:
mov edi, dword ptr [esp + 038h]
loc_7374e8:
cmp edi, 1
fld dword ptr ds:[fMinusOne]
fcomp dword ptr [esp + 050h]
fnstsw ax
jne short loc_73752e
test ah, 044h
jp short loc_737506
mov dword ptr [esp + 050h], 03E4CCCCDh
loc_737506:
mov ecx, dword ptr [esp + 044h]
mov edx, dword ptr [esp + 040h]
mov eax, dword ptr [esp + 03Ch]
push ecx
mov ecx, dword ptr [esp + 054h]
push edx
push eax
push ecx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera8CamShakeEffff
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 01Ch
ret
loc_73752e:
test ah, 044h
jp short loc_73753b
mov dword ptr [esp + 050h], 03F19999Ah
loc_73753b:
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 03Ch]
push edx
mov edx, dword ptr [esp + 054h]
push eax
push ecx
push edx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera8CamShakeEffff
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 03Ch]
push eax
push ecx
push edx
push 080h
push 012Ch
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19StartShake_DistanceEshfff
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
je short loc_7375b6
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 03Ch]
push eax
push ecx
push edx
push 080h
push 012Ch
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19StartShake_DistanceEshfff
loc_7375b6:
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 01Ch
ret
loc_7375c0:
mov byte ptr [esi + 028h], 0
loc_7375c4:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 01Ch
ret
mov edi, edi
loc_7375d0:
dd offset loc_736c51
dd offset loc_736cea
dd offset loc_736e1f
dd offset loc_736e1f
dd offset loc_736eaa
dd offset loc_736eaa
dd offset loc_736f68
dd offset loc_736f68
dd offset loc_736fd7
dd offset loc_73703b
dd offset loc_73709c
dd offset loc_73711f
dd offset loc_7371a6
loc_737604:
dd offset loc_7372ab
dd offset loc_7372b5
dd offset loc_737422
loc_737610:
db 00h,01h,01h,02h,02h,02h,02h,02h,01h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
