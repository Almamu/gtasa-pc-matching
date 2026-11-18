.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_8d5068
public unk_8d5094
public _ZN12CPostEffects25m_VisionFXDayNightBalanceE
public _ZN12CPostEffects26m_NightVisionGrainStrengthE
public _ZN12CPostEffects20m_NightVisionMainColE
public unk_8d50b0
public _ZN12CPostEffects29m_InfraredVisionGrainStrengthE
public _ZN12CPostEffects29m_fInfraredVisionFilterRadiusE
public unk_8d50bc
public unk_8d50c0
public unk_8d50c4
public unk_8d50c8
public _ZN12CPostEffects19m_InfraredVisionColE
public _ZN12CPostEffects23m_InfraredVisionMainColE
public _ZN12CPostEffects26m_HeatHazeFXHourOfDayStartE
public _ZN12CPostEffects24m_HeatHazeFXHourOfDayEndE
public _ZN12CPostEffects22m_fHeatHazeFXFadeSpeedE
public _ZN12CPostEffects36m_fHeatHazeFXInsideBuildingFadeSpeedE
public _ZN12CPostEffects20m_HeatHazeFXTypeLastE
public _ZN12CPostEffects21m_HeatHazeFXIntensityE
public _ZN12CPostEffects20m_HeatHazeFXSpeedMinE
public _ZN12CPostEffects20m_HeatHazeFXSpeedMaxE
public _ZN12CPostEffects28m_DarknessFilterAlphaDefaultE
public _ZN12CPostEffects39m_DarknessFilterRadiosityIntensityLimitE
public _ZN12CPostEffects9m_CCTVcolE
public unk_8d50fe
public _ZN12CPostEffects10m_bSpeedFXE
public _ZN12CPostEffects14m_SpeedFXAlphaE
public _ZN12CPostEffects18m_bSpeedFXUserFlagE
public _ZN12CPostEffects30m_bSpeedFXUserFlagCurrentFrameE
public _ZN12CPostEffects24m_bRadiosityLinearFilterE
public _ZN12CPostEffects25m_bRadiosityStripCopyModeE
public _ZN12CPostEffects23m_RadiosityFilterPassesE
public _ZN12CPostEffects23m_RadiosityRenderPassesE
public _ZN12CPostEffects25m_RadiosityIntensityLimitE
public _ZN12CPostEffects20m_RadiosityIntensityE
public _ZN12CPostEffects28m_RadiosityFilterUCorrectionE
public _ZN12CPostEffects28m_RadiosityFilterVCorrectionE
public _ZN12CPostEffects16m_smokeyStrengthE
public _ZN12CPostEffects16m_smokeyDistanceE
public _ZN12CPostEffects15m_waterStrengthE
public _ZN12CPostEffects9m_xoffsetE
public _ZN12CPostEffects9m_yoffsetE
public _ZN12CPostEffects12m_waterSpeedE
public _ZN12CPostEffects11m_waterFreqE
public _ZN12CPostEffects10m_waterColE
public unk_8d5142
public _ZN12CPostEffects21m_bWaterDepthDarknessE
public _ZN12CPostEffects25m_fWaterFullDarknessDepthE
public _ZN12CPostEffects29m_fWaterFXStartUnderWaternessE
public _ZN12CPostEffects19m_colourLeftUOffsetE
public _ZN12CPostEffects20m_colourRightUOffsetE
public _ZN12CPostEffects18m_colourTopVOffsetE
public _ZN12CPostEffects21m_colourBottomVOffsetE
public _ZN12CPostEffects19m_colour1MultiplierE
public _ZN12CPostEffects19m_colour2MultiplierE
public _ZN12CPostEffects29SCREEN_EXTRA_MULT_CHANGE_RATEE
public _ZN12CPostEffects26SCREEN_EXTRA_MULT_BASE_CAPE
public _ZN12CPostEffects27SCREEN_EXTRA_MULT_BASE_MULTE
public unk_8d5174
public _ZN12CPostEffects14m_bColorEnableE
public FX_SPEED_VARS
public unk_8d5194
public unk_8d5198
public unk_8d519c
public unk_8d51f0
public TEST_SPEEDFX_OLD_VALUES
public _ZN12CPostEffects21m_DarknessFilterAlphaE
_DATA segment byte public use32 'DATA'
unk_8d5068:
db 066h,066h,0A6h,03Fh,00h,00h,00h,040h,09Ah,099h,0D9h,03Fh,00h,00h,00h,040h
db 033h,033h,0B3h,03Fh,066h,066h,06h,040h,00h,00h,0C0h,03Fh,033h,033h,013h,040h
db 01h,00h,00h,00h,01h,00h,00h,00h,01h,00h,00h,00h
unk_8d5094:
db 040h,00h,00h,00h,080h,00h,00h,00h,03h,00h,00h,00h,02h,00h,00h,00h
_ZN12CPostEffects25m_VisionFXDayNightBalanceE:
db 00h,00h,080h,03Fh
_ZN12CPostEffects26m_NightVisionGrainStrengthE:
db 030h,00h,00h,00h
_ZN12CPostEffects20m_NightVisionMainColE:
db 00h,082h,00h,0FFh
unk_8d50b0:
db 00h,00h,048h,042h
_ZN12CPostEffects29m_InfraredVisionGrainStrengthE:
db 040h,00h,00h,00h
_ZN12CPostEffects29m_fInfraredVisionFilterRadiusE:
db 0A6h,09Bh,044h,03Bh
unk_8d50bc:
db 00h,00h,080h,03Fh
unk_8d50c0:
db 00h,00h,00h,00h
unk_8d50c4:
db 00h,00h,00h,00h
unk_8d50c8:
db 00h,00h,080h,03Fh
_ZN12CPostEffects19m_InfraredVisionColE:
db 06Eh,028h,03Ch,0FFh
_ZN12CPostEffects23m_InfraredVisionMainColE:
db 064h,00h,0C8h,0FFh
_ZN12CPostEffects26m_HeatHazeFXHourOfDayStartE:
db 0Ah,00h,00h,00h
_ZN12CPostEffects24m_HeatHazeFXHourOfDayEndE:
db 013h,00h,00h,00h
_ZN12CPostEffects22m_fHeatHazeFXFadeSpeedE:
db 0CDh,0CCh,04Ch,03Dh
_ZN12CPostEffects36m_fHeatHazeFXInsideBuildingFadeSpeedE:
db 00h,00h,00h,03Fh
_ZN12CPostEffects20m_HeatHazeFXTypeLastE:
db 0FFh,0FFh,0FFh,0FFh
_ZN12CPostEffects21m_HeatHazeFXIntensityE:
db 096h,00h,00h,00h
_ZN12CPostEffects20m_HeatHazeFXSpeedMinE:
db 06h,00h,00h,00h
_ZN12CPostEffects20m_HeatHazeFXSpeedMaxE:
db 0Ah,00h,00h,00h
_ZN12CPostEffects28m_DarknessFilterAlphaDefaultE:
db 0AAh,00h,00h,00h
_ZN12CPostEffects39m_DarknessFilterRadiosityIntensityLimitE:
db 02Dh,00h,00h,00h
_ZN12CPostEffects9m_CCTVcolE:
db 00h,00h
unk_8d50fe:
db 00h,040h
_ZN12CPostEffects10m_bSpeedFXE:
db 01h,00h,00h,00h
_ZN12CPostEffects14m_SpeedFXAlphaE:
db 024h,00h,00h,00h
_ZN12CPostEffects18m_bSpeedFXUserFlagE:
db 01h
_ZN12CPostEffects30m_bSpeedFXUserFlagCurrentFrameE:
db 01h
_ZN12CPostEffects24m_bRadiosityLinearFilterE:
db 01h
_ZN12CPostEffects25m_bRadiosityStripCopyModeE:
db 01h
_ZN12CPostEffects23m_RadiosityFilterPassesE:
db 02h,00h,00h,00h
_ZN12CPostEffects23m_RadiosityRenderPassesE:
db 01h,00h,00h,00h
_ZN12CPostEffects25m_RadiosityIntensityLimitE:
db 0DCh,00h,00h,00h
_ZN12CPostEffects20m_RadiosityIntensityE:
db 023h,00h,00h,00h
_ZN12CPostEffects28m_RadiosityFilterUCorrectionE:
db 02h,00h,00h,00h
_ZN12CPostEffects28m_RadiosityFilterVCorrectionE:
db 02h,00h,00h,00h
_ZN12CPostEffects16m_smokeyStrengthE:
db 080h,00h,00h,00h
_ZN12CPostEffects16m_smokeyDistanceE:
db 04Bh,00h,00h,00h
_ZN12CPostEffects15m_waterStrengthE:
db 040h,00h,00h,00h
_ZN12CPostEffects9m_xoffsetE:
db 00h,00h,080h,040h
_ZN12CPostEffects9m_yoffsetE:
db 00h,00h,0C0h,041h
_ZN12CPostEffects12m_waterSpeedE:
db 0A6h,09Bh,0C4h,03Ah
_ZN12CPostEffects11m_waterFreqE:
db 0Ah,0D7h,023h,03Dh
_ZN12CPostEffects10m_waterColE:
db 040h,040h
unk_8d5142:
db 040h,040h
_ZN12CPostEffects21m_bWaterDepthDarknessE:
db 01h,00h,00h,00h
_ZN12CPostEffects25m_fWaterFullDarknessDepthE:
db 00h,00h,0B4h,042h
_ZN12CPostEffects29m_fWaterFXStartUnderWaternessE:
db 0C3h,0F5h,08h,03Fh
_ZN12CPostEffects19m_colourLeftUOffsetE:
db 08h,00h,00h,00h
_ZN12CPostEffects20m_colourRightUOffsetE:
db 08h,00h,00h,00h
_ZN12CPostEffects18m_colourTopVOffsetE:
db 08h,00h,00h,00h
_ZN12CPostEffects21m_colourBottomVOffsetE:
db 08h,00h,00h,00h
_ZN12CPostEffects19m_colour1MultiplierE:
db 00h,00h,080h,03Fh
_ZN12CPostEffects19m_colour2MultiplierE:
db 00h,00h,080h,03Fh
_ZN12CPostEffects29SCREEN_EXTRA_MULT_CHANGE_RATEE:
db 06Fh,012h,03h,03Ah
_ZN12CPostEffects26SCREEN_EXTRA_MULT_BASE_CAPE:
db 033h,033h,0B3h,03Eh
_ZN12CPostEffects27SCREEN_EXTRA_MULT_BASE_MULTE:
db 00h,00h,080h,03Fh
unk_8d5174:
db 00h,00h,01h,00h,02h,00h,00h,00h,02h,00h,03h,00h,00h,00h,01h,00h
db 02h,00h,00h,00h,02h,00h,03h,00h
_ZN12CPostEffects14m_bColorEnableE:
db 01h,00h,00h,00h
FX_SPEED_VARS:
db 09Ah,099h,019h,03Fh
unk_8d5194:
db 01h,00h,00h,00h
unk_8d5198:
db 04h,00h,00h,00h
unk_8d519c:
db 00h,00h,00h,00h,033h,033h,033h,03Fh,02h,00h,00h,00h,04h,00h,00h,00h
db 00h,00h,00h,00h,0CDh,0CCh,04Ch,03Fh,03h,00h,00h,00h,04h,00h,00h,00h
db 00h,00h,00h,00h,066h,066h,066h,03Fh,03h,00h,00h,00h,04h,00h,00h,00h
db 00h,00h,00h,00h,07Bh,014h,06Eh,03Fh,04h,00h,00h,00h,04h,00h,00h,00h
db 01h,00h,00h,00h,08Fh,0C2h,075h,03Fh,04h,00h,00h,00h,04h,00h,00h,00h
db 02h,00h,00h,00h
unk_8d51f0:
db 00h,00h,080h,03Fh,05h,00h,00h,00h,04h,00h,00h,00h,03h,00h,00h,00h
TEST_SPEEDFX_OLD_VALUES:
db 01h,00h,00h,00h
_ZN12CPostEffects21m_DarknessFilterAlphaE:
db 0AAh,00h,00h,00h,01h,00h,00h,00h,00h,00h,02h,043h,0CDh,0CCh,04Ch,03Fh
db 01h,00h,00h,00h
_DATA ends
end
