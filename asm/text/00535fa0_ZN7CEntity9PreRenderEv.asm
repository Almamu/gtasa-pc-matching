.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEntity__isBreakable?:near
extern CEntity__updateRwMatrix:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern MI_BEACHBALL:byte
extern MI_BRIEFCASE:byte
extern MI_CARMINE:byte
extern MI_COLLECTABLE1:byte
extern MI_CRANE_HARNESS:byte
extern MI_CRANE_MAGNET:byte
extern MI_MINI_MAGNET:byte
extern MI_MONEY:byte
extern MI_NAUTICALMINE:byte
extern MI_TRAFFICLIGHTS:byte
extern MI_TRAFFICLIGHTS_MIAMI:byte
extern MI_TRAFFICLIGHTS_VEGAS:byte
extern MI_TRAFFICLIGHTS_VERTICAL:byte
extern MI_WRECKING_BALL:byte
extern _RpMatFXAtomicQueryEffects:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_:near
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN14CTrafficLights18DisplayActualLightEP7CEntity:near
extern _ZN18CMotionBlurStreaks14RegisterStreakEjhhhh7CVectorS0_:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CEntity20ModifyMatrixForCraneEv:near
extern _ZN7CEntity22ProcessLightsForEntityEv:near
extern _ZN7CReplay4ModeE:byte
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffP9RwTexturehhhhfbfbfbb:near
extern _ZN8CPickups13DoMineEffectsEP7CEntity:near
extern _ZN8CPickups14DoMoneyEffectsEP7CEntity:near
extern _ZN8CPickups15DoPickUpEffectsEP7CEntity:near
extern _ZN8CPickups20DoCollectableEffectsEP7CEntity:near
extern _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj:near
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern __ftol2:near
extern _max_0:near
extern _miBonyrdwindsock:byte
extern MI_TRAFFICLIGHTS_3:byte
extern MI_TRAFFICLIGHTS_4:byte
extern MI_TRAFFICLIGHTS_5:byte
extern _miDoublestreetlight1:byte
extern MI_FLARE:byte
extern MI_TRAFFICLIGHTS_GAY:byte
extern _miLamppost1:byte
extern _miLamppost2:byte
extern _miLamppost3:byte
extern _miMagnocrane5SFS:byte
extern MI_TRAFFICLIGHTS_TWOVERTICAL:byte
extern _rand:near
extern gpShadowExplosionTex:byte
extern gpShadowPedTex:byte
extern gpCoronaTexture:byte
extern nvc:near
extern sniperZoomValue:byte
extern sub_532d70:near
extern sub_532db0:near
extern sub_533240:near
extern sub_534e90:near
extern sub_5d72c0:near
extern unk_858620:byte
extern unk_858970:byte
extern unk_858a20:byte
extern unk_858a48:byte
extern unk_858b10:byte
extern unk_858b40:byte
extern unk_858b44:byte
extern unk_858ba8:byte
extern unk_858bb0:byte
extern unk_858c98:byte
extern unk_858cc8:byte
extern unk_863994:byte
extern unk_8d0a20:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
extern unk_b7c4e8:byte
public _ZN7CEntity9PreRenderEv
public loc_535fd2
public loc_536012
public loc_536020
public loc_536024
public loc_536035
public loc_53604b
public loc_53604e
public loc_53607b
public loc_536093
public loc_5360a6
public loc_5360ae
public loc_5360bb
public loc_5360cb
public loc_5360d5
public loc_5360e1
public loc_5360eb
public loc_5360f4
public loc_5360f9
public loc_536102
public loc_536105
public loc_536141
public loc_536143
public loc_53614e
public loc_536174
public loc_5361b2
public loc_5361c8
public loc_536219
public loc_53621c
public loc_5363b5
public loc_5363d0
public loc_5363d3
public loc_53651e
public loc_536537
public loc_53654b
public loc_536566
public loc_5365a1
public loc_5365a4
public loc_53662f
public loc_536646
public loc_53668a
public loc_5366f0
public loc_5366f9
public loc_5366fe
public loc_536701
public loc_53672d
public loc_536730
public loc_536742
public loc_53678b
public loc_5367aa
public loc_5367b8
public loc_5367bd
public loc_5367f1
public loc_536853
public loc_5368a5
public loc_5368b2
public loc_5368c0
public loc_5368c5
public loc_5368f9
public loc_536957
public loc_536966
public loc_536977
public loc_5369b8
public loc_536a01
public loc_536a3b
public loc_536a67
public loc_536a7b
public loc_536aaf
public loc_536ae3
public loc_536b1a
public loc_536b4e
public loc_536b8b
public loc_536baa
.text segment byte public use32 'CODE'
_ZN7CEntity9PreRenderEv:
sub esp, 09Ch
push ebx
push ebp
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
push edi
mov edi, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 4]
mov ebx, eax
mov al, byte ptr [edi + 0Dh]
test al, al
mov dword ptr [esp + 020h], ebx
je short loc_535fd2
mov ecx, esi
call near ptr _ZN7CEntity22ProcessLightsForEntityEv
loc_535fd2:
xor eax, eax
mov ax, word ptr [edi + 012h]
test al, 1
jne short loc_53604e
or eax, 1
test ebx, ebx
mov word ptr [edi + 012h], ax
je short loc_536012
mov ebp, dword ptr [ebx + 01Ch]
test ebp, ebp
je short loc_536012
push ebp
call near ptr _RpMatFXAtomicQueryEffects
add esp, 4
test eax, eax
je short loc_536012
mov ebp, dword ptr [ebp + 018h]
test ebp, ebp
je short loc_536012
push 0
push offset sub_532d70
push ebp
call near ptr _Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_
add esp, 0Ch
loc_536012:
mov al, byte ptr [edi + 0Ch]
cmp al, 0EFh
jae short loc_536020
add al, 010h
mov byte ptr [edi + 0Ch], al
jmp short loc_536024
loc_536020:
mov byte ptr [edi + 0Ch], 0FFh
loc_536024:
test ebx, ebx
je short loc_536035
mov eax, dword ptr [ebx + 01Ch]
push 0
push eax
call near ptr nvc
jmp short loc_53604b
loc_536035:
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 010h]
cmp al, 5
jne short loc_53604e
mov eax, dword ptr [edi + 01Ch]
push 0
push eax
call near ptr sub_5d72c0
loc_53604b:
add esp, 8
loc_53604e:
test dword ptr [esi + 01Ch], 0200000h
je near ptr loc_536baa
test ebx, ebx
je near ptr loc_53614e
mov ax, word ptr [ebx + 012h]
and ax, 07800h
cmp ax, 0800h
je short loc_53607b
cmp ax, 01000h
jne near ptr loc_53614e
loc_53607b:
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 4
jne short loc_536093
test byte ptr [esi + 0140h], 040h
jne near ptr loc_53614e
loc_536093:
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
je short loc_5360a6
lea edx, [ecx + 030h]
mov dword ptr [esp + 010h], edx
jmp short loc_5360ae
loc_5360a6:
mov dword ptr [esp + 010h], offset unk_b6f02c
loc_5360ae:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_5360bb
lea edx, [esi + 4]
loc_5360bb:
test ecx, ecx
mov dword ptr [esp + 030h], edx
lea ebx, [ecx + 030h]
jne short loc_5360cb
mov ebx, offset unk_b6f02c
loc_5360cb:
test eax, eax
lea ebp, [eax + 030h]
jne short loc_5360d5
lea ebp, [esi + 4]
loc_5360d5:
test ecx, ecx
lea edi, [ecx + 030h]
jne short loc_5360e1
mov edi, offset unk_b6f02c
loc_5360e1:
test eax, eax
lea edx, [eax + 030h]
jne short loc_5360eb
lea edx, [esi + 4]
loc_5360eb:
test ecx, ecx
je short loc_5360f4
add ecx, 030h
jmp short loc_5360f9
loc_5360f4:
mov ecx, offset unk_b6f02c
loc_5360f9:
test eax, eax
je short loc_536102
add eax, 030h
jmp short loc_536105
loc_536102:
lea eax, [esi + 4]
loc_536105:
fld dword ptr [ecx + 4]
mov ecx, dword ptr [esp + 030h]
fsub dword ptr [eax + 4]
mov eax, dword ptr [esp + 010h]
fld dword ptr [edi + 4]
fsub dword ptr [edx + 4]
fmulp st(1), st(0)
fld dword ptr [ebx]
fsub dword ptr [ebp]
fld dword ptr [eax]
fsub dword ptr [ecx]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fld dword ptr ds:[unk_8d0a20]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_536141
fstp dword ptr ds:[unk_8d0a20]
jmp short loc_536143
loc_536141:
fstp st(0)
loc_536143:
mov ecx, esi
call near ptr sub_534e90
mov ebx, dword ptr [esp + 020h]
loc_53614e:
xor eax, eax
mov al, byte ptr [esi + 036h]
and eax, 7
dec eax
je near ptr loc_536b8b
sub eax, 3
je short loc_536174
dec eax
je near ptr loc_536977
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536174:
mov cx, word ptr [esi + 022h]
movzx edx, word ptr ds:[MI_COLLECTABLE1]
movsx eax, cx
cmp eax, edx
jne short loc_5361b2
push esi
call near ptr _ZN8CPickups20DoCollectableEffectsEP7CEntity
add esp, 4
mov ecx, esi
call near ptr CEntity__updateRwMatrix
mov eax, dword ptr [esi + 018h]
test eax, eax
je near ptr loc_536977
mov eax, dword ptr [eax + 4]
push eax
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
add esp, 4
jmp near ptr loc_536977
loc_5361b2:
movzx edx, word ptr ds:[MI_MONEY]
cmp eax, edx
jne short loc_5361c8
push esi
call near ptr _ZN8CPickups14DoMoneyEffectsEP7CEntity
jmp near ptr loc_536966
loc_5361c8:
movzx edx, word ptr ds:[MI_CARMINE]
cmp eax, edx
je near ptr loc_536957
movzx edx, word ptr ds:[MI_NAUTICALMINE]
cmp eax, edx
je near ptr loc_536957
movzx edx, word ptr ds:[MI_BRIEFCASE]
cmp eax, edx
je near ptr loc_536957
cmp cx, 0159h
jne near ptr loc_5363b5
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je near ptr loc_536977
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_536219
add eax, 030h
jmp short loc_53621c
loc_536219:
lea eax, [esi + 4]
loc_53621c:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], eax
call near ptr _rand
and eax, 0Fh
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
push 0
push 0
fmul dword ptr ds:[unk_858620]
push 03F800000h
push 0
push 041A00000h
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858bb0]
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858970]
push eax
call near ptr __ftol2
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858a48]
push eax
call near ptr __ftol2
mov edx, dword ptr ds:[gpShadowExplosionTex]
lea ecx, [esp + 040h]
push eax
push 0FFh
push 0C1000000h
push 0
push 0
push 041000000h
push ecx
push edx
push 2
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858cc8]
mov eax, dword ptr [esp + 050h]
add esp, 040h
push 0
push 1
push 0
sub esp, 8
fstp dword ptr [esp + 4]
mov dword ptr [esp + 028h], 0
fld dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c98]
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
fstp dword ptr [esp]
push eax
mov eax, dword ptr [esp + 030h]
push 041000000h
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 050h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 060h]
mov dword ptr [eax + 4], edx
push 0
mov dword ptr [eax + 8], ecx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
push 0
push 0
push 041700000h
push 0
push 03FC00000h
mov edx, dword ptr ds:[gpCoronaTexture]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b44]
push 0
push 0
push 0
push 0
push 1
push 0
push edx
push 043960000h
push ecx
fstp dword ptr [esp]
lea eax, [esp + 05Ch]
fld dword ptr [esp + 048h]
push eax
fmul dword ptr ds:[unk_858a20]
push 0FFh
call near ptr __ftol2
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_863994]
push eax
call near ptr __ftol2
fld dword ptr [esp + 054h]
fmul dword ptr ds:[sniperZoomValue]
push eax
call near ptr __ftol2
push eax
push 0
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffP9RwTexturehhhhfbfbfbb
add esp, 054h
jmp near ptr loc_536977
loc_5363b5:
movzx ecx, word ptr ds:[MI_FLARE]
cmp eax, ecx
jne near ptr loc_53651e
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5363d0
add eax, 030h
jmp short loc_5363d3
loc_5363d0:
lea eax, [esi + 4]
loc_5363d3:
mov edx, dword ptr [eax]
mov dword ptr [esp + 024h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], ecx
mov edx, dword ptr [eax + 8]
push 03F000000h
mov dword ptr [esp + 030h], edx
call near ptr _rand
and eax, 0Fh
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
push ecx
fmul dword ptr ds:[unk_858620]
fstp dword ptr [esp]
call near ptr _max_0
fst dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858a48]
call near ptr __ftol2
push 0
push 0
push 03F800000h
mov ecx, dword ptr ds:[gpShadowExplosionTex]
push 0
push 041A00000h
push eax
push eax
push eax
push 0FFh
push 0C1000000h
push 0
push 0
push 041000000h
lea eax, [esp + 060h]
push eax
push ecx
push 2
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
mov eax, dword ptr [esp + 058h]
add esp, 048h
push 0
push 1
push 0
push eax
push eax
push eax
push 042000000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 03Ch], 0
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx], eax
mov dword ptr [esp + 040h], 0
mov ecx, dword ptr [esp + 040h]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 044h], 0
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 050h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 060h]
mov dword ptr [ecx + 4], eax
push 0
mov dword ptr [ecx + 8], edx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
fld dword ptr [esp + 048h]
fmul dword ptr ds:[sniperZoomValue]
add esp, 038h
call near ptr __ftol2
push 0
push 0
push 041700000h
push 0
push 03FC00000h
push 0
push 0
push 0
push 0
mov ecx, dword ptr ds:[gpCoronaTexture]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858b44]
push 1
push 0
push ecx
push 043960000h
push ecx
fstp dword ptr [esp]
lea edx, [esp + 05Ch]
push edx
push 0FFh
push eax
push eax
push eax
push 0
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffP9RwTexturehhhhfbfbfbb
add esp, 054h
jmp near ptr loc_536977
loc_53651e:
push esi
call near ptr CEntity__isBreakable?
add esp, 4
test al, al
je short loc_536537
mov ecx, esi
call near ptr sub_533240
jmp near ptr loc_536977
loc_536537:
test byte ptr [esi + 0140h], 1
je short loc_53654b
push esi
call near ptr _ZN8CPickups15DoPickUpEffectsEP7CEntity
jmp near ptr loc_536966
loc_53654b:
mov ax, word ptr [esi + 022h]
cmp ax, 0156h
jne near ptr loc_53662f
mov edi, dword ptr [esi + 014h]
test edi, edi
lea ebx, [edi + 030h]
jne short loc_536566
lea ebx, [esi + 4]
loc_536566:
push 03D8F5C29h
lea eax, [esp + 080h]
push offset unk_b6f99c
push eax
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 05Ch]
push ebx
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax + 8]
mov ebx, dword ptr [eax]
mov ebp, dword ptr [eax + 4]
add esp, 018h
test edi, edi
mov dword ptr [esp + 01Ch], edx
je short loc_5365a1
add edi, 030h
jmp short loc_5365a4
loc_5365a1:
lea edi, [esi + 4]
loc_5365a4:
push 03D8F5C29h
lea eax, [esp + 038h]
push offset unk_b6f99c
push eax
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 074h]
push edi
push ecx
call near ptr CVector__Add
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
mov ecx, eax
fld st(0)
add esp, 018h
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858b10]
fnstsw ax
test ah, 041h
jne near ptr loc_536977
mov eax, dword ptr [ecx]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esp + 028h]
sub esp, 0Ch
mov dword ptr [edx + 8], ecx
mov edx, esp
push 0FFh
push 064h
mov dword ptr [edx], ebx
push 064h
mov dword ptr [edx + 4], ebp
push 064h
push esi
mov dword ptr [edx + 8], eax
call near ptr _ZN18CMotionBlurStreaks14RegisterStreakEjhhhh7CVectorS0_
add esp, 02Ch
jmp near ptr loc_536977
loc_53662f:
cmp ax, 0158h
jne near ptr loc_53678b
mov edi, dword ptr [esi + 014h]
test edi, edi
lea ebx, [edi + 030h]
jne short loc_536646
lea ebx, [esi + 4]
loc_536646:
push 03D8F5C29h
lea ecx, [esp + 098h]
push offset unk_b6f99c
push ecx
call near ptr CVector__Scale_0
push eax
lea edx, [esp + 050h]
push ebx
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 018h
test edi, edi
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], eax
lea ebx, [edi + 030h]
jne short loc_53668a
lea ebx, [esi + 4]
loc_53668a:
push 03D8F5C29h
lea ecx, [esp + 05Ch]
push offset unk_b6f99c
push ecx
call near ptr CVector__Scale_0
push eax
lea edx, [esp + 080h]
push ebx
push edx
call near ptr CVector__Add
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
mov ebx, dword ptr [eax]
fld st(0)
mov ebp, dword ptr [eax + 4]
fmul st(0), st(1)
mov eax, dword ptr [eax + 8]
fld st(2)
mov dword ptr [esp + 044h], eax
fmul st(0), st(3)
add esp, 018h
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858b10]
fnstsw ax
test ah, 041h
jne near ptr loc_536977
test edi, edi
lea ecx, [edi + 030h]
jne short loc_5366f9
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_5366f0:
test edi, edi
je short loc_5366fe
add edi, 030h
jmp short loc_536701
loc_5366f9:
lea eax, [edi + 030h]
jmp short loc_5366f0
loc_5366fe:
lea edi, [esi + 4]
loc_536701:
mov ecx, dword ptr [ecx + 8]
push 0
push 0
lea edx, [esp + 028h]
push edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [edi]
push ecx
push edx
push eax
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_536742
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_53672d
add eax, 030h
jmp short loc_536730
loc_53672d:
lea eax, [esi + 4]
loc_536730:
fld dword ptr [eax + 8]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jnp near ptr loc_536977
loc_536742:
mov edx, dword ptr [esp + 02Ch]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], ebx
sub esp, 0Ch
mov dword ptr [ecx + 4], ebp
mov eax, esp
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
push 0FFh
push 064h
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 03Ch]
push 0A0h
mov dword ptr [eax + 4], edx
push 0FFh
push esi
mov dword ptr [eax + 8], ecx
call near ptr _ZN18CMotionBlurStreaks14RegisterStreakEjhhhh7CVectorS0_
add esp, 02Ch
jmp near ptr loc_536977
loc_53678b:
movzx edx, word ptr ds:[MI_BEACHBALL]
movsx eax, ax
cmp eax, edx
jne near ptr loc_536853
mov edi, dword ptr [esi + 014h]
test edi, edi
lea ecx, [edi + 030h]
jne short loc_5367aa
lea ecx, [esi + 4]
loc_5367aa:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5367b8
add eax, 030h
jmp short loc_5367bd
loc_5367b8:
mov eax, offset unk_b6f02c
loc_5367bd:
push ecx
push eax
lea eax, [esp + 090h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 5
jp near ptr loc_536977
test edi, edi
lea eax, [edi + 030h]
jne short loc_5367f1
lea eax, [esi + 4]
loc_5367f1:
mov ecx, dword ptr [eax]
push 0
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
push 0
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
push 03F800000h
push 0
mov dword ptr [esp + 02Ch], eax
mov ax, word ptr ds:[unk_b7c4e8]
xor ecx, ecx
push 041A00000h
mov cl, al
xor edx, edx
mov dl, al
push ecx
xor ecx, ecx
push edx
mov cl, al
lea edx, [esp + 030h]
push ecx
push eax
mov eax, dword ptr ds:[gpShadowPedTex]
push 0BECCCCCDh
push 0
push 0
push 03ECCCCCDh
push edx
push eax
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
jmp near ptr loc_536977
loc_536853:
movzx ecx, word ptr ds:[_miMagnocrane5SFS]
cmp eax, ecx
je short loc_5368a5
movzx edx, word ptr ds:[MI_WRECKING_BALL]
cmp eax, edx
je short loc_5368a5
movzx ecx, word ptr ds:[MI_CRANE_MAGNET]
cmp eax, ecx
je short loc_5368a5
movzx edx, word ptr ds:[MI_MINI_MAGNET]
cmp eax, edx
je short loc_5368a5
movzx ecx, word ptr ds:[MI_CRANE_HARNESS]
cmp eax, ecx
je short loc_5368a5
movzx edx, word ptr ds:[_miBonyrdwindsock]
cmp eax, edx
jne near ptr loc_536977
mov ecx, esi
call near ptr sub_532db0
jmp near ptr loc_536977
loc_5368a5:
mov edi, dword ptr [esi + 014h]
test edi, edi
lea ecx, [edi + 030h]
jne short loc_5368b2
lea ecx, [esi + 4]
loc_5368b2:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5368c0
add eax, 030h
jmp short loc_5368c5
loc_5368c0:
mov eax, offset unk_b6f02c
loc_5368c5:
push ecx
push eax
lea eax, [esp + 0A8h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ba8]
fnstsw ax
test ah, 5
jp near ptr loc_536977
test edi, edi
lea eax, [edi + 030h]
jne short loc_5368f9
lea eax, [esi + 4]
loc_5368f9:
mov ecx, dword ptr [eax]
push 0
push 0
push 03F800000h
push 0
push 042480000h
push 080h
push 080h
push 080h
push 080h
push 0C0000000h
push 0
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
push 0
push 040000000h
mov dword ptr [esp + 04Ch], edx
mov edx, dword ptr ds:[gpShadowPedTex]
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 048h]
push ecx
push edx
push 1
mov dword ptr [esp + 05Ch], eax
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
jmp short loc_536977
loc_536957:
test byte ptr [esi + 0140h], 1
je short loc_536977
push esi
call near ptr _ZN8CPickups13DoMineEffectsEP7CEntity
loc_536966:
mov ecx, esi
add esp, 4
call near ptr CEntity__updateRwMatrix
mov ecx, esi
call near ptr _ZN7CEntity13UpdateRwFrameEv
loc_536977:
movsx eax, word ptr [esi + 022h]
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS]
cmp eax, ecx
jne short loc_5369b8
push esi
call near ptr _ZN14CTrafficLights18DisplayActualLightEP7CEntity
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 03E16872Bh
push 0403D3F7Dh
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_5369b8:
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_VERTICAL]
cmp eax, edx
je near ptr loc_536a67
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_MIAMI]
cmp eax, ecx
jne short loc_536a01
push esi
call near ptr _ZN14CTrafficLights18DisplayActualLightEP7CEntity
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 0
push 04099EB85h
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536a01:
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_TWOVERTICAL]
cmp eax, edx
jne short loc_536a3b
push esi
call near ptr _ZN14CTrafficLights18DisplayActualLightEP7CEntity
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 0
push 040F01893h
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536a3b:
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_3]
cmp eax, ecx
je short loc_536a67
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_4]
cmp eax, edx
je short loc_536a67
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_GAY]
cmp eax, ecx
je short loc_536a67
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_5]
cmp eax, edx
jne short loc_536a7b
loc_536a67:
push esi
call near ptr _ZN14CTrafficLights18DisplayActualLightEP7CEntity
add esp, 4
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536a7b:
movzx ecx, word ptr ds:[_miLamppost1]
cmp eax, ecx
jne short loc_536aaf
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 0
push 03F3E76C9h
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 01Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536aaf:
movzx edx, word ptr ds:[_miLamppost2]
cmp eax, edx
jne short loc_536ae3
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 0
push 03D3020C5h
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 01Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536ae3:
movzx ecx, word ptr ds:[_miLamppost3]
cmp eax, ecx
jne short loc_536b1a
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 03E147AE1h
push 03F924DD3h
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 01Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536b1a:
movzx edx, word ptr ds:[_miDoublestreetlight1]
cmp eax, edx
jne short loc_536b4e
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 0BD449BA6h
push 0
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 01Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536b4e:
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_VEGAS]
cmp eax, ecx
jne short loc_536baa
push esi
call near ptr _ZN14CTrafficLights18DisplayActualLightEP7CEntity
push 0
push 03ECCCCCDh
push 041800000h
push 0
push 03E4CCCCDh
push 040F00000h
push esi
call near ptr _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
loc_536b8b:
test ebx, ebx
je short loc_536baa
xor edx, edx
mov dx, word ptr [ebx + 012h]
and edx, 07800h
cmp edx, 04800h
jne short loc_536baa
mov ecx, esi
call near ptr _ZN7CEntity20ModifyMatrixForCraneEv
loc_536baa:
pop edi
pop esi
pop ebp
pop ebx
add esp, 09Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
