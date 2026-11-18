.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aPedal_l
public aPedal_r
public aChainset
public aBargrip
public aMudguard
public aWheel_rear
public aWheel_front
public aForks_rear
public aForks_front
public aLight_right
public aLight_left
public aLight_tailplane
public aPropeller
public aWheel_rear_dummy
public aWheel_front_dummy
public aSkid_right
public aSkid_left
public aTopknot
public aTail
public aBackrotor
.rdata segment byte public use32 READONLY 'CONST'
aPedal_l:
db 070h,065h,064h,061h,06Ch,05Fh,06Ch,00h
aPedal_r:
db 070h,065h,064h,061h,06Ch,05Fh,072h,00h
aChainset:
db 063h,068h,061h,069h,06Eh,073h,065h,074h,00h,00h,00h,00h
aBargrip:
db 062h,061h,072h,067h,072h,069h,070h,00h
aMudguard:
db 06Dh,075h,064h,067h,075h,061h,072h,064h,00h,00h,00h,00h
aWheel_rear:
db 077h,068h,065h,065h,06Ch,05Fh,072h,065h,061h,072h,00h,00h
aWheel_front:
db 077h,068h,065h,065h,06Ch,05Fh,066h,072h,06Fh,06Eh,074h,00h
aForks_rear:
db 066h,06Fh,072h,06Bh,073h,05Fh,072h,065h,061h,072h,00h,00h
aForks_front:
db 066h,06Fh,072h,06Bh,073h,05Fh,066h,072h,06Fh,06Eh,074h,00h
aLight_right:
db 06Ch,069h,067h,068h,074h,05Fh,072h,069h,067h,068h,074h,00h
aLight_left:
db 06Ch,069h,067h,068h,074h,05Fh,06Ch,065h,066h,074h,00h,00h
aLight_tailplane:
db 06Ch,069h,067h,068h,074h,05Fh,074h,061h,069h,06Ch,070h,06Ch,061h,06Eh,065h,00h
aPropeller:
db 070h,072h,06Fh,070h,065h,06Ch,06Ch,065h,072h,00h,00h,00h
aWheel_rear_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,072h,065h,061h,072h,05Fh,064h,075h,06Dh,06Dh,079h
db 00h,00h,00h,00h
aWheel_front_dummy:
db 077h,068h,065h,065h,06Ch,05Fh,066h,072h,06Fh,06Eh,074h,05Fh,064h,075h,06Dh,06Dh
db 079h,00h,00h,00h
aSkid_right:
db 073h,06Bh,069h,064h,05Fh,072h,069h,067h,068h,074h,00h,00h
aSkid_left:
db 073h,06Bh,069h,064h,05Fh,06Ch,065h,066h,074h,00h,00h,00h
aTopknot:
db 074h,06Fh,070h,06Bh,06Eh,06Fh,074h,00h
aTail:
db 074h,061h,069h,06Ch,00h,00h,00h,00h
aBackrotor:
db 062h,061h,063h,06Bh,072h,06Fh,074h,06Fh,072h,00h,00h,00h
.rdata ends
end
