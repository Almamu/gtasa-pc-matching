.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlaceable__getTopVector:near
extern CSurfaceData__IsSWater:near
extern _ZN10CCullZones12PlayerNoRainEv:near
extern _ZN10CCullZones9CamNoRainEv:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN13CLocalisation5BloodEv:near
extern _ZN14SurfaceInfos_c15LeavesFootstepsEj:near
extern _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN4Fx_c17TriggerFootSplashER7CVector:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf:near
extern _ZN8CWeather4RainE:byte
extern gpShadowPedTex:byte
extern g_blendDist_:byte
extern g_fx:byte
extern g_surfaceInfos:byte
extern gpBloodPoolTex:byte
extern sub_5e3630:near
extern sub_5e37c0:near
extern unk_85862c:byte
extern unk_858b1c:byte
extern unk_858cc4:byte
extern unk_858ce8:byte
extern unk_858ee8:byte
extern unk_858ef4:byte
extern unk_86c334:byte
extern unk_86c338:byte
extern unk_86c33c:byte
extern unk_8d21e8:byte
extern unk_8d21ec:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN4CPed12DoFootLandedEbh
public loc_5e53b5
public loc_5e53bc
public loc_5e54df
public loc_5e54fa
public loc_5e5521
public loc_5e552f
public loc_5e5534
public loc_5e5572
public loc_5e5574
public loc_5e55eb
public loc_5e5634
public loc_5e5686
public loc_5e569e
public loc_5e56a1
public loc_5e572c
public loc_5e57b8
public loc_5e57e3
.text segment byte public use32 'CODE'
_ZN4CPed12DoFootLandedEbh:
sub esp, 030h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0474h]
test ah, 4
je near ptr loc_5e57e3
test dword ptr [esi + 01Ch], 0800000h
jne near ptr loc_5e57e3
mov al, byte ptr [esp + 038h]
test al, al
push 0
je short loc_5e53b5
push 02Bh
lea eax, [esp + 0Ch]
push eax
jmp short loc_5e53bc
loc_5e53b5:
push 035h
lea ecx, [esp + 0Ch]
push ecx
loc_5e53bc:
mov ecx, esi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
fld dword ptr [esp + 0Ch]
fsub dword ptr ds:[unk_858b1c]
mov eax, dword ptr [esi + 014h]
lea edx, [eax + 010h]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858cc4]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], ecx
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858cc4]
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858cc4]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], eax
test dword ptr [esi + 046Ch], 010000000h
fstp dword ptr [esp + 030h]
fxch st(1)
mov dword ptr [esp + 01Ch], ecx
fadd dword ptr [esp + 4]
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 4]
fld dword ptr [esp + 8]
fadd st(0), st(1)
fstp dword ptr [esp + 8]
fstp st(0)
fld dword ptr [esp + 030h]
fadd st(0), st(1)
fstp dword ptr [esp + 0Ch]
fstp st(0)
je near ptr loc_5e54fa
call near ptr _ZN13CLocalisation5BloodEv
test al, al
je near ptr loc_5e54fa
fld dword ptr [esp + 020h]
push 03F800000h
fmul dword ptr ds:[unk_86c33c]
push 0BB8h
push 040800000h
push 0
push 0
mov edx, dword ptr ds:[gpBloodPoolTex]
push 0C8h
push 0FFh
sub esp, 010h
fstp dword ptr [esp + 0Ch]
lea ecx, [esp + 030h]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_86c33c]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_86c338]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_86c338]
fstp dword ptr [esp]
push ecx
push edx
push 1
call near ptr _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf
mov eax, dword ptr [esi + 0750h]
add esp, 038h
cmp eax, 014h
jbe short loc_5e54df
add eax, -014h
mov dword ptr [esi + 0750h], eax
jmp short loc_5e54fa
loc_5e54df:
mov eax, dword ptr [esi + 046Ch]
and eax, 0EFFFFFFFh
mov dword ptr [esi + 0750h], 0
mov dword ptr [esi + 046Ch], eax
loc_5e54fa:
movzx eax, byte ptr [esi + 0BAh]
push eax
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c15LeavesFootstepsEj
test al, al
je near ptr loc_5e55eb
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5e5521
lea ecx, [esi + 4]
loc_5e5521:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5e552f
add eax, 030h
jmp short loc_5e5534
loc_5e552f:
mov eax, offset unk_b6f02c
loc_5e5534:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
jp near ptr loc_5e55eb
mov eax, dword ptr [esi + 0598h]
test eax, eax
je short loc_5e5572
cmp eax, 1
je short loc_5e5572
xor al, al
jmp short loc_5e5574
loc_5e5572:
mov al, 1
loc_5e5574:
fld dword ptr [esp + 020h]
neg al
fmul dword ptr ds:[unk_858ef4]
push 03F800000h
mov edx, dword ptr ds:[gpShadowPedTex]
lea ecx, [esp + 8]
sbb eax, eax
and eax, 0BB8h
add eax, 07D0h
push eax
push 040800000h
push 032h
push 0FAh
push 0FAh
push 078h
sub esp, 010h
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_858ef4]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_86c334]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_86c334]
fstp dword ptr [esp]
push ecx
push edx
push 1
call near ptr _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf
add esp, 038h
loc_5e55eb:
fld dword ptr ds:[_ZN8CWeather4RainE]
push ebx
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_5e5634
call near ptr _ZN10CCullZones9CamNoRainEv
test al, al
jne short loc_5e5634
call near ptr _ZN10CCullZones12PlayerNoRainEv
test al, al
jne short loc_5e5634
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne short loc_5e5634
push edi
push 03E19999Ah
mov eax, 4
lea edi, [esp + 010h]
mov ebx, esi
call near ptr sub_5e3630
add esp, 4
pop edi
loc_5e5634:
push 0
mov eax, 4
lea ebx, [esp + 0Ch]
call near ptr sub_5e37c0
mov al, byte ptr [esp + 044h]
add esp, 4
test al, al
pop ebx
je short loc_5e5686
fld dword ptr [esi + 0554h]
mov dword ptr [esi + 0758h], 040C90FDBh
fld dword ptr [esi + 0550h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_858ee8]
fstp dword ptr [esi + 075Ch]
fstp st(0)
fstp st(0)
loc_5e5686:
mov eax, dword ptr [esi + 040h]
test ah, 1
je near ptr loc_5e572c
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5e569e
add eax, 030h
jmp short loc_5e56a1
loc_5e569e:
lea eax, [esi + 4]
loc_5e56a1:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push 0
mov dword ptr [esp + 028h], eax
fld dword ptr [esp + 028h]
fadd dword ptr ds:[unk_858ce8]
push 1
lea eax, [esp + 040h]
push eax
push ecx
fstp dword ptr [esp]
push edx
push ecx
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 044h]
mov ecx, dword ptr [esp + 050h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
add esp, 018h
fmul dword ptr [esi + 048h]
mov dword ptr [esp + 018h], ecx
fxch st(1)
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 028h]
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 024h]
fsub dword ptr ds:[unk_858ee8]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
jne near ptr loc_5e57e3
jmp near ptr loc_5e57b8
loc_5e572c:
movzx eax, byte ptr [esi + 0BAh]
push eax
mov ecx, offset g_surfaceInfos
call near ptr CSurfaceData__IsSWater
test al, al
je near ptr loc_5e57e3
mov ecx, dword ptr [esp + 4]
fld dword ptr ds:[unk_8d21ec]
mov eax, dword ptr [esp + 0Ch]
fadd dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 8]
mov dword ptr [esp + 010h], ecx
lea ecx, [esp + 028h]
push ecx
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp + 01Ch]
mov ecx, esi
mov dword ptr [esp + 018h], edx
call near ptr CPlaceable__getTopVector
fld dword ptr ds:[unk_8d21e8]
fmul dword ptr [eax]
fld dword ptr ds:[unk_8d21e8]
fmul dword ptr [eax + 4]
fld dword ptr ds:[unk_8d21e8]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 030h]
fxch st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
loc_5e57b8:
lea edx, [esp + 010h]
mov ecx, offset g_fx
push edx
call near ptr _ZN4Fx_c17TriggerFootSplashER7CVector
push 0
push 0
push 027h
push 0
push 03F800000h
push 0
lea ecx, [esi + 0138h]
push 036h
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
loc_5e57e3:
pop esi
add esp, 030h
ret 8
db 090h,090h,090h,090h,090h,090h
.text ends
end
