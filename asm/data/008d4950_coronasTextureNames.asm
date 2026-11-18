.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _coronasTextureNames
public aCoronastar_0
public aCoronamoon
public aCoronareflect
public aCoronaheadlightline
public aCoronaringb
public _coronasAlphaNames
public aCoronareflectm
public _ZN8CCoronas10LightsMultE
public _ZN8CCoronas8MoonSizeE
public unk_8d4b68
public unk_8d4d88
public unk_8d4d98
_DATA segment para public use32 'DATA'
_coronasTextureNames:
db 063h,06Fh,072h,06Fh,06Eh,061h,073h,074h,061h,072h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCoronastar_0:
db 063h,06Fh,072h,06Fh,06Eh,061h,073h,074h,061h,072h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCoronamoon:
db 063h,06Fh,072h,06Fh,06Eh,061h,06Dh,06Fh,06Fh,06Eh,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCoronareflect:
db 063h,06Fh,072h,06Fh,06Eh,061h,072h,065h,066h,06Ch,065h,063h,074h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCoronaheadlightline:
db 063h,06Fh,072h,06Fh,06Eh,061h,068h,065h,061h,064h,06Ch,069h,067h,068h,074h,06Ch
db 069h,06Eh,065h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h
aCoronaringb:
db 063h,06Fh,072h,06Fh,06Eh,061h,072h,069h,06Eh,067h,062h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
_coronasAlphaNames:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCoronareflectm:
db 063h,06Fh,072h,06Fh,06Eh,061h,072h,065h,066h,06Ch,065h,063h,074h,06Dh,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h
_ZN8CCoronas10LightsMultE:
db 00h,00h,080h,03Fh
_ZN8CCoronas8MoonSizeE:
db 03h,00h,00h,00h,00h,00h,00h,00h
unk_8d4b68:
db 00h,00h,080h,040h,00h,00h,00h,041h,024h,00h,01Eh,00h,018h,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,040h,040h,033h,033h,033h,041h,018h,00h,012h,00h
db 0Fh,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,00h,040h,00h,00h,00h,041h
db 018h,00h,0Ch,00h,0Ch,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,0C0h,03Fh
db 09Ah,099h,019h,041h,036h,00h,036h,00h,030h,00h,0C8h,00h,04h,00h,00h,00h
db 00h,00h,0A0h,03Fh,00h,00h,00h,041h,018h,00h,018h,00h,012h,00h,0C8h,00h
db 04h,00h,00h,00h,0CDh,0CCh,04Ch,03Fh,033h,033h,0B3h,041h,024h,00h,01Eh,00h
db 018h,00h,0C8h,00h,04h,00h,00h,00h,09Ah,099h,019h,03Fh,0CDh,0CCh,0CCh,040h
db 018h,00h,0Fh,00h,0Ch,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,080h,03Eh
db 00h,00h,080h,041h,024h,00h,01Eh,00h,01Eh,00h,0C8h,00h,04h,00h,00h,00h
db 0CDh,0CCh,0CCh,03Dh,09Ah,099h,019h,041h,012h,00h,012h,00h,012h,00h,0C8h,00h
db 04h,00h,00h,00h,0CDh,0CCh,04Ch,03Dh,033h,033h,0B3h,041h,024h,00h,01Eh,00h
db 018h,00h,0C8h,00h,04h,00h,00h,00h,08Fh,0C2h,0F5h,0BCh,09Ah,099h,099h,040h
db 012h,00h,012h,00h,012h,00h,0C8h,00h,04h,00h,00h,00h,0CDh,0CCh,0CCh,0BDh
db 09Ah,099h,019h,041h,02Ah,00h,02Ah,00h,02Ah,00h,0C8h,00h,04h,00h,00h,00h
db 09Ah,099h,099h,0BEh,00h,00h,00h,041h,012h,00h,06h,00h,06h,00h,0C8h,00h
db 04h,00h,00h,00h,0CDh,0CCh,0CCh,0BEh,00h,00h,0C0h,042h,012h,00h,0Ch,00h
db 09h,00h,0C8h,00h,04h,00h,00h,00h,0CDh,0CCh,0Ch,0BFh,0CDh,0CCh,0CCh,040h
db 012h,00h,012h,00h,0Ch,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,040h,0BFh
db 033h,033h,0B3h,041h,02Ah,00h,018h,00h,012h,00h,0C8h,00h,04h,00h,00h,00h
db 066h,066h,066h,0BFh,0B8h,01Eh,05h,041h,015h,00h,0Ch,00h,012h,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,080h,0BFh,0CDh,0CCh,08Ch,041h,02Ah,00h,0Dh,00h
db 012h,00h,0C8h,00h,04h,00h,00h,00h,09Ah,099h,099h,0BFh,033h,033h,0B3h,040h
db 015h,00h,0Ch,00h,0Ch,00h,0C8h,00h,04h,00h,00h,00h,0CDh,0CCh,0ACh,0BFh
db 067h,066h,066h,041h,02Ah,00h,02Ah,00h,018h,00h,0C8h,00h,04h,00h,00h,00h
db 09Ah,099h,0D9h,0BFh,08Fh,0C2h,0ADh,042h,015h,00h,0Fh,00h,0Fh,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,00h,0C0h,00h,00h,00h,041h,030h,00h,01Eh,00h
db 01Eh,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,020h,0C0h,067h,066h,0E6h,040h
db 015h,00h,0Fh,00h,0Ch,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,040h,0C0h
db 033h,033h,0B3h,041h,02Ah,00h,01Eh,00h,018h,00h,0C8h,00h,04h,00h,00h,00h
db 00h,00h,0C0h,0C0h,09Ah,099h,019h,042h,02Ah,00h,02Ah,00h,01Eh,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,010h,0C1h,033h,033h,0B3h,041h,02Ah,00h,01Eh,00h
db 024h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 0FFh,00h,0FFh,00h,0FFh,00h,0FFh,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d4d88:
db 00h,00h,080h,040h,00h,00h,0A0h,040h,03Ch,00h,03Ch,00h,03Ch,00h,0C8h,00h
unk_8d4d98:
db 04h,00h,00h,00h,00h,00h,040h,040h,00h,00h,0E0h,040h,028h,00h,028h,00h
db 028h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,00h,040h,00h,00h,0A0h,040h
db 028h,00h,028h,00h,028h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,0C0h,03Fh
db 00h,00h,0C0h,040h,05Ah,00h,05Ah,00h,05Ah,00h,0C8h,00h,04h,00h,00h,00h
db 00h,00h,0A0h,03Fh,00h,00h,0A0h,040h,028h,00h,028h,00h,028h,00h,0C8h,00h
db 04h,00h,00h,00h,0CDh,0CCh,04Ch,03Fh,00h,00h,060h,041h,03Ch,00h,03Ch,00h
db 03Ch,00h,0C8h,00h,04h,00h,00h,00h,09Ah,099h,019h,03Fh,00h,00h,080h,040h
db 028h,00h,028h,00h,028h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,080h,03Eh
db 00h,00h,020h,041h,03Ch,00h,03Ch,00h,03Ch,00h,0C8h,00h,04h,00h,00h,00h
db 0CDh,0CCh,0CCh,03Dh,00h,00h,0C0h,040h,01Eh,00h,01Eh,00h,01Eh,00h,0C8h,00h
db 04h,00h,00h,00h,0CDh,0CCh,04Ch,03Dh,00h,00h,060h,041h,032h,00h,032h,00h
db 032h,00h,0C8h,00h,04h,00h,00h,00h,08Fh,0C2h,0F5h,0BCh,00h,00h,040h,040h
db 01Eh,00h,01Eh,00h,01Eh,00h,0C8h,00h,04h,00h,00h,00h,0CDh,0CCh,0CCh,0BDh
db 00h,00h,0C0h,040h,03Ch,00h,03Ch,00h,03Ch,00h,0C8h,00h,04h,00h,00h,00h
db 09Ah,099h,099h,0BEh,00h,00h,0A0h,040h,01Eh,00h,01Eh,00h,01Eh,00h,0C8h,00h
db 04h,00h,00h,00h,0CDh,0CCh,0CCh,0BEh,00h,00h,070h,042h,01Eh,00h,01Eh,00h
db 01Eh,00h,0C8h,00h,04h,00h,00h,00h,0CDh,0CCh,0Ch,0BFh,00h,00h,080h,040h
db 028h,00h,028h,00h,028h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,040h,0BFh
db 00h,00h,060h,041h,032h,00h,032h,00h,032h,00h,0C8h,00h,04h,00h,00h,00h
db 066h,066h,066h,0BFh,066h,066h,0A6h,040h,023h,00h,023h,00h,023h,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,080h,0BFh,00h,00h,030h,041h,037h,00h,037h,00h
db 037h,00h,0C8h,00h,04h,00h,00h,00h,09Ah,099h,099h,0BFh,00h,00h,060h,040h
db 023h,00h,023h,00h,023h,00h,0C8h,00h,04h,00h,00h,00h,0CDh,0CCh,0ACh,0BFh
db 00h,00h,010h,041h,032h,00h,032h,00h,032h,00h,0C8h,00h,04h,00h,00h,00h
db 09Ah,099h,0D9h,0BFh,033h,033h,059h,042h,023h,00h,023h,00h,023h,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,00h,0C0h,00h,00h,0A0h,040h,032h,00h,032h,00h
db 032h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,020h,0C0h,00h,00h,090h,040h
db 023h,00h,023h,00h,023h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,040h,0C0h
db 00h,00h,060h,041h,032h,00h,032h,00h,032h,00h,0C8h,00h,04h,00h,00h,00h
db 00h,00h,0C0h,0C0h,00h,00h,0C0h,041h,046h,00h,046h,00h,046h,00h,0C8h,00h
db 04h,00h,00h,00h,00h,00h,010h,0C1h,00h,00h,060h,041h,046h,00h,032h,00h
db 046h,00h,0C8h,00h,04h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 0FFh,00h,0FFh,00h,0FFh,00h,0FFh,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 0A8h,0Bh,0FAh,095h,0A8h,0C0h,024h,01h,037h,028h,0FAh,072h,064h,09Dh,018h,0FFh
db 03h,0D9h,029h,076h,0A7h,0E7h,0FAh,027h,05Dh,034h,075h,061h,04Dh,0CBh,0D8h,0C1h
db 0C8h,059h,05Ah,086h,040h,01h,034h,028h,047h,04Fh,0Ah,09Ah,044h,04Fh,048h,0F7h
db 0DBh,0B5h,019h,04Fh,057h,024h,03Ah,0C4h,0F5h,06Eh,065h,03Ah,0A5h,0E6h,0A0h,0F4h
db 0B8h,032h,05Ah,086h,018h,0D8h,04h,030h,0D7h,037h,0Ah,09Ah,054h,076h,08h,0D8h
db 0C3h,03Ch,059h,0EBh,067h,0C8h,022h,04Bh,0CDh,04Bh,095h,0AFh,04Dh,0CBh,0E8h,0E8h
db 0E8h,0A7h,08Ah,0FBh,090h,0C4h,054h,076h,027h,01h,0EAh,04Bh,014h,0D4h,028h,0A9h
db 0EBh,0DCh,059h,0EBh,087h,099h,0FAh,027h,0EDh,099h,0EDh,04Dh,065h,04Ah,070h,07Fh
_DATA ends
end
