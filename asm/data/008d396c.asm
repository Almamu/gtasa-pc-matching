.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aHandling_cfg:byte
public VehicleNames
public aBravura
public aBuffalo
public aLinerun
public aPeren
public aSentinel
public aDumper
public aFiretruk
public aTrash
public aStretch_0
public aManana
public aInfernus
public aVoodoo
public aPony
public aMule
public aCheetah
public aAmbulan
public aMoonbeam
public aEsperant
public aTaxi_0
public aWashing
public aBobcat
public aMrwhoop
public aBfinject
public aPremier
public aEnforcer
public aSecurica
public aBanshee
public aBus
public aRhino
public aBarracks
public aHotknife
public aArtict1
public aPrevion
public aCoach
public aCabbie
public aStallion
public aRumpo
public aRcbandit
public aRomero
public aPacker
public aMonster
public aAdmiral
public aTram
public aAirtrain
public aArtict2
public aTurismo
public aFlatbed
public aYankee
public aGolfcart
public aSolair
public aTopfun
public aGlendale
public aOceanic
public aPatriot
public aHermes
public aSabre
public aZr350
public aWalton
public aRegina
public aComet
public aBurrito
public aCamper
public aBaggage
public aDozer
public aRancher
public aFbiranch
public aVirgo
public aGreenwoo
public aHotring
public aSandking
public aBlistac
public aBoxville
public aBenson
public aMesa
public aBloodra
public aBloodrb
public aSupergt
public aElegant
public aJourney
public aPetrol
public aRdtrain
public aNebula
public aMajestic
public aBuccanee
public aCement
public aTowtruck
public aFortune
public aCadrona
public aFbitruck
public aWillard
public aForklift
public aTractor
public aCombine
public aFeltzer
public aRemingtn
public aSlamvan
public aBlade
public aFreight
public aStreak
public aVincent
public aBullet
public aClover
public aSadler
public aRanger
public aHustler
public aIntruder
public aPrimo
public aTampa
public aSunrise
public aMerit
public aUtility
public aYosemite
public aWindsor
public aMtruck_a
public aMtruck_b
public aUranus
public aJester
public aSultan
public aStratum
public aElegy
public aRctiger
public aFlash
public aTahoma
public aSavanna
public aBandito
public aFreiflat
public aCstreak
public aKart
public aMower
public aDune
public aSweeper
public aBroadway
public aTornado
public aDft30
public aHuntley
public aStafford
public aNewsvan
public aTug
public aPetrotr
public aEmperor
public aFloat_0
public aEuros
public aHotdog
public aClub
public aArtict3
public aRccam
public aPolice_la
_DATA segment byte public use32 'DATA'
db 00h,00h,00h,00h
dd offset aHandling_cfg
db 00h,00h,00h,00h
VehicleNames:
db 04Ch,041h,04Eh,044h,053h,054h,041h,04Ch,00h,00h,00h,00h,00h,00h
aBravura:
db 042h,052h,041h,056h,055h,052h,041h,00h,00h,00h,00h,00h,00h,00h
aBuffalo:
db 042h,055h,046h,046h,041h,04Ch,04Fh,00h,00h,00h,00h,00h,00h,00h
aLinerun:
db 04Ch,049h,04Eh,045h,052h,055h,04Eh,00h,00h,00h,00h,00h,00h,00h
aPeren:
db 050h,045h,052h,045h,04Eh,00h,00h,00h,00h,00h,00h,00h,00h,00h
aSentinel:
db 053h,045h,04Eh,054h,049h,04Eh,045h,04Ch,00h,00h,00h,00h,00h,00h
aDumper:
db 044h,055h,04Dh,050h,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aFiretruk:
db 046h,049h,052h,045h,054h,052h,055h,04Bh,00h,00h,00h,00h,00h,00h
aTrash:
db 054h,052h,041h,053h,048h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aStretch_0:
db 053h,054h,052h,045h,054h,043h,048h,00h,00h,00h,00h,00h,00h,00h
aManana:
db 04Dh,041h,04Eh,041h,04Eh,041h,00h,00h,00h,00h,00h,00h,00h,00h
aInfernus:
db 049h,04Eh,046h,045h,052h,04Eh,055h,053h,00h,00h,00h,00h,00h,00h
aVoodoo:
db 056h,04Fh,04Fh,044h,04Fh,04Fh,00h,00h,00h,00h,00h,00h,00h,00h
aPony:
db 050h,04Fh,04Eh,059h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aMule:
db 04Dh,055h,04Ch,045h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCheetah:
db 043h,048h,045h,045h,054h,041h,048h,00h,00h,00h,00h,00h,00h,00h
aAmbulan:
db 041h,04Dh,042h,055h,04Ch,041h,04Eh,00h,00h,00h,00h,00h,00h,00h
aMoonbeam:
db 04Dh,04Fh,04Fh,04Eh,042h,045h,041h,04Dh,00h,00h,00h,00h,00h,00h
aEsperant:
db 045h,053h,050h,045h,052h,041h,04Eh,054h,00h,00h,00h,00h,00h,00h
aTaxi_0:
db 054h,041h,058h,049h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aWashing:
db 057h,041h,053h,048h,049h,04Eh,047h,00h,00h,00h,00h,00h,00h,00h
aBobcat:
db 042h,04Fh,042h,043h,041h,054h,00h,00h,00h,00h,00h,00h,00h,00h
aMrwhoop:
db 04Dh,052h,057h,048h,04Fh,04Fh,050h,00h,00h,00h,00h,00h,00h,00h
aBfinject:
db 042h,046h,049h,04Eh,04Ah,045h,043h,054h,00h,00h,00h,00h,00h,00h
aPremier:
db 050h,052h,045h,04Dh,049h,045h,052h,00h,00h,00h,00h,00h,00h,00h
aEnforcer:
db 045h,04Eh,046h,04Fh,052h,043h,045h,052h,00h,00h,00h,00h,00h,00h
aSecurica:
db 053h,045h,043h,055h,052h,049h,043h,041h,00h,00h,00h,00h,00h,00h
aBanshee:
db 042h,041h,04Eh,053h,048h,045h,045h,00h,00h,00h,00h,00h,00h,00h
aBus:
db 042h,055h,053h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aRhino:
db 052h,048h,049h,04Eh,04Fh,00h,00h,00h,00h,00h,00h,00h,00h,00h
aBarracks:
db 042h,041h,052h,052h,041h,043h,04Bh,053h,00h,00h,00h,00h,00h,00h
aHotknife:
db 048h,04Fh,054h,04Bh,04Eh,049h,046h,045h,00h,00h,00h,00h,00h,00h
aArtict1:
db 041h,052h,054h,049h,043h,054h,031h,00h,00h,00h,00h,00h,00h,00h
aPrevion:
db 050h,052h,045h,056h,049h,04Fh,04Eh,00h,00h,00h,00h,00h,00h,00h
aCoach:
db 043h,04Fh,041h,043h,048h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aCabbie:
db 043h,041h,042h,042h,049h,045h,00h,00h,00h,00h,00h,00h,00h,00h
aStallion:
db 053h,054h,041h,04Ch,04Ch,049h,04Fh,04Eh,00h,00h,00h,00h,00h,00h
aRumpo:
db 052h,055h,04Dh,050h,04Fh,00h,00h,00h,00h,00h,00h,00h,00h,00h
aRcbandit:
db 052h,043h,042h,041h,04Eh,044h,049h,054h,00h,00h,00h,00h,00h,00h
aRomero:
db 052h,04Fh,04Dh,045h,052h,04Fh,00h,00h,00h,00h,00h,00h,00h,00h
aPacker:
db 050h,041h,043h,04Bh,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aMonster:
db 04Dh,04Fh,04Eh,053h,054h,045h,052h,00h,00h,00h,00h,00h,00h,00h
aAdmiral:
db 041h,044h,04Dh,049h,052h,041h,04Ch,00h,00h,00h,00h,00h,00h,00h
aTram:
db 054h,052h,041h,04Dh,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aAirtrain:
db 041h,049h,052h,054h,052h,041h,049h,04Eh,00h,00h,00h,00h,00h,00h
aArtict2:
db 041h,052h,054h,049h,043h,054h,032h,00h,00h,00h,00h,00h,00h,00h
aTurismo:
db 054h,055h,052h,049h,053h,04Dh,04Fh,00h,00h,00h,00h,00h,00h,00h
aFlatbed:
db 046h,04Ch,041h,054h,042h,045h,044h,00h,00h,00h,00h,00h,00h,00h
aYankee:
db 059h,041h,04Eh,04Bh,045h,045h,00h,00h,00h,00h,00h,00h,00h,00h
aGolfcart:
db 047h,04Fh,04Ch,046h,043h,041h,052h,054h,00h,00h,00h,00h,00h,00h
aSolair:
db 053h,04Fh,04Ch,041h,049h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aTopfun:
db 054h,04Fh,050h,046h,055h,04Eh,00h,00h,00h,00h,00h,00h,00h,00h
aGlendale:
db 047h,04Ch,045h,04Eh,044h,041h,04Ch,045h,00h,00h,00h,00h,00h,00h
aOceanic:
db 04Fh,043h,045h,041h,04Eh,049h,043h,00h,00h,00h,00h,00h,00h,00h
aPatriot:
db 050h,041h,054h,052h,049h,04Fh,054h,00h,00h,00h,00h,00h,00h,00h
aHermes:
db 048h,045h,052h,04Dh,045h,053h,00h,00h,00h,00h,00h,00h,00h,00h
aSabre:
db 053h,041h,042h,052h,045h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aZr350:
db 05Ah,052h,033h,035h,030h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aWalton:
db 057h,041h,04Ch,054h,04Fh,04Eh,00h,00h,00h,00h,00h,00h,00h,00h
aRegina:
db 052h,045h,047h,049h,04Eh,041h,00h,00h,00h,00h,00h,00h,00h,00h
aComet:
db 043h,04Fh,04Dh,045h,054h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aBurrito:
db 042h,055h,052h,052h,049h,054h,04Fh,00h,00h,00h,00h,00h,00h,00h
aCamper:
db 043h,041h,04Dh,050h,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aBaggage:
db 042h,041h,047h,047h,041h,047h,045h,00h,00h,00h,00h,00h,00h,00h
aDozer:
db 044h,04Fh,05Ah,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aRancher:
db 052h,041h,04Eh,043h,048h,045h,052h,00h,00h,00h,00h,00h,00h,00h
aFbiranch:
db 046h,042h,049h,052h,041h,04Eh,043h,048h,00h,00h,00h,00h,00h,00h
aVirgo:
db 056h,049h,052h,047h,04Fh,00h,00h,00h,00h,00h,00h,00h,00h,00h
aGreenwoo:
db 047h,052h,045h,045h,04Eh,057h,04Fh,04Fh,00h,00h,00h,00h,00h,00h
aHotring:
db 048h,04Fh,054h,052h,049h,04Eh,047h,00h,00h,00h,00h,00h,00h,00h
aSandking:
db 053h,041h,04Eh,044h,04Bh,049h,04Eh,047h,00h,00h,00h,00h,00h,00h
aBlistac:
db 042h,04Ch,049h,053h,054h,041h,043h,00h,00h,00h,00h,00h,00h,00h
aBoxville:
db 042h,04Fh,058h,056h,049h,04Ch,04Ch,045h,00h,00h,00h,00h,00h,00h
aBenson:
db 042h,045h,04Eh,053h,04Fh,04Eh,00h,00h,00h,00h,00h,00h,00h,00h
aMesa:
db 04Dh,045h,053h,041h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aBloodra:
db 042h,04Ch,04Fh,04Fh,044h,052h,041h,00h,00h,00h,00h,00h,00h,00h
aBloodrb:
db 042h,04Ch,04Fh,04Fh,044h,052h,042h,00h,00h,00h,00h,00h,00h,00h
aSupergt:
db 053h,055h,050h,045h,052h,047h,054h,00h,00h,00h,00h,00h,00h,00h
aElegant:
db 045h,04Ch,045h,047h,041h,04Eh,054h,00h,00h,00h,00h,00h,00h,00h
aJourney:
db 04Ah,04Fh,055h,052h,04Eh,045h,059h,00h,00h,00h,00h,00h,00h,00h
aPetrol:
db 050h,045h,054h,052h,04Fh,04Ch,00h,00h,00h,00h,00h,00h,00h,00h
aRdtrain:
db 052h,044h,054h,052h,041h,049h,04Eh,00h,00h,00h,00h,00h,00h,00h
aNebula:
db 04Eh,045h,042h,055h,04Ch,041h,00h,00h,00h,00h,00h,00h,00h,00h
aMajestic:
db 04Dh,041h,04Ah,045h,053h,054h,049h,043h,00h,00h,00h,00h,00h,00h
aBuccanee:
db 042h,055h,043h,043h,041h,04Eh,045h,045h,00h,00h,00h,00h,00h,00h
aCement:
db 043h,045h,04Dh,045h,04Eh,054h,00h,00h,00h,00h,00h,00h,00h,00h
aTowtruck:
db 054h,04Fh,057h,054h,052h,055h,043h,04Bh,00h,00h,00h,00h,00h,00h
aFortune:
db 046h,04Fh,052h,054h,055h,04Eh,045h,00h,00h,00h,00h,00h,00h,00h
aCadrona:
db 043h,041h,044h,052h,04Fh,04Eh,041h,00h,00h,00h,00h,00h,00h,00h
aFbitruck:
db 046h,042h,049h,054h,052h,055h,043h,04Bh,00h,00h,00h,00h,00h,00h
aWillard:
db 057h,049h,04Ch,04Ch,041h,052h,044h,00h,00h,00h,00h,00h,00h,00h
aForklift:
db 046h,04Fh,052h,04Bh,04Ch,049h,046h,054h,00h,00h,00h,00h,00h,00h
aTractor:
db 054h,052h,041h,043h,054h,04Fh,052h,00h,00h,00h,00h,00h,00h,00h
aCombine:
db 043h,04Fh,04Dh,042h,049h,04Eh,045h,00h,00h,00h,00h,00h,00h,00h
aFeltzer:
db 046h,045h,04Ch,054h,05Ah,045h,052h,00h,00h,00h,00h,00h,00h,00h
aRemingtn:
db 052h,045h,04Dh,049h,04Eh,047h,054h,04Eh,00h,00h,00h,00h,00h,00h
aSlamvan:
db 053h,04Ch,041h,04Dh,056h,041h,04Eh,00h,00h,00h,00h,00h,00h,00h
aBlade:
db 042h,04Ch,041h,044h,045h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aFreight:
db 046h,052h,045h,049h,047h,048h,054h,00h,00h,00h,00h,00h,00h,00h
aStreak:
db 053h,054h,052h,045h,041h,04Bh,00h,00h,00h,00h,00h,00h,00h,00h
aVincent:
db 056h,049h,04Eh,043h,045h,04Eh,054h,00h,00h,00h,00h,00h,00h,00h
aBullet:
db 042h,055h,04Ch,04Ch,045h,054h,00h,00h,00h,00h,00h,00h,00h,00h
aClover:
db 043h,04Ch,04Fh,056h,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aSadler:
db 053h,041h,044h,04Ch,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aRanger:
db 052h,041h,04Eh,047h,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aHustler:
db 048h,055h,053h,054h,04Ch,045h,052h,00h,00h,00h,00h,00h,00h,00h
aIntruder:
db 049h,04Eh,054h,052h,055h,044h,045h,052h,00h,00h,00h,00h,00h,00h
aPrimo:
db 050h,052h,049h,04Dh,04Fh,00h,00h,00h,00h,00h,00h,00h,00h,00h
aTampa:
db 054h,041h,04Dh,050h,041h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aSunrise:
db 053h,055h,04Eh,052h,049h,053h,045h,00h,00h,00h,00h,00h,00h,00h
aMerit:
db 04Dh,045h,052h,049h,054h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aUtility:
db 055h,054h,049h,04Ch,049h,054h,059h,00h,00h,00h,00h,00h,00h,00h
aYosemite:
db 059h,04Fh,053h,045h,04Dh,049h,054h,045h,00h,00h,00h,00h,00h,00h
aWindsor:
db 057h,049h,04Eh,044h,053h,04Fh,052h,00h,00h,00h,00h,00h,00h,00h
aMtruck_a:
db 04Dh,054h,052h,055h,043h,04Bh,05Fh,041h,00h,00h,00h,00h,00h,00h
aMtruck_b:
db 04Dh,054h,052h,055h,043h,04Bh,05Fh,042h,00h,00h,00h,00h,00h,00h
aUranus:
db 055h,052h,041h,04Eh,055h,053h,00h,00h,00h,00h,00h,00h,00h,00h
aJester:
db 04Ah,045h,053h,054h,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h
aSultan:
db 053h,055h,04Ch,054h,041h,04Eh,00h,00h,00h,00h,00h,00h,00h,00h
aStratum:
db 053h,054h,052h,041h,054h,055h,04Dh,00h,00h,00h,00h,00h,00h,00h
aElegy:
db 045h,04Ch,045h,047h,059h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aRctiger:
db 052h,043h,054h,049h,047h,045h,052h,00h,00h,00h,00h,00h,00h,00h
aFlash:
db 046h,04Ch,041h,053h,048h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aTahoma:
db 054h,041h,048h,04Fh,04Dh,041h,00h,00h,00h,00h,00h,00h,00h,00h
aSavanna:
db 053h,041h,056h,041h,04Eh,04Eh,041h,00h,00h,00h,00h,00h,00h,00h
aBandito:
db 042h,041h,04Eh,044h,049h,054h,04Fh,00h,00h,00h,00h,00h,00h,00h
aFreiflat:
db 046h,052h,045h,049h,046h,04Ch,041h,054h,00h,00h,00h,00h,00h,00h
aCstreak:
db 043h,053h,054h,052h,045h,041h,04Bh,00h,00h,00h,00h,00h,00h,00h
aKart:
db 04Bh,041h,052h,054h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aMower:
db 04Dh,04Fh,057h,045h,052h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aDune:
db 044h,055h,04Eh,045h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aSweeper:
db 053h,057h,045h,045h,050h,045h,052h,00h,00h,00h,00h,00h,00h,00h
aBroadway:
db 042h,052h,04Fh,041h,044h,057h,041h,059h,00h,00h,00h,00h,00h,00h
aTornado:
db 054h,04Fh,052h,04Eh,041h,044h,04Fh,00h,00h,00h,00h,00h,00h,00h
aDft30:
db 044h,046h,054h,033h,030h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aHuntley:
db 048h,055h,04Eh,054h,04Ch,045h,059h,00h,00h,00h,00h,00h,00h,00h
aStafford:
db 053h,054h,041h,046h,046h,04Fh,052h,044h,00h,00h,00h,00h,00h,00h
aNewsvan:
db 04Eh,045h,057h,053h,056h,041h,04Eh,00h,00h,00h,00h,00h,00h,00h
aTug:
db 054h,055h,047h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aPetrotr:
db 050h,045h,054h,052h,04Fh,054h,052h,00h,00h,00h,00h,00h,00h,00h
aEmperor:
db 045h,04Dh,050h,045h,052h,04Fh,052h,00h,00h,00h,00h,00h,00h,00h
aFloat_0:
db 046h,04Ch,04Fh,041h,054h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aEuros:
db 045h,055h,052h,04Fh,053h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aHotdog:
db 048h,04Fh,054h,044h,04Fh,047h,00h,00h,00h,00h,00h,00h,00h,00h
aClub:
db 043h,04Ch,055h,042h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
aArtict3:
db 041h,052h,054h,049h,043h,054h,033h,00h,00h,00h,00h,00h,00h,00h
aRccam:
db 052h,043h,043h,041h,04Dh,00h,00h,00h,00h,00h,00h,00h,00h,00h
aPolice_la:
db 050h,04Fh,04Ch,049h,043h,045h,05Fh,04Ch,041h,00h,00h,00h,00h,00h
_DATA ends
end
