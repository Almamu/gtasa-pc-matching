.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aChassis_dummy
public aPed_right_entry
public aPed_mid_entry
public aPed_left_entry
public aBogie_rear
public aBogie_front
public aWheel_lb3_dummy
public aWheel_lb2_dummy
public aWheel_lb1_dummy
public aWheel_lf3_dummy
public aWheel_lf2_dummy
public aWheel_lf1_dummy
public aWheel_rb3_dummy
public aWheel_rb2_dummy
public aWheel_rb1_dummy
public aWheel_rf3_dummy
public aWheel_rf2_dummy
public aWheel_rf1_dummy
public aWindscreen_hi_ok
public aBoat_rearflap_right
public aBoat_rearflap_left
public aBoat_flap_right
public aBoat_flap_left
public aBoat_rudder_hi
public aBoat_moving_hi
public aHandlebars
public aRear_axle
public aSuspension_lf
public aSuspension_rf
public aBody_rear_dummy
public aBody_front_dummy
public aLoadbay
public aTransmission_r
public aTransmission_f
public aElevators
.rdata segment para public use32 READONLY 'CONST'
aChassis_dummy:
db 063h,068h,061h,073h,073h,069h,073h,05Fh,064h,075h,06Dh,06Dh,079h,00h,00h,00h
aPed_right_entry:
db 070h,065h,064h,05Fh,072h,069h,067h,068h,074h,05Fh,065h,06Eh,074h,072h,079h,00h
aPed_mid_entry:
db 070h,065h,064h,05Fh,06Dh,069h,064h,05Fh,065h,06Eh,074h,072h,079h,00h,00h,00h
aPed_left_entry:
db 070h,065h,064h,05Fh,06Ch,065h,066h,074h,05Fh,065h,06Eh,074h,072h,079h,00h,00h
aBogie_rear:
db 062h,06Fh,067h,069h,065h,05Fh,072h,065h,061h,072h,00h,00h
aBogie_front:
db 062h,06Fh,067h,069h,065h,05Fh,066h,072h,06Fh,06Eh,074h,00h
aWheel_lb3_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,062h,033h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_lb2_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,062h,032h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_lb1_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,062h,031h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_lf3_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,066h,033h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_lf2_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,066h,032h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_lf1_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,06Ch,066h,031h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_rb3_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,062h,033h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_rb2_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,062h,032h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_rb1_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,062h,031h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_rf3_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,066h,033h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_rf2_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,066h,032h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWheel_rf1_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,066h,031h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aWindscreen_hi_ok:
db 077h,069h,06Eh,064h,073h,063h,072h,065h,065h,06Eh,05Fh,068h,069h,05Fh,06Fh,06Bh
db 00h,00h,00h,00h
aBoat_rearflap_right:
db 062h,06Fh,061h,074h,05Fh,072h,065h,061h,072h,066h,06Ch,061h,070h,05Fh,072h,069h
db 067h,068h,074h,00h
aBoat_rearflap_left:
db 062h,06Fh,061h,074h,05Fh,072h,065h,061h,072h,066h,06Ch,061h,070h,05Fh,06Ch,065h
db 066h,074h,00h,00h
aBoat_flap_right:
db 062h,06Fh,061h,074h,05Fh,066h,06Ch,061h,070h,05Fh,072h,069h,067h,068h,074h,00h
aBoat_flap_left:
db 062h,06Fh,061h,074h,05Fh,066h,06Ch,061h,070h,05Fh,06Ch,065h,066h,074h,00h,00h
aBoat_rudder_hi:
db 062h,06Fh,061h,074h,05Fh,072h,075h,064h,064h,065h,072h,05Fh,068h,069h,00h,00h
aBoat_moving_hi:
db 062h,06Fh,061h,074h,05Fh,06Dh,06Fh,076h,069h,06Eh,067h,05Fh,068h,069h,00h,00h
aHandlebars:
db 068h,061h,06Eh,064h,06Ch,065h,062h,061h,072h,073h,00h,00h
aRear_axle:
db 072h,065h,061h,072h,05Fh,061h,078h,06Ch,065h,00h,00h,00h
aSuspension_lf:
db 073h,075h,073h,070h,065h,06Eh,073h,069h,06Fh,06Eh,05Fh,06Ch,066h,00h,00h,00h
aSuspension_rf:
db 073h,075h,073h,070h,065h,06Eh,073h,069h,06Fh,06Eh,05Fh,072h,066h,00h,00h,00h
aBody_rear_dummy:
db 062h,06Fh,064h,079h,05Fh,072h,065h,061h,072h,05Fh,064h,075h,06Dh,06Dh,079h,00h
aBody_front_dummy:
db 062h,06Fh,064h,079h,05Fh,066h,072h,06Fh,06Eh,074h,05Fh,064h,075h,06Dh,06Dh,079h
db 00h,00h,00h,00h
aLoadbay:
db 06Ch,06Fh,061h,064h,062h,061h,079h,00h
aTransmission_r:
db 074h,072h,061h,06Eh,073h,06Dh,069h,073h,073h,069h,06Fh,06Eh,05Fh,072h,00h,00h
aTransmission_f:
db 074h,072h,061h,06Eh,073h,06Dh,069h,073h,073h,069h,06Fh,06Eh,05Fh,066h,00h,00h
aElevators:
db 065h,06Ch,065h,076h,061h,074h,06Fh,072h,073h,00h,00h,00h
.rdata ends
end
