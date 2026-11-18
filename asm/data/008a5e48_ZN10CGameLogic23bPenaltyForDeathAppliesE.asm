.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN10CGameLogic23bPenaltyForDeathAppliesE
public _ZN10CGameLogic24bPenaltyForArrestAppliesE
public _ZN10CGameLogic20bLimitPlayerDistanceE
public _ZN10CGameLogic17MaxPlayerDistanceE
public _ZN10CGameLogic18n2PlayerPedInFocusE
public AreaSanFran
public AreaLasVegas
_DATA segment byte public use32 'DATA'
_ZN10CGameLogic23bPenaltyForDeathAppliesE:
db 01h
_ZN10CGameLogic24bPenaltyForArrestAppliesE:
db 01h
_ZN10CGameLogic20bLimitPlayerDistanceE:
db 01h,00h
_ZN10CGameLogic17MaxPlayerDistanceE:
db 00h,00h,0A0h,041h
_ZN10CGameLogic18n2PlayerPedInFocusE:
db 02h,00h,00h,00h,00h,00h,00h,00h
AreaSanFran:
db 00h,00h,0E0h,041h,00h,080h,03Bh,0C5h,00h,00h,00h,00h,00h,00h,0F0h,0C1h
db 00h,00h,0A0h,0C4h,00h,00h,00h,00h,00h,00h,014h,0C3h,00h,0C0h,063h,0C4h
db 00h,00h,00h,00h,00h,080h,0F3h,0C3h,00h,00h,0BAh,0C3h,00h,00h,00h,00h
db 00h,080h,080h,0C4h,00h,00h,0D4h,0C3h,00h,00h,00h,00h,00h,020h,08Fh,0C4h
db 00h,080h,0EFh,043h,00h,00h,00h,00h,00h,0A0h,0B6h,0C4h,00h,00h,0BAh,044h
db 00h,00h,00h,00h,00h,080h,03Bh,0C5h,00h,080h,0D0h,044h,00h,00h,00h,00h
db 00h,080h,03Bh,0C5h,00h,080h,03Bh,0C5h,00h,00h,00h,00h,00h,00h,00h,00h
AreaLasVegas:
db 00h,080h,03Bh,045h,00h,0C0h,05h,044h,00h,00h,00h,00h,00h,0E0h,0DBh,044h
db 00h,00h,010h,044h,00h,00h,00h,00h,00h,040h,077h,044h,00h,040h,02Dh,044h
db 00h,00h,00h,00h,00h,00h,00h,0C3h,00h,00h,0F5h,043h,00h,00h,00h,00h
db 00h,040h,053h,0C4h,00h,0C0h,030h,044h,00h,00h,00h,00h,00h,0A0h,0B8h,0C4h
db 00h,0A0h,0D1h,044h,00h,00h,00h,00h,00h,0A0h,06h,0C5h,00h,010h,01Ch,045h
db 00h,00h,00h,00h,00h,0B0h,039h,0C5h,00h,040h,08h,045h,00h,00h,00h,00h
db 00h,080h,03Bh,0C5h,00h,080h,03Bh,045h,00h,00h,00h,00h,00h,080h,03Bh,045h
db 00h,080h,03Bh,045h,00h,00h,00h,00h
_DATA ends
end
