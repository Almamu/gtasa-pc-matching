.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable10SetHeadingEf:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern CVector__Scale_0:near
extern TheCamera:byte
extern TheText:byte
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CGameLogic15SkipDestinationE:byte
extern _ZN10CGameLogic18SkipCanBeActivatedEv:near
extern _ZN10CGameLogic24SkipToBeFinishedByScriptE:byte
extern _ZN10CGameLogic26SkipDestinationOrientationE:byte
extern _ZN10CGameLogic8PassTimeEj:near
extern _ZN10CGameLogic9SkipStateE:byte
extern _ZN10CGameLogic9SkipTimerE:byte
extern _ZN10CStreaming18LoadSceneCollisionERK7CVector:near
extern _ZN10CStreaming9LoadSceneERK7CVector:near
extern _ZN11CAutomobile19PlaceOnRoadProperlyEv:near
extern _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity:near
extern _ZN4CHud10SetMessageEPc:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CBike19PlaceOnRoadProperlyEv:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer6ResumeEv:near
extern _ZN6CTimer7SuspendEv:near
extern _ZN6CWorld19FindGroundZForCoordEff:near
extern _ZN7CCamera13SetFadeColourEhhh:near
extern _ZN7CCamera4FadeEfs:near
extern _ZN9CMessages13AddBigMessageEPtjt:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern __ftol2:near
extern aSkip:byte
extern fOne:byte
extern g_blendDistInv_:byte
extern unk_858f84:byte
extern unk_858fe4:byte
extern unk_858fe8:byte
extern unk_8595ec:byte
extern unk_96a8d8:byte
extern unk_96a8dc:byte
extern unk_b6f081:byte
extern unk_b6f258:byte
public _ZN10CGameLogic10UpdateSkipEv
public loc_4424d0
public loc_4424da
public loc_4424f0
public loc_4424f7
public loc_442508
public loc_4425cb
public loc_4426d1
public loc_4426f6
public loc_442761
public loc_4427bc
public loc_4427da
public loc_44283f
public loc_44286d
public loc_442896
public loc_44289c
.text segment byte public use32 'CODE'
_ZN10CGameLogic10UpdateSkipEv:
mov eax, dword ptr ds:[_ZN10CGameLogic9SkipStateE]
sub esp, 01Ch
cmp eax, 1
push esi
jne short loc_4424d0
lea eax, [esp + 8]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr ds:[_ZN10CGameLogic15SkipDestinationE]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr ds:[unk_96a8d8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858fe8]
fnstsw ax
test ah, 5
jnp short loc_4424f0
mov eax, dword ptr ds:[_ZN10CGameLogic9SkipStateE]
loc_4424d0:
cmp eax, 4
je short loc_4424da
cmp eax, 1
jne short loc_4424f7
loc_4424da:
mov ecx, dword ptr ds:[_ZN10CGameLogic9SkipTimerE]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 088B8h
cmp edx, ecx
jbe short loc_4424f7
loc_4424f0:
xor eax, eax
mov dword ptr ds:[_ZN10CGameLogic9SkipStateE], eax
loc_4424f7:
dec eax
cmp eax, 3
db 0Fh,087h,095h,03h,00h,00h ; ja 0x442896
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x44289c]
dd offset loc_44289c
loc_442508:
call near ptr _ZN10CGameLogic18SkipCanBeActivatedEv
test al, al
je near ptr loc_442896
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 016h], 0
je near ptr loc_442896
cmp word ptr [eax + 046h], 0
jne near ptr loc_442896
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 047Ch]
add esp, 4
push 02C0h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne near ptr loc_442896
push eax
mov dword ptr ds:[_ZN10CGameLogic9SkipStateE], 2
call near ptr _ZN4CPad6GetPadEi
or byte ptr [eax + 010Fh], 1
add esp, 4
push 0
push 0
push 0
mov ecx, offset TheCamera
call near ptr _ZN7CCamera13SetFadeColourEhhh
push 0
push 040200000h
mov ecx, offset TheCamera
call near ptr _ZN7CCamera4FadeEfs
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 1
push 01194h
add edx, 0BB8h
push offset aSkip
mov ecx, offset TheText
mov dword ptr ds:[_ZN10CGameLogic9SkipTimerE], edx
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN9CMessages13AddBigMessageEPtjt
add esp, 0Ch
pop esi
add esp, 01Ch
ret
loc_4425cb:
mov eax, dword ptr ds:[_ZN10CGameLogic9SkipTimerE]
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], eax
jbe near ptr loc_442896
call near ptr _ZN6CTimer7SuspendEv
push offset _ZN10CGameLogic15SkipDestinationE
call near ptr _ZN10CStreaming18LoadSceneCollisionERK7CVector
push offset _ZN10CGameLogic15SkipDestinationE
call near ptr _ZN10CStreaming9LoadSceneERK7CVector
lea ecx, [esp + 010h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr ds:[_ZN10CGameLogic15SkipDestinationE]
fsub dword ptr [eax]
push 0
fld dword ptr ds:[unk_96a8d8]
push -1
fsub dword ptr [eax + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 01Ch]
call near ptr _Z17FindPlayerVehicleib
add esp, 018h
test eax, eax
je near ptr loc_442761
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
push eax
push offset _ZN10CGameLogic15SkipDestinationE
call near ptr _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov esi, dword ptr ds:[_ZN10CGameLogic15SkipDestinationE]
mov edx, dword ptr [eax]
add esp, 018h
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], esi
mov esi, dword ptr ds:[unk_96a8d8]
mov dword ptr [ecx + 4], esi
mov esi, dword ptr ds:[unk_96a8dc]
mov dword ptr [ecx + 8], esi
mov ecx, eax
call dword ptr [edx + 038h]
fld dword ptr ds:[_ZN10CGameLogic26SkipDestinationOrientationE]
fmul dword ptr ds:[unk_8595ec]
push ecx
fstp dword ptr [esp]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZN10CPlaceable10SetHeadingEf
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 9
push 0
push -1
jne short loc_4426d1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZN5CBike19PlaceOnRoadProperlyEv
jmp short loc_4426f6
loc_4426d1:
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
test ecx, ecx
jne short loc_4426f6
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZN11CAutomobile19PlaceOnRoadProperlyEv
loc_4426f6:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
push 03ECCCCCDh
add eax, 010h
push eax
lea edx, [esp + 024h]
push edx
call near ptr CVector__Scale_0
push 0
push -1
mov esi, eax
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [esi]
add eax, 044h
mov dword ptr [eax], ecx
mov edx, dword ptr [esi + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [esi + 8]
push 0
push -1
mov dword ptr [eax + 8], ecx
call near ptr _Z17FindPlayerVehicleib
add esp, 024h
mov ecx, eax
call near ptr _ZNK10CPlaceable10GetHeadingEv
fsub dword ptr ds:[unk_858fe4]
movzx edx, byte ptr ds:[unk_b6f081]
imul edx, edx, 0238h
fstp dword ptr [edx + unk_b6f258]
jmp short loc_4427da
loc_442761:
push -1
call near ptr _Z13FindPlayerPedi
push eax
push offset _ZN10CGameLogic15SkipDestinationE
call near ptr _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity
push -1
call near ptr _Z13FindPlayerPedi
mov esi, dword ptr ds:[_ZN10CGameLogic15SkipDestinationE]
mov edx, dword ptr [eax]
add esp, 010h
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], esi
mov esi, dword ptr ds:[unk_96a8d8]
mov dword ptr [ecx + 4], esi
mov esi, dword ptr ds:[unk_96a8dc]
mov dword ptr [ecx + 8], esi
mov ecx, eax
call dword ptr [edx + 038h]
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
lea esi, [ecx + 030h]
jne short loc_4427bc
lea esi, [eax + 4]
loc_4427bc:
mov edx, dword ptr ds:[unk_96a8d8]
mov eax, dword ptr ds:[_ZN10CGameLogic15SkipDestinationE]
push edx
push eax
call near ptr _ZN6CWorld19FindGroundZForCoordEff
fadd dword ptr ds:[fOne]
add esp, 8
fstp dword ptr [esi + 8]
loc_4427da:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 05DCh
push 0
mov dword ptr ds:[_ZN10CGameLogic9SkipTimerE], ecx
call near ptr _ZN4CHud10SetMessageEPc
call near ptr _ZN6CTimer6ResumeEv
fld dword ptr [esp + 8]
fmul dword ptr ds:[g_blendDistInv_]
fadd dword ptr ds:[unk_858f84]
call near ptr __ftol2
push eax
call near ptr _ZN10CGameLogic8PassTimeEj
mov al, byte ptr ds:[_ZN10CGameLogic24SkipToBeFinishedByScriptE]
add esp, 8
test al, al
push 0
je short loc_44283f
mov dword ptr ds:[_ZN10CGameLogic9SkipStateE], 5
call near ptr _ZN4CPad6GetPadEi
add esp, 4
and byte ptr [eax + 010Fh], 0FEh
pop esi
add esp, 01Ch
ret
loc_44283f:
push 0
push 0
mov ecx, offset TheCamera
call near ptr _ZN7CCamera13SetFadeColourEhhh
push 1
push 03FC00000h
mov ecx, offset TheCamera
call near ptr _ZN7CCamera4FadeEfs
mov dword ptr ds:[_ZN10CGameLogic9SkipStateE], 3
pop esi
add esp, 01Ch
ret
loc_44286d:
mov edx, dword ptr ds:[_ZN10CGameLogic9SkipTimerE]
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], edx
jbe short loc_442896
push 0
mov dword ptr ds:[_ZN10CGameLogic9SkipStateE], 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
and byte ptr [eax + 010Fh], 0FEh
loc_442896:
pop esi
add esp, 01Ch
ret
nop
loc_44289c:
dd offset loc_442508
dd offset loc_4425cb
dd offset loc_44286d
dd offset loc_442508
nop
nop
nop
nop
.text ends
end
