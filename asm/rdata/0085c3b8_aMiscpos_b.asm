.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aMiscpos_b
public aMiscpos_a
public aMiscpos_d
public aMiscpos_c
public aPed_arm
public aHookup
public aPetrolcap
public aEngine
public aExhaust
public aTaillights2
public aHeadlights2
public aTaillights
public aHeadlights
public aPed_backseat
public aPed_frontseat
public aMisc_e
public aMisc_d
public aMisc_c
public aMisc_b
public aMisc_a
public aExhaust_ok
public aWindscreen_dummy
public aBoot_dummy
public aBonnet_dummy
public aWing_lf_dummy
public aWing_rf_dummy
public aBump_rear_dummy
public aBump_front_dummy
public aDoor_lr_dummy
public aDoor_lf_dummy
public aDoor_rr_dummy
public aDoor_rf_dummy
public aWheel_lb_dummy
public aWheel_lm_dummy
public aWheel_lf_dummy
public aWheel_rb_dummy
public aWheel_rm_dummy
public aWheel_rf_dummy
public aChassis
.rdata segment byte public use32 READONLY 'CONST'
aMiscpos_b:
db 06Dh,069h,073h,063h,070h,06Fh,073h,05Fh,062h,00h,00h,00h
aMiscpos_a:
db 06Dh,069h,073h,063h,070h,06Fh,073h,05Fh,061h,00h,00h,00h
aMiscpos_d:
db 06Dh,069h,073h,063h,070h,06Fh,073h,05Fh,064h,00h,00h,00h
aMiscpos_c:
db 06Dh,069h,073h,063h,070h,06Fh,073h,05Fh,063h,00h,00h,00h
aPed_arm:
db 070h,065h,064h,05Fh,061h,072h,06Dh,00h
aHookup:
db 068h,06Fh,06Fh,06Bh,075h,070h,00h,00h
aPetrolcap:
db 070h,065h,074h,072h,06Fh,06Ch,063h,061h,070h,00h,00h,00h
aEngine:
db 065h,06Eh,067h,069h,06Eh,065h,00h,00h
aExhaust:
db 065h,078h,068h,061h,075h,073h,074h,00h
aTaillights2:
db 074h,061h,069h,06Ch,06Ch,069h,067h,068h,074h,073h,032h,00h
aHeadlights2:
db 068h,065h,061h,064h,06Ch,069h,067h,068h,074h,073h,032h,00h
aTaillights:
db 074h,061h,069h,06Ch,06Ch,069h,067h,068h,074h,073h,00h,00h
aHeadlights:
db 068h,065h,061h,064h,06Ch,069h,067h,068h,074h,073h,00h,00h
aPed_backseat:
db 070h,065h,064h,05Fh,062h,061h,063h,06Bh,073h,065h,061h,074h,00h,00h,00h,00h
aPed_frontseat:
db 070h,065h,064h,05Fh,066h,072h,06Fh,06Eh,074h,073h,065h,061h,074h,00h,00h,00h
aMisc_e:
db 06Dh,069h,073h,063h,05Fh,065h,00h,00h
aMisc_d:
db 06Dh,069h,073h,063h,05Fh,064h,00h,00h
aMisc_c:
db 06Dh,069h,073h,063h,05Fh,063h,00h,00h
aMisc_b:
db 06Dh,069h,073h,063h,05Fh,062h,00h,00h
aMisc_a:
db 06Dh,069h,073h,063h,05Fh,061h,00h,00h
aExhaust_ok:
db 065h,078h,068h,061h,075h,073h,074h,05Fh,06Fh,06Bh,00h,00h
aWindscreen_dummy:
db 077h,069h,06Eh,064h,073h,063h,072h,065h,065h,06Eh,05Fh,064h,075h,06Dh,06Dh,079h
db 00h,00h,00h,00h
aBoot_dummy:
db 062h,06Fh,06Fh,074h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aBonnet_dummy:
db 062h,06Fh,06Eh,06Eh,065h,074h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h,00h
aWing_lf_dummy:
db 077h,069h,06Eh,067h,05Fh,06Ch,066h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aWing_rf_dummy:
db 077h,069h,06Eh,067h,05Fh,072h,066h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aBump_rear_dummy:
db 062h,075h,06Dh,070h,05Fh,072h,065h,061h,072h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aBump_front_dummy:
db 062h,075h,06Dh,070h,05Fh,066h,072h,06Fh,06Eh,074h,05Fh,064h,075h,06Dh,06Dh,079h
db 00h,00h,00h,00h
aDoor_lr_dummy:
db 064h,06Fh,06Fh,072h,05Fh,06Ch,072h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aDoor_lf_dummy:
db 064h,06Fh,06Fh,072h,05Fh,06Ch,066h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aDoor_rr_dummy:
db 064h,06Fh,06Fh,072h,05Fh,072h,072h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aDoor_rf_dummy:
db 064h,06Fh,06Fh,072h,05Fh,072h,066h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aWheel_lb_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,062h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aWheel_lm_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,06Dh,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aWheel_lf_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,066h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aWheel_rb_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,062h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aWheel_rm_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,06Dh,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aWheel_rf_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,066h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h
aChassis:
db 063h,068h,061h,073h,073h,069h,073h,00h
.rdata ends
end
