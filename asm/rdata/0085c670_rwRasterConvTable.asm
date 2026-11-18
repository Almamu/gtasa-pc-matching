.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public __rwRasterConvTable
public unk_85c674
public unk_85c675
.rdata segment para public use32 READONLY 'CONST'
__rwRasterConvTable:
db 00h,00h,00h,00h
unk_85c674:
db 00h
unk_85c675:
db 00h,00h,00h,019h,00h,00h,00h,010h,01h,00h,00h,017h,00h,00h,00h,010h
db 00h,00h,00h,01Ah,00h,00h,00h,010h,01h,00h,00h,032h,00h,00h,00h,08h
db 00h,00h,00h,015h,00h,00h,00h,020h,01h,00h,00h,016h,00h,00h,00h,020h
db 00h,00h,00h,050h,00h,00h,00h,010h,00h,00h,00h,04Dh,00h,00h,00h,020h
db 00h,00h,00h,047h,00h,00h,00h,020h,00h,00h,00h,018h,00h,00h,00h,010h
db 00h,00h,00h
.rdata ends
end
