.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aArrow:byte
extern aArrowa:byte
extern aBack2:byte
extern aBack3:byte
extern aBack4:byte
extern aBack5:byte
extern aBack6:byte
extern aBack7:byte
extern aBack8:byte
extern aBack8_right:byte
extern aBack8_top:byte
extern aCrosshair_0:byte
extern aCrosshaira:byte
extern aMap:byte
extern aMouse:byte
extern aMousea:byte
extern aRadio_bounce:byte
extern aRadio_csr:byte
extern aRadio_kdst:byte
extern aRadio_kjah:byte
extern aRadio_krose:byte
extern aRadio_mastersounds:byte
extern aRadio_playback:byte
extern aRadio_radiox:byte
extern aRadio_rls:byte
extern aRadio_sfur:byte
extern aRadio_tplayer:byte
extern aRadio_wctr:byte
extern gta_empty_string:byte
public FrontEndFilenames
public frontend2TexNames
public frontend3TexNames
public fronendpcTexNames
_DATA segment byte public use32 'DATA'
FrontEndFilenames:
dd offset aArrow
dd offset aArrowa
dd offset aRadio_playback
dd offset gta_empty_string
dd offset aRadio_krose
dd offset gta_empty_string
dd offset aRadio_kdst
dd offset gta_empty_string
dd offset aRadio_bounce
dd offset gta_empty_string
dd offset aRadio_sfur
dd offset gta_empty_string
dd offset aRadio_rls
dd offset gta_empty_string
dd offset aRadio_radiox
dd offset gta_empty_string
dd offset aRadio_csr
dd offset gta_empty_string
dd offset aRadio_kjah
dd offset gta_empty_string
dd offset aRadio_mastersounds
dd offset gta_empty_string
dd offset aRadio_wctr
dd offset gta_empty_string
dd offset aRadio_tplayer
dd offset gta_empty_string
frontend2TexNames:
dd offset aBack2
dd offset gta_empty_string
dd offset aBack3
dd offset gta_empty_string
dd offset aBack4
dd offset gta_empty_string
dd offset aBack5
dd offset gta_empty_string
dd offset aBack6
dd offset gta_empty_string
dd offset aBack7
dd offset gta_empty_string
dd offset aBack8
dd offset gta_empty_string
dd offset aMap
dd offset gta_empty_string
frontend3TexNames:
dd offset aBack8_top
dd offset gta_empty_string
dd offset aBack8_right
dd offset gta_empty_string
fronendpcTexNames:
dd offset aMouse
dd offset aMousea
dd offset aCrosshair_0
dd offset aCrosshaira
_DATA ends
end
