.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aStatic_rotor
public aWingtip_pos
public aRudder_pos
public aElevator_pos
public aAileron_pos
public aGear_r
public aGear_l
public aAileron_r
public aAileron_l
public aElevator_r
public aElevator_l
public aRudder
public aMoving_prop2
public aStatic_prop2
public aMoving_prop
public aStatic_prop
public aUg_nitro
public aUg_roof
public aUg_lights_dam
public aUg_lights
public aUg_backbullbar
public aUg_frontbullbar
public aUg_wing_right
public aUg_wing_left
public aUg_spoiler_dam
public aUg_spoiler
public aUg_bonnet_right_dam
public aUg_bonnet_left_dam
public aUg_bonnet_dam
public aUg_bonnet_right
public aUg_bonnet_left
public aUg_bonnet
public aExtra6
public aExtra5
public aExtra4
public aExtra3
public aExtra2
.rdata segment byte public use32 READONLY 'CONST'
aStatic_rotor:
db 073h,074h,061h,074h,069h,063h,05Fh,072h,06Fh,074h,06Fh,072h,00h,00h,00h,00h
aWingtip_pos:
db 077h,069h,06Eh,067h,074h,069h,070h,05Fh,070h,06Fh,073h,00h
aRudder_pos:
db 072h,075h,064h,064h,065h,072h,05Fh,070h,06Fh,073h,00h,00h
aElevator_pos:
db 065h,06Ch,065h,076h,061h,074h,06Fh,072h,05Fh,070h,06Fh,073h,00h,00h,00h,00h
aAileron_pos:
db 061h,069h,06Ch,065h,072h,06Fh,06Eh,05Fh,070h,06Fh,073h,00h
aGear_r:
db 067h,065h,061h,072h,05Fh,072h,00h,00h
aGear_l:
db 067h,065h,061h,072h,05Fh,06Ch,00h,00h
aAileron_r:
db 061h,069h,06Ch,065h,072h,06Fh,06Eh,05Fh,072h,00h,00h,00h
aAileron_l:
db 061h,069h,06Ch,065h,072h,06Fh,06Eh,05Fh,06Ch,00h,00h,00h
aElevator_r:
db 065h,06Ch,065h,076h,061h,074h,06Fh,072h,05Fh,072h,00h,00h
aElevator_l:
db 065h,06Ch,065h,076h,061h,074h,06Fh,072h,05Fh,06Ch,00h,00h
aRudder:
db 072h,075h,064h,064h,065h,072h,00h,00h
aMoving_prop2:
db 06Dh,06Fh,076h,069h,06Eh,067h,05Fh,070h,072h,06Fh,070h,032h,00h,00h,00h,00h
aStatic_prop2:
db 073h,074h,061h,074h,069h,063h,05Fh,070h,072h,06Fh,070h,032h,00h,00h,00h,00h
aMoving_prop:
db 06Dh,06Fh,076h,069h,06Eh,067h,05Fh,070h,072h,06Fh,070h,00h
aStatic_prop:
db 073h,074h,061h,074h,069h,063h,05Fh,070h,072h,06Fh,070h,00h
aUg_nitro:
db 075h,067h,05Fh,06Eh,069h,074h,072h,06Fh,00h,00h,00h,00h
aUg_roof:
db 075h,067h,05Fh,072h,06Fh,06Fh,066h,00h
aUg_lights_dam:
db 075h,067h,05Fh,06Ch,069h,067h,068h,074h,073h,05Fh,064h,061h,06Dh,00h,00h,00h
aUg_lights:
db 075h,067h,05Fh,06Ch,069h,067h,068h,074h,073h,00h,00h,00h
aUg_backbullbar:
db 075h,067h,05Fh,062h,061h,063h,06Bh,062h,075h,06Ch,06Ch,062h,061h,072h,00h,00h
aUg_frontbullbar:
db 075h,067h,05Fh,066h,072h,06Fh,06Eh,074h,062h,075h,06Ch,06Ch,062h,061h,072h,00h
aUg_wing_right:
db 075h,067h,05Fh,077h,069h,06Eh,067h,05Fh,072h,069h,067h,068h,074h,00h,00h,00h
aUg_wing_left:
db 075h,067h,05Fh,077h,069h,06Eh,067h,05Fh,06Ch,065h,066h,074h,00h,00h,00h,00h
aUg_spoiler_dam:
db 075h,067h,05Fh,073h,070h,06Fh,069h,06Ch,065h,072h,05Fh,064h,061h,06Dh,00h,00h
aUg_spoiler:
db 075h,067h,05Fh,073h,070h,06Fh,069h,06Ch,065h,072h,00h,00h
aUg_bonnet_right_dam:
db 075h,067h,05Fh,062h,06Fh,06Eh,06Eh,065h,074h,05Fh,072h,069h,067h,068h,074h,05Fh
db 064h,061h,06Dh,00h
aUg_bonnet_left_dam:
db 075h,067h,05Fh,062h,06Fh,06Eh,06Eh,065h,074h,05Fh,06Ch,065h,066h,074h,05Fh,064h
db 061h,06Dh,00h,00h
aUg_bonnet_dam:
db 075h,067h,05Fh,062h,06Fh,06Eh,06Eh,065h,074h,05Fh,064h,061h,06Dh,00h,00h,00h
aUg_bonnet_right:
db 075h,067h,05Fh,062h,06Fh,06Eh,06Eh,065h,074h,05Fh,072h,069h,067h,068h,074h,00h
aUg_bonnet_left:
db 075h,067h,05Fh,062h,06Fh,06Eh,06Eh,065h,074h,05Fh,06Ch,065h,066h,074h,00h,00h
aUg_bonnet:
db 075h,067h,05Fh,062h,06Fh,06Eh,06Eh,065h,074h,00h,00h,00h
aExtra6:
db 065h,078h,074h,072h,061h,036h,00h,00h
aExtra5:
db 065h,078h,074h,072h,061h,035h,00h,00h
aExtra4:
db 065h,078h,074h,072h,061h,034h,00h,00h
aExtra3:
db 065h,078h,074h,072h,061h,033h,00h,00h
aExtra2:
db 065h,078h,074h,072h,061h,032h,00h,00h
.rdata ends
end
