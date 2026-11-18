.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aAileron_l:byte
extern aAileron_pos:byte
extern aAileron_r:byte
extern aBackrotor:byte
extern aBargrip:byte
extern aBoat_flap_left:byte
extern aBoat_flap_right:byte
extern aBoat_moving_hi:byte
extern aBoat_rearflap_left:byte
extern aBoat_rearflap_right:byte
extern aBoat_rudder_hi:byte
extern aBody_front_dummy:byte
extern aBody_rear_dummy:byte
extern aBogie_front:byte
extern aBogie_rear:byte
extern aBonnet_dummy:byte
extern aBoot_dummy:byte
extern aBump_front_dummy:byte
extern aBump_rear_dummy:byte
extern aChainset:byte
extern aChassis:byte
extern aChassis_dummy:byte
extern aDoor_lf_dummy:byte
extern aDoor_lr_dummy:byte
extern aDoor_rf_dummy:byte
extern aDoor_rr_dummy:byte
extern aElevator_l:byte
extern aElevator_pos:byte
extern aElevator_r:byte
extern aElevators:byte
extern aEngine:byte
extern aExhaust:byte
extern aExhaust_ok:byte
extern aExtra1:byte
extern aExtra2:byte
extern aExtra3:byte
extern aExtra4:byte
extern aExtra5:byte
extern aExtra6:byte
extern aForks_front:byte
extern aForks_rear:byte
extern aGear_l:byte
extern aGear_r:byte
extern aHandlebars:byte
extern aHeadlights:byte
extern aHeadlights2:byte
extern aHookup:byte
extern aLight_left:byte
extern aLight_right:byte
extern aLight_tailplane:byte
extern aLoadbay:byte
extern aMisc_a:byte
extern aMisc_b:byte
extern aMisc_c:byte
extern aMisc_d:byte
extern aMisc_e:byte
extern aMiscpos_a:byte
extern aMiscpos_b:byte
extern aMiscpos_c:byte
extern aMiscpos_d:byte
extern aMoving_prop:byte
extern aMoving_prop2:byte
extern aMoving_rotor:byte
extern aMoving_rotor2:byte
extern aMudguard:byte
extern aPed_arm:byte
extern aPed_backseat:byte
extern aPed_frontseat:byte
extern aPed_left_entry:byte
extern aPed_mid_entry:byte
extern aPed_right_entry:byte
extern aPedal_l:byte
extern aPedal_r:byte
extern aPetrolcap:byte
extern aPropeller:byte
extern aRear_axle:byte
extern aRudder:byte
extern aRudder_pos:byte
extern aSkid_left:byte
extern aSkid_right:byte
extern aStatic_prop:byte
extern aStatic_prop2:byte
extern aStatic_rotor:byte
extern aStatic_rotor2:byte
extern aSuspension_lf:byte
extern aSuspension_rf:byte
extern aTail:byte
extern aTaillights:byte
extern aTaillights2:byte
extern aTopknot:byte
extern aToprotor:byte
extern aTransmission_f:byte
extern aTransmission_r:byte
extern aUg_backbullbar:byte
extern aUg_bonnet:byte
extern aUg_bonnet_dam:byte
extern aUg_bonnet_left:byte
extern aUg_bonnet_left_dam:byte
extern aUg_bonnet_right:byte
extern aUg_bonnet_right_dam:byte
extern aUg_frontbullbar:byte
extern aUg_lights:byte
extern aUg_lights_dam:byte
extern aUg_nitro:byte
extern aUg_roof:byte
extern aUg_spoiler:byte
extern aUg_spoiler_dam:byte
extern aUg_wing_left:byte
extern aUg_wing_right:byte
extern aWheel_front:byte
extern aWheel_front_dummy:byte
extern aWheel_lb1_dummy:byte
extern aWheel_lb2_dummy:byte
extern aWheel_lb3_dummy:byte
extern aWheel_lb_dummy:byte
extern aWheel_lf1_dummy:byte
extern aWheel_lf2_dummy:byte
extern aWheel_lf3_dummy:byte
extern aWheel_lf_dummy:byte
extern aWheel_lm_dummy:byte
extern aWheel_rb1_dummy:byte
extern aWheel_rb2_dummy:byte
extern aWheel_rb3_dummy:byte
extern aWheel_rb_dummy:byte
extern aWheel_rear:byte
extern aWheel_rear_dummy:byte
extern aWheel_rf1_dummy:byte
extern aWheel_rf2_dummy:byte
extern aWheel_rf3_dummy:byte
extern aWheel_rf_dummy:byte
extern aWheel_rm_dummy:byte
extern aWindscreen_dummy:byte
extern aWindscreen_hi_ok:byte
extern aWing_lf_dummy:byte
extern aWing_rf_dummy:byte
extern aWingtip_pos:byte
public _ZN17CVehicleModelInfo13ms_compsToUseE
public unk_8a6459
public gLightSurfProps
public unk_8a6460
public unk_8a6464
public _componentListCar
public _componentListPlane
public _componenListHeli
public _componenListMtruck
public _componenListQuad
public _componentListBoat
public _componentListTrain
public _componentListHeli
public _componentListFPlane
public _componentListBike
public _componentListBmx
public _componentListTrailer
public _ZN17CVehicleModelInfo15ms_vehicleDescsE
public unk_8a7770
public unk_8a7780
_DATA segment byte public use32 'DATA'
_ZN17CVehicleModelInfo13ms_compsToUseE:
db 0FEh
unk_8a6459:
db 0FEh,00h,00h
gLightSurfProps:
db 00h,00h,080h,041h
unk_8a6460:
db 00h,00h,00h,00h
unk_8a6464:
db 00h,00h,00h,00h
_componentListCar:
dd offset aChassis
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rf_dummy
db 02h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rm_dummy
db 03h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf_dummy
db 05h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lm_dummy
db 06h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb_dummy
db 07h,00h,00h,00h,024h,00h,00h,00h
dd offset aDoor_rf_dummy
db 08h,00h,00h,00h,052h,0D0h,00h,00h
dd offset aDoor_rr_dummy
db 09h,00h,00h,00h,052h,0B1h,00h,00h
dd offset aDoor_lf_dummy
db 0Ah,00h,00h,00h,032h,0D0h,00h,00h
dd offset aDoor_lr_dummy
db 0Bh,00h,00h,00h,032h,0B1h,00h,00h
dd offset aBump_front_dummy
db 0Ch,00h,00h,00h,082h,00h,00h,00h
dd offset aBump_rear_dummy
db 0Dh,00h,00h,00h,02h,01h,00h,00h
dd offset aWing_rf_dummy
db 0Eh,00h,00h,00h,02h,00h,00h,00h
dd offset aWing_lf_dummy
db 0Fh,00h,00h,00h,02h,00h,00h,00h
dd offset aBonnet_dummy
db 010h,00h,00h,00h,02h,00h,00h,00h
dd offset aBoot_dummy
db 011h,00h,00h,00h,02h,081h,00h,00h
dd offset aWindscreen_dummy
db 012h,00h,00h,00h,082h,0Ch,00h,00h
dd offset aExhaust_ok
db 013h,00h,00h,00h,02h,01h,00h,00h
dd offset aMisc_a
db 014h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_b
db 015h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_c
db 016h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_d
db 017h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_e
db 018h,00h,00h,00h,00h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_arm
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_c
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_d
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Dh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Eh,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aUg_bonnet
db 00h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_bonnet_left
db 01h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_bonnet_right
db 02h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_bonnet_dam
db 03h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_bonnet_left_dam
db 04h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_bonnet_right_dam
db 05h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_spoiler
db 06h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_spoiler_dam
db 07h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_wing_left
db 08h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_wing_right
db 09h,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_frontbullbar
db 0Ah,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_backbullbar
db 0Bh,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_lights
db 0Ch,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_lights_dam
db 0Dh,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_roof
db 0Eh,00h,00h,00h,01h,00h,02h,00h
dd offset aUg_nitro
db 0Fh,00h,00h,00h,01h,00h,02h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
_componentListPlane:
dd offset aChassis
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rf_dummy
db 02h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rm_dummy
db 03h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf_dummy
db 05h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lm_dummy
db 06h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb_dummy
db 07h,00h,00h,00h,024h,00h,00h,00h
dd offset aDoor_rf_dummy
db 08h,00h,00h,00h,012h,04h,040h,00h
dd offset aDoor_rr_dummy
db 09h,00h,00h,00h,012h,04h,040h,00h
dd offset aDoor_lf_dummy
db 0Ah,00h,00h,00h,012h,04h,040h,00h
dd offset aDoor_lr_dummy
db 0Bh,00h,00h,00h,012h,04h,040h,00h
dd offset aStatic_prop
db 0Ch,00h,00h,00h,082h,04h,04h,00h
dd offset aMoving_prop
db 0Dh,00h,00h,00h,082h,04h,04h,00h
dd offset aStatic_prop2
db 0Eh,00h,00h,00h,082h,04h,04h,00h
dd offset aMoving_prop2
db 0Fh,00h,00h,00h,082h,04h,04h,00h
dd offset aRudder
db 010h,00h,00h,00h,02h,01h,00h,00h
dd offset aElevator_l
db 011h,00h,00h,00h,02h,01h,00h,00h
dd offset aElevator_r
db 012h,00h,00h,00h,02h,01h,00h,00h
dd offset aAileron_l
db 013h,00h,00h,00h,02h,00h,00h,00h
dd offset aAileron_r
db 014h,00h,00h,00h,02h,00h,00h,00h
dd offset aGear_l
db 015h,00h,00h,00h,00h,00h,00h,00h
dd offset aGear_r
db 016h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_a
db 017h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_b
db 018h,00h,00h,00h,00h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aAileron_pos
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aElevator_pos
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aRudder_pos
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aWingtip_pos
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Dh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Eh,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
_componenListHeli:
dd offset aChassis
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rf_dummy
db 02h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rm_dummy
db 03h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf_dummy
db 05h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lm_dummy
db 06h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb_dummy
db 07h,00h,00h,00h,024h,00h,00h,00h
dd offset aDoor_rf_dummy
db 08h,00h,00h,00h,052h,040h,040h,00h
dd offset aDoor_rr_dummy
db 09h,00h,00h,00h,052h,021h,040h,00h
dd offset aDoor_lf_dummy
db 0Ah,00h,00h,00h,032h,040h,040h,00h
dd offset aDoor_lr_dummy
db 0Bh,00h,00h,00h,032h,021h,040h,00h
dd offset aStatic_rotor
db 0Ch,00h,00h,00h,02h,04h,04h,00h
dd offset aMoving_rotor
db 0Dh,00h,00h,00h,02h,04h,04h,00h
dd offset aStatic_rotor2
db 0Eh,00h,00h,00h,042h,00h,04h,00h
dd offset aMoving_rotor2
db 0Fh,00h,00h,00h,042h,04h,04h,00h
dd offset aRudder
db 010h,00h,00h,00h,02h,01h,00h,00h
dd offset aElevators
db 011h,00h,00h,00h,02h,01h,00h,00h
dd offset aMisc_a
db 012h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_b
db 013h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_c
db 014h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_d
db 015h,00h,00h,00h,02h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_arm
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_c
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_d
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Dh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Eh,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_componenListMtruck:
dd offset aChassis
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rf_dummy
db 02h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rm_dummy
db 03h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf_dummy
db 05h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lm_dummy
db 06h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb_dummy
db 07h,00h,00h,00h,024h,00h,00h,00h
dd offset aDoor_rf_dummy
db 08h,00h,00h,00h,052h,050h,00h,00h
dd offset aDoor_rr_dummy
db 09h,00h,00h,00h,052h,031h,00h,00h
dd offset aDoor_lf_dummy
db 0Ah,00h,00h,00h,032h,050h,00h,00h
dd offset aDoor_lr_dummy
db 0Bh,00h,00h,00h,032h,031h,00h,00h
dd offset aBump_front_dummy
db 0Ch,00h,00h,00h,082h,00h,00h,00h
dd offset aBump_rear_dummy
db 0Dh,00h,00h,00h,02h,01h,00h,00h
dd offset aWing_rf_dummy
db 0Eh,00h,00h,00h,02h,00h,00h,00h
dd offset aWing_lf_dummy
db 0Fh,00h,00h,00h,02h,00h,00h,00h
dd offset aBonnet_dummy
db 010h,00h,00h,00h,02h,00h,00h,00h
dd offset aBoot_dummy
db 011h,00h,00h,00h,02h,01h,00h,00h
dd offset aWindscreen_dummy
db 012h,00h,00h,00h,082h,0Ch,00h,00h
dd offset aTransmission_f
db 013h,00h,00h,00h,00h,00h,00h,00h
dd offset aTransmission_r
db 014h,00h,00h,00h,00h,00h,00h,00h
dd offset aLoadbay
db 015h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_a
db 016h,00h,00h,00h,02h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_arm
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_c
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_d
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Dh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Eh,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
_componenListQuad:
dd offset aChassis
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rf_dummy
db 02h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rm_dummy
db 03h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf_dummy
db 05h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lm_dummy
db 06h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb_dummy
db 07h,00h,00h,00h,024h,00h,00h,00h
dd offset aDoor_rf_dummy
db 08h,00h,00h,00h,052h,050h,00h,00h
dd offset aDoor_rr_dummy
db 09h,00h,00h,00h,052h,031h,00h,00h
dd offset aDoor_lf_dummy
db 0Ah,00h,00h,00h,032h,050h,00h,00h
dd offset aDoor_lr_dummy
db 0Bh,00h,00h,00h,032h,031h,00h,00h
dd offset aBody_front_dummy
db 0Ch,00h,00h,00h,082h,00h,00h,00h
dd offset aBody_rear_dummy
db 0Dh,00h,00h,00h,02h,01h,00h,00h
dd offset aSuspension_rf
db 0Eh,00h,00h,00h,082h,00h,00h,00h
dd offset aSuspension_lf
db 0Fh,00h,00h,00h,082h,00h,00h,00h
dd offset aRear_axle
db 010h,00h,00h,00h,02h,01h,00h,00h
dd offset aHandlebars
db 011h,00h,00h,00h,082h,00h,00h,00h
dd offset aMisc_a
db 012h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_b
db 013h,00h,00h,00h,02h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_arm
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_c
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_d
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Dh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Eh,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_componentListBoat:
dd offset aBoat_moving_hi
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aBoat_rudder_hi
db 03h,00h,00h,00h,00h,00h,00h,00h
dd offset aBoat_flap_left
db 04h,00h,00h,00h,00h,00h,00h,00h
dd offset aBoat_flap_right
db 05h,00h,00h,00h,00h,00h,00h,00h
dd offset aBoat_rearflap_left
db 06h,00h,00h,00h,00h,00h,00h,00h
dd offset aBoat_rearflap_right
db 07h,00h,00h,00h,00h,00h,00h,00h
dd offset aStatic_prop
db 08h,00h,00h,00h,00h,01h,04h,00h
dd offset aMoving_prop
db 09h,00h,00h,00h,00h,05h,04h,00h
dd offset aStatic_prop2
db 0Ah,00h,00h,00h,00h,01h,04h,00h
dd offset aMoving_prop2
db 0Bh,00h,00h,00h,00h,05h,04h,00h
dd offset aWindscreen_hi_ok
db 02h,00h,00h,00h,00h,0Ch,00h,00h
dd offset aPed_frontseat
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_componentListTrain:
dd offset aDoor_lf_dummy
db 01h,00h,00h,00h,022h,00h,00h,00h
dd offset aDoor_rf_dummy
db 02h,00h,00h,00h,042h,00h,00h,00h
dd offset aWheel_rf1_dummy
db 03h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rf2_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rf3_dummy
db 05h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb1_dummy
db 06h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb2_dummy
db 07h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb3_dummy
db 08h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf1_dummy
db 09h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lf2_dummy
db 0Ah,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lf3_dummy
db 0Bh,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb1_dummy
db 0Ch,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb2_dummy
db 0Dh,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb3_dummy
db 0Eh,00h,00h,00h,024h,00h,00h,00h
dd offset aBogie_front
db 0Fh,00h,00h,00h,00h,00h,010h,00h
dd offset aBogie_rear
db 010h,00h,00h,00h,00h,00h,020h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_left_entry
db 09h,00h,00h,00h,019h,00h,00h,00h
dd offset aPed_mid_entry
db 0Ah,00h,00h,00h,019h,00h,00h,00h
dd offset aPed_right_entry
db 0Bh,00h,00h,00h,019h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
_componentListHeli:
dd offset aChassis_dummy
db 01h,00h,00h,00h,02h,00h,00h,00h
dd offset aToprotor
db 02h,00h,00h,00h,00h,04h,00h,00h
dd offset aBackrotor
db 03h,00h,00h,00h,00h,04h,00h,00h
dd offset aTail
db 04h,00h,00h,00h,00h,00h,00h,00h
dd offset aTopknot
db 05h,00h,00h,00h,00h,00h,00h,00h
dd offset aSkid_left
db 06h,00h,00h,00h,00h,00h,00h,00h
dd offset aSkid_right
db 07h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
_componentListFPlane:
dd offset aWheel_front_dummy
db 02h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rear_dummy
db 03h,00h,00h,00h,00h,00h,00h,00h
dd offset aPropeller
db 04h,00h,00h,00h,080h,04h,00h,00h
dd offset aLight_tailplane
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aLight_left
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aLight_right
db 02h,00h,00h,00h,09h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_componentListBike:
dd offset aChassis_dummy
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aForks_front
db 02h,00h,00h,00h,00h,00h,00h,00h
dd offset aForks_rear
db 03h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_front
db 04h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rear
db 05h,00h,00h,00h,00h,00h,00h,00h
dd offset aMudguard
db 06h,00h,00h,00h,00h,00h,00h,00h
dd offset aHandlebars
db 07h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_a
db 08h,00h,00h,00h,00h,00h,00h,00h
dd offset aMisc_b
db 09h,00h,00h,00h,00h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aBargrip
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_componentListBmx:
dd offset aChassis_dummy
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aForks_front
db 02h,00h,00h,00h,00h,00h,00h,00h
dd offset aForks_rear
db 03h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_front
db 04h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rear
db 05h,00h,00h,00h,00h,00h,00h,00h
dd offset aHandlebars
db 06h,00h,00h,00h,00h,00h,00h,00h
dd offset aChainset
db 07h,00h,00h,00h,00h,00h,00h,00h
dd offset aPedal_r
db 08h,00h,00h,00h,00h,00h,00h,00h
dd offset aPedal_l
db 09h,00h,00h,00h,00h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aBargrip
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_componentListTrailer:
dd offset aChassis
db 01h,00h,00h,00h,00h,00h,00h,00h
dd offset aWheel_rf_dummy
db 02h,00h,00h,00h,040h,00h,01h,00h
dd offset aWheel_rm_dummy
db 03h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_rb_dummy
db 04h,00h,00h,00h,044h,00h,00h,00h
dd offset aWheel_lf_dummy
db 05h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lm_dummy
db 06h,00h,00h,00h,024h,00h,00h,00h
dd offset aWheel_lb_dummy
db 07h,00h,00h,00h,024h,00h,00h,00h
dd offset aDoor_rf_dummy
db 08h,00h,00h,00h,052h,050h,00h,00h
dd offset aDoor_rr_dummy
db 09h,00h,00h,00h,052h,031h,00h,00h
dd offset aDoor_lf_dummy
db 0Ah,00h,00h,00h,032h,050h,00h,00h
dd offset aDoor_lr_dummy
db 0Bh,00h,00h,00h,032h,031h,00h,00h
dd offset aBump_front_dummy
db 0Ch,00h,00h,00h,082h,00h,00h,00h
dd offset aBump_rear_dummy
db 0Dh,00h,00h,00h,02h,01h,00h,00h
dd offset aWing_rf_dummy
db 0Eh,00h,00h,00h,02h,00h,00h,00h
dd offset aWing_lf_dummy
db 0Fh,00h,00h,00h,02h,00h,00h,00h
dd offset aBonnet_dummy
db 010h,00h,00h,00h,02h,00h,00h,00h
dd offset aBoot_dummy
db 011h,00h,00h,00h,02h,01h,00h,00h
dd offset aWindscreen_dummy
db 012h,00h,00h,00h,082h,0Ch,00h,00h
dd offset aExhaust_ok
db 013h,00h,00h,00h,02h,01h,00h,00h
dd offset aMisc_a
db 014h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_b
db 015h,00h,00h,00h,02h,00h,00h,00h
dd offset aMisc_c
db 016h,00h,00h,00h,02h,00h,00h,00h
dd offset aPed_frontseat
db 04h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_backseat
db 05h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights
db 00h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights
db 01h,00h,00h,00h,09h,00h,00h,00h
dd offset aHeadlights2
db 02h,00h,00h,00h,09h,00h,00h,00h
dd offset aTaillights2
db 03h,00h,00h,00h,09h,00h,00h,00h
dd offset aExhaust
db 06h,00h,00h,00h,09h,00h,00h,00h
dd offset aEngine
db 07h,00h,00h,00h,09h,00h,00h,00h
dd offset aPetrolcap
db 08h,00h,00h,00h,09h,00h,00h,00h
dd offset aHookup
db 09h,00h,00h,00h,09h,00h,00h,00h
dd offset aPed_arm
db 0Ah,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_c
db 0Bh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_d
db 0Ch,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_a
db 0Dh,00h,00h,00h,09h,00h,00h,00h
dd offset aMiscpos_b
db 0Eh,00h,00h,00h,09h,00h,00h,00h
dd offset aExtra1
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra2
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra3
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra4
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra5
db 00h,00h,00h,00h,01h,06h,00h,00h
dd offset aExtra6
db 00h,00h,00h,00h,01h,06h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
_ZN17CVehicleModelInfo15ms_vehicleDescsE:
dd offset _componentListCar
dd offset _componenListMtruck
dd offset _componenListQuad
dd offset _componenListHeli
dd offset _componentListPlane
dd offset _componentListBoat
dd offset _componentListTrain
dd offset _componentListHeli
dd offset _componentListFPlane
dd offset _componentListBike
dd offset _componentListBmx
dd offset _componentListTrailer
unk_8a7770:
db 05h,00h,00h,00h,07h,00h,00h,00h,02h,00h,00h,00h,04h,00h,00h,00h
unk_8a7780:
db 00h,00h,080h,03Eh
_DATA ends
end
