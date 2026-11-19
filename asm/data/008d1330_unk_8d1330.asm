.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_8d1330
public gaGangColoursR
public unk_8d1345
public unk_8d1346
public gaGangColoursG
public unk_8d1351
public unk_8d1352
public gaGangColoursB
public unk_8d135d
public unk_8d135e
_DATA segment para public use32 'DATA'
unk_8d1330:
db 0FFh,0FFh,00h,00h,00h,00h,0F0h,041h,00h,00h,0Ch,042h,00h,00h,020h,042h
db 00h,00h,020h,042h
gaGangColoursR:
db 0C8h
unk_8d1345:
db 046h
unk_8d1346:
db 0FFh,00h,0FFh,0C8h,0F0h,00h,0FFh,0FFh,00h,00h
gaGangColoursG:
db 00h
unk_8d1351:
db 0C8h
unk_8d1352:
db 0C8h,00h,0DCh,0C8h,08Ch,0C8h,0FFh,0FFh,00h,00h
gaGangColoursB:
db 0C8h
unk_8d135d:
db 00h
unk_8d135e:
db 00h,0C8h,0BEh,0C8h,0F0h,0FFh,0FFh,0FFh,00h,00h
_DATA ends
end
