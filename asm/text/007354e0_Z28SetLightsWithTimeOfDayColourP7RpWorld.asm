.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AmbientLightColourForFrame:byte
extern AmbientLightColourForFrame_PedsCarsAndObjects:byte
extern DirectionalLightColourForFrame:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z15RpLightSetColorP7RpLightPK10RwRGBAReal:near
extern _Z16RwFrameTransformP7RwFramePK11RwMatrixTag15RwOpCombineType:near
extern _ZN10CTimeCycle13GetAmbientRedEv:near
extern _ZN10CTimeCycle14GetAmbientBlueEv:near
extern _ZN10CTimeCycle15GetAmbientGreenEv:near
extern _ZN10CTimeCycle17GetAmbientRed_ObjEv:near
extern _ZN10CTimeCycle18GetAmbientBlue_ObjEv:near
extern _ZN10CTimeCycle19GetAmbientGreen_ObjEv:near
extern _ZN10CTimeCycle19m_vecDirnLightToSunE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas10LightsMultE:byte
extern _ZN8CWeather14LightningFlashE:byte
extern pAmbient:byte
extern pDirect:byte
extern unk_86c2f4:byte
extern unk_b7c544:byte
extern unk_b7cb18:byte
extern unk_b7cb1c:byte
extern unk_c886b8:byte
extern unk_c886bc:byte
extern unk_c886c8:byte
extern unk_c886cc:byte
extern unk_c886d8:byte
extern unk_c886dc:byte
public _Z28SetLightsWithTimeOfDayColourP7RpWorld
public loc_7355c9
public loc_7355dc
public loc_73571c
.text segment byte public use32 'CODE'
_Z28SetLightsWithTimeOfDayColourP7RpWorld:
mov eax, dword ptr ds:[pAmbient]
sub esp, 074h
test eax, eax
je near ptr loc_7355dc
mov eax, dword ptr ds:[_ZN8CCoronas10LightsMultE]
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
call near ptr _ZN10CTimeCycle13GetAmbientRedEv
mov ecx, dword ptr ds:[_ZN8CCoronas10LightsMultE]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
fstp dword ptr ds:[AmbientLightColourForFrame]
call near ptr _ZN10CTimeCycle15GetAmbientGreenEv
mov edx, dword ptr ds:[_ZN8CCoronas10LightsMultE]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
db 089h,054h,024h,00h ; mov dword ptr [esp], edx
fstp dword ptr ds:[unk_c886d8]
call near ptr _ZN10CTimeCycle14GetAmbientBlueEv
mov eax, dword ptr ds:[_ZN8CCoronas10LightsMultE]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
fstp dword ptr ds:[unk_c886dc]
call near ptr _ZN10CTimeCycle17GetAmbientRed_ObjEv
mov ecx, dword ptr ds:[_ZN8CCoronas10LightsMultE]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
fstp dword ptr ds:[AmbientLightColourForFrame_PedsCarsAndObjects]
call near ptr _ZN10CTimeCycle19GetAmbientGreen_ObjEv
mov edx, dword ptr ds:[_ZN8CCoronas10LightsMultE]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
db 089h,054h,024h,00h ; mov dword ptr [esp], edx
fstp dword ptr ds:[unk_c886c8]
call near ptr _ZN10CTimeCycle18GetAmbientBlue_ObjEv
mov al, byte ptr ds:[_ZN8CWeather14LightningFlashE]
test al, al
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
fstp dword ptr ds:[unk_c886cc]
je short loc_7355c9
mov dword ptr ds:[unk_c886dc], 03F800000h
mov dword ptr ds:[unk_c886d8], 03F800000h
mov dword ptr ds:[AmbientLightColourForFrame], 03F800000h
mov dword ptr ds:[unk_c886cc], 03F800000h
mov dword ptr ds:[unk_c886c8], 03F800000h
mov dword ptr ds:[AmbientLightColourForFrame_PedsCarsAndObjects], 03F800000h
loc_7355c9:
mov eax, dword ptr ds:[pAmbient]
push offset AmbientLightColourForFrame
push eax
call near ptr _Z15RpLightSetColorP7RpLightPK10RwRGBAReal
add esp, 8
loc_7355dc:
mov eax, dword ptr ds:[pDirect]
test eax, eax
je near ptr loc_73571c
fld dword ptr ds:[unk_b7c544]
push offset DirectionalLightColourForFrame
fmul dword ptr ds:[unk_86c2f4]
push eax
fmul dword ptr ds:[_ZN8CCoronas10LightsMultE]
fst dword ptr ds:[DirectionalLightColourForFrame]
fst dword ptr ds:[unk_c886b8]
fstp dword ptr ds:[unk_c886bc]
call near ptr _Z15RpLightSetColorP7RpLightPK10RwRGBAReal
mov ecx, dword ptr ds:[_ZN10CTimeCycle19m_vecDirnLightToSunE]
mov edx, dword ptr ds:[unk_b7cb18]
mov eax, dword ptr ds:[unk_b7cb1c]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 030h], 0
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 034h], 0
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 0Ch], ecx
mov dword ptr [esp + 038h], 03F800000h
mov eax, dword ptr [esp + 038h]
lea ecx, [esp + 018h]
mov dword ptr [esp + 010h], edx
push ecx
lea edx, [esp + 010h]
mov dword ptr [esp + 018h], eax
push edx
lea eax, [esp + 038h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
add esp, 014h
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 024h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 020h]
push edx
lea eax, [esp + 030h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esp + 01Ch]
mov ecx, dword ptr [eax]
fchs
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 020h]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [esp + 028h]
fchs
fstp dword ptr [esp + 064h]
mov dword ptr [esp + 044h], edx
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 018h], eax
fchs
mov dword ptr [esp + 048h], eax
fstp dword ptr [esp + 068h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [esp + 050h], ecx
mov dword ptr [esp + 054h], edx
mov edx, dword ptr ds:[pDirect]
push 0
lea ecx, [esp + 044h]
mov dword ptr [esp + 05Ch], eax
mov eax, dword ptr [edx + 4]
push ecx
push eax
call near ptr _Z16RwFrameTransformP7RwFramePK11RwMatrixTag15RwOpCombineType
add esp, 018h
loc_73571c:
add esp, 074h
ret
.text ends
end
