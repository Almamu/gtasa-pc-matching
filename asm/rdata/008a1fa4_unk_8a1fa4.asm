.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_8a1fa4
public aDirect3dcreate
public unk_8a1fb6
public aDirectinput8cr
public unk_8a1fcc
public aDirectdrawcrea
.rdata segment byte public use32 READONLY 'CONST'
unk_8a1fa4:
db 00h,00h
aDirect3dcreate:
db 044h,069h,072h,065h,063h,074h,033h,044h,043h,072h,065h,061h,074h,065h,039h,00h
unk_8a1fb6:
db 00h,00h
aDirectinput8cr:
db 044h,069h,072h,065h,063h,074h,049h,06Eh,070h,075h,074h,038h,043h,072h,065h,061h
db 074h,065h,00h,064h
unk_8a1fcc:
db 00h,00h
aDirectdrawcrea:
db 044h,069h,072h,065h,063h,074h,044h,072h,061h,077h,043h,072h,065h,061h,074h,065h
db 045h,078h,00h,06Ch,00h,00h
.rdata ends
end
