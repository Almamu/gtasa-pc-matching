.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_8a6230
public unk_8a6234
_DATA segment para public use32 'DATA'
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,080h,03Fh
unk_8a6230:
db 01h,00h,00h,00h
unk_8a6234:
db 02h,00h,00h,00h,03h,00h,00h,00h,04h,00h,00h,00h,05h,00h,00h,00h
db 06h,00h,00h,00h,07h,00h,00h,00h,08h,00h,00h,00h,09h,00h,00h,00h
db 0Ah,00h,00h,00h,0Bh,00h,00h,00h
_DATA ends
end
