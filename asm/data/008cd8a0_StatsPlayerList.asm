.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public StatsPlayerList
public StatsMoneyList
public StatsWeaponList
public StatsCriminalList
public StatsGangList
public StatsAchievementList
public StatsMissionList
public StatsMiscList
_DATA segment para public use32 'DATA'
StatsPlayerList:
db 015h,00h,0Ah,01h,00h,00h,016h,00h,0Ah,01h,00h,00h,040h,00h,0Ah,01h
db 00h,00h,0E1h,00h,0Ah,01h,00h,00h,019h,00h,0Ah,01h,00h,00h,017h,00h
db 0Ah,01h,00h,00h,0A0h,00h,0Ah,01h,00h,00h,0DFh,00h,0Ah,01h,00h,00h
db 0E5h,00h,0Ah,01h,00h,00h,0E6h,00h,0Ah,01h,00h,00h,0A4h,00h,00h,01h
db 01h,00h,051h,00h,0Ah,00h,00h,00h,04Ah,01h,00h,01h,01h,00h,0AAh,00h
db 00h,01h,00h,00h,087h,00h,00h,01h,00h,00h,0B8h,00h,00h,00h,00h,00h
db 0BAh,00h,00h,00h,00h,00h,0BCh,00h,00h,00h,00h,00h,0B9h,00h,00h,00h
db 00h,00h,0BBh,00h,00h,00h,00h,00h,0BDh,00h,00h,00h,00h,00h,0BEh,00h
db 00h,00h,00h,00h,0C8h,00h,00h,01h,00h,00h,0E9h,00h,00h,01h,00h,00h
db 09Dh,0FFh,00h,00h,00h,00h,00h,00h
StatsMoneyList:
db 035h,00h,03h,00h,00h,00h,0Dh,00h,03h,01h,00h,00h,0Eh,00h,03h,01h
db 00h,00h,0Fh,00h,03h,01h,00h,00h,010h,00h,03h,01h,00h,00h,01Eh,00h
db 03h,01h,00h,00h,01Fh,00h,03h,01h,00h,00h,021h,00h,03h,01h,00h,00h
db 036h,00h,03h,01h,00h,00h,037h,00h,03h,01h,00h,00h,014h,00h,03h,01h
db 00h,00h,03Eh,00h,03h,01h,00h,00h,023h,00h,03h,00h,00h,00h,025h,00h
db 03h,00h,00h,00h,04Eh,01h,03h,00h,01h,00h,026h,00h,03h,00h,00h,00h
db 027h,00h,03h,00h,00h,00h,029h,00h,03h,00h,00h,00h,028h,00h,03h,00h
db 00h,00h,09Dh,0FFh,00h,00h,00h,00h
StatsWeaponList:
db 048h,01h,00h,01h,01h,00h,049h,01h,00h,01h,01h,00h,07Eh,00h,00h,01h
db 00h,00h,07Fh,00h,00h,01h,00h,00h,080h,00h,00h,01h,00h,00h,09Dh,0FFh
db 00h,00h,00h,00h,00h,00h,00h,00h
StatsCriminalList:
db 0BFh,00h,00h,00h,00h,00h,0C0h,00h,00h,00h,00h,00h,0B6h,00h,00h,00h
db 00h,00h,0B7h,00h,00h,00h,00h,00h,0C2h,00h,00h,00h,00h,00h,083h,00h
db 00h,01h,00h,00h,084h,00h,00h,01h,00h,00h,085h,00h,00h,01h,00h,00h
db 09Bh,00h,00h,00h,00h,00h,0D9h,00h,00h,00h,00h,00h,0DAh,00h,00h,00h
db 00h,00h,045h,01h,00h,01h,01h,00h,044h,01h,00h,01h,01h,00h,078h,00h
db 00h,01h,00h,00h,079h,00h,00h,01h,00h,00h,07Ah,00h,00h,01h,00h,00h
db 07Bh,00h,00h,01h,00h,00h,07Ch,00h,00h,01h,00h,00h,07Dh,00h,03h,01h
db 00h,00h,081h,00h,00h,01h,00h,00h,082h,00h,00h,01h,00h,00h,0D8h,00h
db 00h,01h,00h,00h,0B0h,00h,00h,00h,00h,00h,0B1h,00h,00h,01h,00h,00h
db 09Dh,0FFh,00h,00h,00h,00h,00h,00h
StatsGangList:
db 043h,01h,00h,01h,01h,00h,0EAh,00h,00h,00h,00h,00h,0EBh,00h,00h,00h
db 00h,00h,051h,01h,00h,00h,01h,00h,0ECh,00h,00h,00h,00h,00h,0EDh,00h
db 00h,00h,00h,00h,0EEh,00h,00h,00h,00h,00h,0A3h,00h,00h,00h,00h,00h
db 0EFh,00h,00h,00h,00h,00h,0F0h,00h,00h,00h,00h,00h,04Bh,01h,00h,01h
db 01h,00h,04Ch,01h,00h,01h,01h,00h,04Dh,01h,00h,01h,01h,00h,09Dh,0FFh
db 00h,00h,00h,00h,00h,00h,00h,00h
StatsAchievementList:
db 0FCh,00h,00h,00h,01h,00h,0FDh,00h,00h,00h,01h,00h,0FEh,00h,00h,00h
db 01h,00h,0FFh,00h,00h,00h,01h,00h,00h,01h,00h,00h,01h,00h,01h,01h
db 00h,00h,01h,00h,03h,00h,07h,00h,00h,00h,01Ah,00h,07h,00h,00h,00h
db 04h,00h,07h,00h,00h,00h,01Bh,00h,07h,00h,00h,00h,05h,00h,07h,00h
db 00h,00h,06h,00h,07h,00h,00h,00h,07h,00h,07h,00h,00h,00h,08h,00h
db 07h,00h,00h,00h,09h,00h,07h,00h,00h,00h,01Ch,00h,07h,00h,00h,00h
db 0A9h,00h,00h,01h,01h,00h,0ADh,00h,00h,01h,01h,00h,02Ch,00h,09h,00h
db 00h,00h,01Dh,00h,07h,00h,00h,00h,02Dh,00h,09h,00h,00h,00h,08Fh,00h
db 00h,01h,01h,00h,090h,00h,00h,01h,01h,00h,091h,00h,00h,01h,01h,00h
db 0Ah,00h,07h,01h,00h,00h,011h,00h,09h,01h,00h,00h,0Bh,00h,07h,01h
db 00h,00h,012h,00h,09h,01h,00h,00h,0Ch,00h,07h,01h,00h,00h,013h,00h
db 09h,01h,00h,00h,08Bh,00h,07h,01h,00h,00h,08Ch,00h,00h,01h,00h,00h
db 08Dh,00h,04h,01h,00h,00h,08Eh,00h,04h,01h,00h,00h,034h,00h,09h,01h
db 00h,00h,033h,00h,09h,01h,00h,00h,09Ch,00h,00h,00h,00h,00h,02h,00h
db 07h,00h,00h,00h,02Eh,00h,05h,00h,00h,00h,02Fh,00h,05h,00h,00h,00h
db 0CDh,00h,00h,00h,00h,00h,0CEh,00h,00h,00h,00h,00h,0CFh,00h,00h,00h
db 00h,00h,0D0h,00h,00h,00h,00h,00h,0D1h,00h,00h,00h,00h,00h,042h,01h
db 00h,01h,01h,00h,0E7h,00h,00h,01h,01h,00h,0F3h,00h,00h,01h,01h,00h
db 0F1h,00h,00h,01h,01h,00h,09Dh,0FFh,00h,00h,00h,00h,00h,00h,00h,00h
StatsMissionList:
db 092h,00h,00h,01h,00h,00h,093h,00h,00h,01h,00h,00h,09Dh,00h,00h,00h
db 00h,00h,098h,00h,00h,00h,00h,00h,09Fh,00h,00h,00h,00h,00h,099h,00h
db 00h,00h,00h,00h,09Eh,00h,00h,00h,00h,00h,097h,00h,00h,00h,00h,00h
db 095h,00h,03h,00h,00h,00h,096h,00h,00h,00h,00h,00h,0A1h,00h,00h,00h
db 00h,00h,0A2h,00h,03h,00h,00h,00h,0D2h,00h,00h,00h,00h,00h,0ABh,00h
db 00h,00h,00h,00h,024h,00h,03h,00h,00h,00h,0D5h,00h,00h,00h,01h,00h
db 0D6h,00h,00h,00h,00h,00h,0C9h,00h,03h,00h,00h,00h,0CAh,00h,09h,00h
db 00h,00h,09Ah,00h,00h,00h,00h,00h,0A6h,00h,00h,00h,00h,00h,0A7h,00h
db 00h,00h,01h,00h,0A8h,00h,00h,00h,01h,00h,0F6h,00h,09h,00h,00h,00h
db 0F7h,00h,09h,00h,00h,00h,0F8h,00h,09h,00h,00h,00h,0F9h,00h,09h,00h
db 00h,00h,0FAh,00h,09h,00h,00h,00h,0ACh,00h,00h,00h,00h,00h,030h,00h
db 09h,00h,00h,00h,0D4h,00h,09h,00h,00h,00h,0DDh,00h,00h,00h,00h,00h
db 0DCh,00h,09h,00h,00h,00h,0DBh,00h,09h,00h,00h,00h,031h,00h,09h,00h
db 00h,00h,0DEh,00h,09h,00h,00h,00h,0AEh,00h,00h,00h,01h,00h,0AFh,00h
db 00h,00h,01h,00h,0B3h,00h,09h,00h,00h,00h,0B2h,00h,00h,00h,00h,00h
db 0D3h,00h,00h,00h,00h,00h,0D7h,00h,00h,00h,00h,00h,02h,01h,00h,00h
db 00h,00h,03h,01h,09h,00h,00h,00h,04h,01h,00h,00h,00h,00h,05h,01h
db 09h,00h,00h,00h,06h,01h,00h,00h,00h,00h,07h,01h,09h,00h,00h,00h
db 08h,01h,00h,00h,00h,00h,09h,01h,09h,00h,00h,00h,0Ah,01h,00h,00h
db 00h,00h,0Bh,01h,09h,00h,00h,00h,0Ch,01h,00h,00h,00h,00h,0Dh,01h
db 09h,00h,00h,00h,0Eh,01h,00h,00h,00h,00h,0Fh,01h,09h,00h,00h,00h
db 010h,01h,00h,00h,00h,00h,011h,01h,09h,00h,00h,00h,012h,01h,00h,00h
db 00h,00h,013h,01h,09h,00h,00h,00h,014h,01h,00h,00h,00h,00h,015h,01h
db 09h,00h,00h,00h,016h,01h,00h,00h,00h,00h,017h,01h,09h,00h,00h,00h
db 018h,01h,00h,00h,00h,00h,019h,01h,09h,00h,00h,00h,01Ah,01h,00h,00h
db 00h,00h,01Bh,01h,09h,00h,00h,00h,01Ch,01h,00h,00h,00h,00h,01Dh,01h
db 09h,00h,00h,00h,01Eh,01h,00h,00h,00h,00h,01Fh,01h,09h,00h,00h,00h
db 020h,01h,00h,00h,00h,00h,021h,01h,09h,00h,00h,00h,022h,01h,00h,00h
db 00h,00h,023h,01h,09h,00h,00h,00h,024h,01h,00h,00h,00h,00h,025h,01h
db 09h,00h,00h,00h,026h,01h,00h,00h,00h,00h,027h,01h,09h,00h,00h,00h
db 028h,01h,09h,00h,00h,00h,029h,01h,09h,00h,00h,00h,02Ah,01h,09h,00h
db 00h,00h,02Bh,01h,09h,00h,00h,00h,02Ch,01h,09h,00h,00h,00h,02Dh,01h
db 09h,00h,00h,00h,09Dh,0FFh,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
StatsMiscList:
db 00h,00h,00h,01h,01h,00h,040h,01h,00h,01h,01h,00h,086h,00h,00h,01h
db 00h,00h,088h,00h,00h,01h,00h,00h,089h,00h,00h,00h,00h,00h,08Ah,00h
db 00h,01h,00h,00h,046h,01h,00h,01h,01h,00h,047h,01h,00h,01h,01h,00h
db 0C3h,00h,00h,00h,00h,00h,0C4h,00h,00h,00h,00h,00h,0C5h,00h,00h,00h
db 00h,00h,0C6h,00h,00h,00h,00h,00h,09Dh,0FFh,00h,00h,00h,00h
_DATA ends
end
