.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aLegr
public aLegl
public aUarmr
public aUarml
public aMidsection
public aChest
.rdata segment byte public use32 READONLY 'CONST'
aLegr:
db 04Ch,065h,067h,052h,00h,00h,00h,00h
aLegl:
db 04Ch,065h,067h,04Ch,00h,00h,00h,00h
aUarmr:
db 055h,041h,072h,06Dh,052h,00h,00h,00h
aUarml:
db 055h,041h,072h,06Dh,04Ch,00h,00h,00h
aMidsection:
db 04Dh,069h,064h,053h,065h,063h,074h,069h,06Fh,06Eh,00h,00h
aChest:
db 043h,068h,065h,073h,074h,00h,00h,00h
.rdata ends
end
