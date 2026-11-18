.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_JELLYFISH:byte
extern MI_JELLYFISH01:byte
extern _miDolphin:byte
extern _miFish1single:byte
extern _miFish2single:byte
extern _miFish3single:byte
extern _miTurtle:byte
public unk_8d3698
public unk_8d37d0
public unk_8d37d4
public _ZN11CWaterLevel17m_bWaterFogScriptE
public unk_8d37e0
public unk_8d37e4
public unk_8d37e8
public unk_8d37ea
public unk_8d37eb
public unk_8d37ec
public unk_8d37ee
public unk_8d37ef
public unk_8d37f0
public unk_8d37f4
public unk_8d3808
public unk_8d380c
public unk_8d3810
public unk_8d3824
public unk_8d3828
public unk_8d382c
public unk_8d3830
public unk_8d3834
public unk_8d38c8
public unk_8d38e8
public aFff?33s?eiq?333?
public a@?fff?
public aA?c
public unk_8d390c
public unk_8d3910
public unk_8d3920
public unk_8d3924
public unk_8d3928
public unk_8d392c
public unk_8d3930
public unk_8d3934
_DATA segment byte public use32 'DATA'
unk_8d3698:
dd offset _miFish1single
db 01h,014h,00h,00h,00h,00h,080h,040h,00h,00h,020h,041h,00h,00h,00h,03Fh
db 00h,00h,040h,040h,00h,00h,080h,03Fh,00h,00h,060h,040h,0CDh,0CCh,0CCh,03Dh
db 0Ah,0D7h,0A3h,03Bh,00h,00h,00h,041h
dd offset _miFish2single
db 01h,014h,00h,00h,00h,00h,080h,040h,00h,00h,020h,041h,00h,00h,00h,03Fh
db 00h,00h,040h,040h,00h,00h,080h,03Fh,00h,00h,060h,040h,0CDh,0CCh,0CCh,03Dh
db 0Ah,0D7h,0A3h,03Bh,00h,00h,00h,041h
dd offset _miFish3single
db 01h,014h,00h,00h,00h,00h,080h,040h,00h,00h,020h,041h,00h,00h,00h,03Fh
db 00h,00h,040h,040h,00h,00h,080h,03Fh,00h,00h,060h,040h,0CDh,0CCh,0CCh,03Dh
db 0Ah,0D7h,0A3h,03Bh,00h,00h,00h,041h
dd offset MI_JELLYFISH
db 0Ah,019h,00h,00h,00h,00h,00h,00h,00h,00h,0A0h,041h,00h,00h,00h,03Fh
db 00h,00h,0A0h,040h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
dd offset MI_JELLYFISH01
db 0Ah,019h,00h,00h,00h,00h,00h,00h,00h,00h,0A0h,041h,00h,00h,00h,03Fh
db 00h,00h,0A0h,040h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
dd offset _miTurtle
db 01h,02h,00h,00h,00h,00h,0C0h,040h,00h,00h,0A0h,041h,00h,00h,040h,040h
db 00h,00h,0C0h,040h,00h,00h,00h,040h,00h,00h,0A0h,040h,029h,05Ch,08Fh,03Dh
db 0Ah,0D7h,0A3h,03Bh,00h,00h,040h,041h
dd offset _miDolphin
db 01h,01h,00h,00h,00h,00h,00h,041h,00h,00h,0F0h,041h,00h,00h,00h,041h
db 00h,00h,020h,041h,00h,00h,080h,040h,00h,00h,0E0h,040h,0CDh,0CCh,04Ch,03Dh
db 0Ah,0D7h,0A3h,03Bh,00h,00h,0A0h,041h,00h,00h,00h,00h
unk_8d37d0:
db 030h,00h,00h,00h
unk_8d37d4:
db 01h
_ZN11CWaterLevel17m_bWaterFogScriptE:
db 01h,00h,00h,04h,00h,00h,00h,09h,00h,00h,00h
unk_8d37e0:
db 01Ah,00h,00h,00h
unk_8d37e4:
db 00h,00h,040h,041h
unk_8d37e8:
db 0FFh,0FFh
unk_8d37ea:
db 0FFh
unk_8d37eb:
db 05h
unk_8d37ec:
db 0FFh,0FFh
unk_8d37ee:
db 0FFh
unk_8d37ef:
db 028h
unk_8d37f0:
db 0Ah,0D7h,023h,03Dh
unk_8d37f4:
db 01h,00h,00h,00h,00h,00h,00h,03Fh,08Fh,0C2h,0F5h,03Ch,00h,00h,00h,03Fh
db 0CDh,0CCh,0CCh,03Dh
unk_8d3808:
db 0A0h,00h,00h,00h
unk_8d380c:
db 05Ah,00h,00h,00h
unk_8d3810:
db 0FFh,00h,00h,00h,0C0h,00h,00h,00h,00h,00h,080h,040h,00h,00h,020h,040h
db 00h,00h,0C0h,03Fh
unk_8d3824:
db 00h,00h,00h,03Fh
unk_8d3828:
db 00h,00h,00h,03Fh
unk_8d382c:
db 00h,00h,00h,03Fh
unk_8d3830:
db 00h,00h,00h,03Fh
unk_8d3834:
db 0CDh,0CCh,0CCh,03Dh,01h,00h,00h,00h,00h,00h,0A0h,040h,064h,00h,00h,00h
db 00h,00h,00h,00h,09Ah,099h,099h,03Eh,08Fh,0C2h,0F5h,03Dh,052h,0B8h,05Eh,03Fh
db 014h,0AEh,0C7h,03Eh,03Dh,0Ah,057h,03Fh,01Fh,085h,06Bh,03Eh,08Fh,0C2h,0F5h,03Ch
db 0D7h,0A3h,070h,03Fh,07Bh,014h,0AEh,03Eh,05Ch,08Fh,042h,03Fh,0CDh,0CCh,0Ch,03Fh
db 01Fh,085h,06Bh,03Fh,071h,03Dh,08Ah,03Eh,066h,066h,0E6h,03Eh,01Fh,085h,06Bh,03Fh
db 00h,00h,00h,03Fh,05Ch,08Fh,042h,03Fh,048h,0E1h,0FAh,03Eh,08Fh,0C2h,0F5h,03Dh
db 066h,066h,026h,03Fh,0AEh,047h,0E1h,03Eh,052h,0B8h,05Eh,03Fh,0B8h,01Eh,045h,03Fh
db 0F6h,028h,0DCh,03Eh,08Fh,0C2h,0F5h,03Dh,08Fh,0C2h,075h,03Dh,052h,0B8h,05Eh,03Fh
db 0F6h,028h,0DCh,03Eh,0CDh,0CCh,0Ch,03Fh,0C3h,0F5h,028h,03Fh,07Bh,014h,0AEh,03Eh
db 00h,00h,00h,00h
unk_8d38c8:
db 00h,00h,080h,03Fh,09Ah,099h,059h,03Fh,048h,0E1h,03Ah,03Fh,0B8h,01Eh,045h,03Fh
db 00h,00h,040h,03Fh,0CDh,0CCh,04Ch,03Fh,048h,0E1h,03Ah,03Fh,0CDh,0CCh,04Ch,03Fh
unk_8d38e8:
db 00h,00h,040h,03Fh
aFff?33s?eiq?333?:
db 066h,066h,066h,03Fh,033h,033h,073h,03Fh,085h,0EBh,051h,03Fh,033h,033h,033h,03Fh
db 00h,00h
a@?fff?:
db 040h,03Fh,066h,066h,066h,03Fh,00h,00h
aA?c:
db 080h,03Fh,0E6h,00h,00h,00h
unk_8d390c:
db 0CDh,0CCh,0CCh,03Eh
unk_8d3910:
db 00h,00h,080h,03Fh,0CDh,0CCh,04Ch,03Eh,00h,00h,080h,03Fh,0CDh,0CCh,0CCh,03Eh
unk_8d3920:
db 071h,03Dh,08Ah,03Eh
unk_8d3924:
db 066h,066h,026h,03Fh
unk_8d3928:
db 0Ah,0D7h,023h,03Ch
unk_8d392c:
db 0Ah,0D7h,023h,03Dh
unk_8d3930:
db 01h,00h,00h,00h
unk_8d3934:
db 00h,00h,016h,044h
_DATA ends
end
