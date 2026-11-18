.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aAction:byte
extern aDeleteActor:byte
extern aDeleteVehicle:byte
extern aDoNothing:byte
extern aEnd:byte
extern aFlee:byte
extern aGetInCar:byte
extern aGetOutCar:byte
extern aGiveWeapon:byte
extern aGotoWait:byte
extern aGoto_0:byte
extern aKill:byte
extern aLoadMovie:byte
extern aMoveActor:byte
extern aMoveVehicle:byte
extern aNewActor:byte
extern aNewVehicle:byte
extern aPlayMovie:byte
extern aPositionCamera:byte
extern aSaveMovie:byte
extern aSelectActor:byte
extern aSelectCameraMode:byte
extern aSelectVehicle:byte
extern aSelected:byte
extern aSetCameraTarget:byte
extern aWait:byte
public unk_8cc2a4
public unk_8cc2a8
public unk_8cc2ac
public unk_8cc2b0
public unk_8cc2b4
public unk_8cc2b8
public unk_8cc2bc
public unk_8cc2c0
public unk_8cc2c4
public unk_8cc2cc
public unk_8cc2d0
public unk_8cc2e8
public unk_8cc300
public unk_8cc30c
public unk_8cc310
public unk_8cc380
public gbCineyCamMessageDisplayed
public unk_8cc384
public unk_8cc388
public unk_8cc38c
public unk_8cc390
public unk_8cc394
public unk_8cc398
public unk_8cc39c
public unk_8cc3e0
public unk_8cc3f4
public unk_8cc408
public unk_8cc41c
public unk_8cc430
public unk_8cc444
public unk_8cc46c
public unk_8cc471
public unk_8cc474
public unk_8cc478
public unk_8cc47c
public unk_8cc480
public unk_8cc488
public unk_8cc494
public unk_8cc498
public unk_8cc49c
public unk_8cc4a0
public unk_8cc4a4
public unk_8cc4a8
public unk_8cc4ac
public AIMWEAPON_DRIVE_CLOSE_ENOUGH
public AIMWEAPON_RIFLE1_ZOOM
public AIMWEAPON_RIFLE2_ZOOM
public unk_8cc4c0
public unk_8cc4c4
public unk_8cc4c8
public unk_8cc4cc
public unk_8cc4d0
public unk_8cc4d4
public unk_8cc4d8
public unk_8cc530
public unk_8cc534
public unk_8cc538
public unk_8cc53c
public unk_8cc540
public unk_8cc544
public unk_8cc548
public unk_8cc54c
public unk_8cc550
public unk_8cc554
public unk_8cc558
public unk_8cc55c
public unk_8cc560
public unk_8cc568
public unk_8cc56c
public unk_8cc570
public unk_8cc574
public unk_8cc57c
public unk_8cc580
public unk_8cc5e0
public unk_8cc5e4
public unk_8cc5e8
public unk_8cc5ec
public unk_8cc600
public unk_8cc604
public unk_8cc608
public unk_8cc60c
public unk_8cc610
public unk_8cc614
public unk_8cc618
public unk_8cc620
public unk_8cc624
public unk_8cc628
public unk_8cc62c
public unk_8cc630
public unk_8cc634
public unk_8cc638
public a5
public unk_8cc7a8
public unk_8cc7b4
public unk_8cc7b8
public unk_8cc7bc
public unk_8cc7c0
public unk_8cc7c4
public unk_8cc7c8
public unk_8cc7cc
public unk_8cc7d0
public unk_8cc7d4
public unk_8cc7d8
public unk_8cc7dc
public unk_8cc7e0
public unk_8cc7e4
public unk_8cc7e8
public unk_8cc7ec
public unk_8cc7f0
public unk_8cc7f4
public unk_8cc7f8
public unk_8cc7fc
public unk_8cc800
public unk_8cc804
public unk_8cc808
public unk_8cc80c
public unk_8cc810
public unk_8cc814
public unk_8cc81c
public unk_8cc820
public unk_8cc824
public unk_8cc828
public unk_8cc854
public unk_8cc858
public unk_8cc870
public unk_8cc874
public unk_8cc894
public unk_8cc8b0
public unk_8cc8c0
public unk_8cc8c4
public unk_8cc8c8
public unk_8cc8cc
public unk_8cc8d4
public unk_8cc8d8
public unk_8cc8e0
public unk_8ccb80
public gCurDistForCam
public unk_8ccb8c
public unk_8ccb90
public unk_8ccb94
public unk_8ccb98
public unk_8ccb9c
public unk_8ccba0
public unk_8ccba4
public unk_8ccba8
public unk_8ccbac
public unk_8ccbb0
public unk_8ccbb4
public unk_8ccbc0
public unk_8ccbc4
public unk_8ccbc8
public unk_8ccbcc
public unk_8ccbf0
public unk_8ccc3c
public unk_8ccc40
public unk_8ccc44
public unk_8ccc54
public unk_8ccc58
public unk_8ccc5c
public unk_8ccc60
public unk_8ccc64
public unk_8ccc68
public unk_8ccc6c
public unk_8ccc70
public unk_8ccc74
_DATA segment byte public use32 'DATA'
unk_8cc2a4:
db 00h,00h,04h,0C2h
unk_8cc2a8:
db 09Ah,099h,019h,03Fh
unk_8cc2ac:
db 09Ah,099h,019h,03Fh
unk_8cc2b0:
db 00h,00h,0A8h,041h
unk_8cc2b4:
db 09Ah,099h,099h,03Fh
unk_8cc2b8:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc2bc:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc2c0:
db 01h,00h,00h,00h
unk_8cc2c4:
db 00h,00h,080h,03Fh,00h,00h,080h,03Fh
unk_8cc2cc:
db 029h,05Ch,08Fh,03Dh
unk_8cc2d0:
db 00h,00h,00h,00h,00h,00h,00h,00h,09Ah,099h,099h,03Eh,0CDh,0CCh,0CCh,03Eh
db 047h,03h,080h,03Fh,00h,00h,00h,03Fh
unk_8cc2e8:
db 00h,00h,00h,00h,00h,00h,00h,03Fh,09Ah,099h,099h,03Eh,00h,00h,080h,03Fh
db 047h,03h,080h,03Fh,00h,00h,080h,03Fh
unk_8cc300:
db 033h,033h,093h,03Fh,00h,00h,080h,03Fh,09Ah,099h,059h,03Fh
unk_8cc30c:
db 00h,00h,0C8h,0C2h
unk_8cc310:
db 02h,00h,00h,00h,00h,00h,00h,00h
dd offset aDoNothing
dd offset aNewActor
dd offset aMoveActor
dd offset aSelectActor
dd offset aDeleteActor
dd offset aNewVehicle
dd offset aMoveVehicle
dd offset aSelectVehicle
dd offset aDeleteVehicle
dd offset aGiveWeapon
dd offset aGoto_0
dd offset aGotoWait
dd offset aGetInCar
dd offset aGetOutCar
dd offset aKill
dd offset aFlee
dd offset aWait
dd offset aPositionCamera
dd offset aSetCameraTarget
dd offset aSelectCameraMode
dd offset aSaveMovie
dd offset aLoadMovie
dd offset aPlayMovie
dd offset aEnd
dd offset aAction
dd offset aSelected
unk_8cc380:
db 01h
gbCineyCamMessageDisplayed:
db 02h,00h,00h
unk_8cc384:
db 03h,00h,00h,00h
unk_8cc388:
db 0FFh,0FFh,0FFh,0FFh
unk_8cc38c:
db 00h,00h,00h,03Fh
unk_8cc390:
db 09Ah,099h,019h,03Eh
unk_8cc394:
db 09Ah,099h,019h,03Fh
unk_8cc398:
db 0CDh,0CCh,04Ch,03Fh
unk_8cc39c:
db 066h,066h,066h,03Fh,00h,00h,00h,03Fh,029h,05Ch,0Fh,03Dh,029h,05Ch,0Fh,03Dh
db 06Fh,012h,083h,03Ah,0Ah,0D7h,0A3h,03Bh,029h,05Ch,0Fh,03Dh,06Fh,012h,083h,03Ch
db 06Fh,012h,083h,03Ch,017h,0B7h,051h,039h,034h,080h,0B7h,03Ah,06Fh,012h,083h,03Ch
db 066h,066h,086h,03Fh,066h,066h,086h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,080h,03Fh
unk_8cc3e0:
db 00h,00h,080h,0BFh,0CDh,0CCh,04Ch,0BEh,0CDh,0CCh,04Ch,0C0h,0CDh,0CCh,04Ch,03Dh
db 071h,03Dh,01Ah,0C0h
unk_8cc3f4:
db 00h,00h,080h,03Fh,033h,033h,0B3h,03Fh,066h,066h,026h,03Fh,033h,033h,0F3h,03Fh
db 014h,0AEh,0CFh,040h
unk_8cc408:
db 00h,00h,0C0h,040h,00h,00h,0C0h,040h,066h,066h,07Eh,041h,066h,066h,07Eh,041h
db 00h,00h,070h,041h
unk_8cc41c:
db 0Ah,0D7h,0A3h,03Dh,0Ah,0D7h,0A3h,03Dh,09Ah,099h,019h,03Eh,0Ah,0D7h,0A3h,03Dh
db 0Ah,0D7h,0A3h,03Dh
unk_8cc430:
db 029h,05Ch,08Fh,03Dh,0Ah,0D7h,0A3h,03Dh,09Ah,099h,099h,03Eh,0Ah,0D7h,0A3h,03Dh
db 0Ah,0D7h,0A3h,03Dh
unk_8cc444:
db 0AEh,047h,061h,03Dh,0CDh,0CCh,04Ch,03Dh,09Ah,099h,019h,03Eh,08Fh,0C2h,075h,03Dh
db 0Ah,0D7h,0A3h,03Dh,0E5h,0D0h,01Ah,040h,055h,0A0h,056h,0BDh,073h,0Eh,06h,0BFh
db 0A4h,0DEh,0E3h,0BEh,00h,00h,00h,0BFh
unk_8cc46c:
db 00h,00h,0F0h,041h,01h
unk_8cc471:
db 01h,00h,00h
unk_8cc474:
db 020h,03h,00h,00h
unk_8cc478:
db 058h,02h,00h,00h
unk_8cc47c:
db 033h,033h,073h,03Fh
unk_8cc480:
db 0CDh,0CCh,0CCh,03Dh,01h,00h,00h,00h
unk_8cc488:
db 0FFh,0FFh,0FFh,0FFh,00h,00h,0F0h,041h,06Fh,012h,083h,03Ah
unk_8cc494:
db 0CDh,0CCh,04Ch,03Eh
unk_8cc498:
db 033h,033h,033h,03Fh
unk_8cc49c:
db 09Ah,099h,099h,03Eh
unk_8cc4a0:
db 042h,060h,0E5h,03Bh
unk_8cc4a4:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc4a8:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc4ac:
db 00h,00h,080h,03Eh
AIMWEAPON_DRIVE_CLOSE_ENOUGH:
db 0C3h,0B8h,032h,03Eh
AIMWEAPON_RIFLE1_ZOOM:
db 00h,00h,048h,042h
AIMWEAPON_RIFLE2_ZOOM:
db 00h,00h,0Ch,042h,00h,00h,00h,00h
unk_8cc4c0:
db 00h,00h,080h,03Fh
unk_8cc4c4:
db 0CDh,0CCh,0CCh,03Fh
unk_8cc4c8:
db 00h,00h,080h,03Fh
unk_8cc4cc:
db 08Fh,0C2h,0F5h,0BDh
unk_8cc4d0:
db 00h,00h,00h,00h
unk_8cc4d4:
db 0DBh,0Fh,049h,03Fh
unk_8cc4d8:
db 0F2h,0D3h,0C6h,03Fh,00h,00h,060h,040h,033h,033h,033h,03Fh,00h,00h,080h,03Fh
db 0Ah,0D7h,023h,0BEh,0CDh,0CCh,04Ch,03Eh,0AAh,061h,01Ch,03Fh,0AAh,061h,09Ch,03Fh
db 00h,00h,0C0h,040h,033h,033h,033h,03Fh,00h,00h,080h,03Fh,0Ah,0D7h,023h,0BEh
db 0CDh,0CCh,0CCh,03Eh,0AAh,061h,01Ch,03Fh,0AAh,061h,09Ch,03Fh,00h,00h,020h,040h
db 033h,033h,033h,03Fh,00h,00h,080h,03Fh,08Fh,0C2h,0F5h,0BDh,09Ah,099h,019h,03Eh
db 0DBh,0Fh,049h,03Fh,0C4h,04Bh,04Bh,03Fh
unk_8cc530:
db 00h,040h,07Ah,0C4h
unk_8cc534:
db 088h,013h,00h,00h
unk_8cc538:
db 0D0h,07h,00h,00h
unk_8cc53c:
db 09Ah,099h,019h,03Fh
unk_8cc540:
db 0CDh,0CCh,0CCh,03Eh
unk_8cc544:
db 048h,0E1h,07Ah,03Fh
unk_8cc548:
db 09Ah,099h,019h,03Fh
unk_8cc54c:
db 00h,00h,00h,040h
unk_8cc550:
db 09Ah,099h,019h,03Eh
unk_8cc554:
db 00h,00h,00h,040h
unk_8cc558:
db 00h,00h,080h,040h
unk_8cc55c:
db 0CDh,0CCh,04Ch,03Fh
unk_8cc560:
db 0CDh,0CCh,0CCh,03Dh,00h,00h,00h,03Fh
unk_8cc568:
db 0CDh,0CCh,04Ch,03Fh
unk_8cc56c:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc570:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc574:
db 0Ah,0D7h,0A3h,03Ch,00h,00h,080h,03Fh
unk_8cc57c:
db 0DBh,0Fh,049h,03Fh
unk_8cc580:
db 04Fh,0E4h,0BDh,03Fh,09Ah,099h,019h,03Fh,00h,00h,00h,040h,09Ah,099h,019h,03Eh
db 00h,00h,00h,040h,00h,00h,040h,040h,066h,066h,066h,03Fh,0CDh,0CCh,0CCh,03Dh
db 00h,00h,080h,03Fh,0CDh,0CCh,04Ch,03Fh,0CDh,0CCh,0CCh,03Dh,09Ah,099h,099h,03Eh
db 0CDh,0CCh,04Ch,03Dh,00h,00h,080h,03Fh,0DBh,0Fh,049h,03Fh,0DBh,0Fh,049h,03Fh
db 09Ah,099h,019h,03Fh,00h,00h,00h,040h,09Ah,099h,019h,03Eh,00h,00h,00h,040h
db 00h,00h,080h,040h,0CDh,0CCh,04Ch,03Fh,0CDh,0CCh,0CCh,03Dh,00h,00h,00h,03Fh
unk_8cc5e0:
db 0CDh,0CCh,04Ch,03Fh
unk_8cc5e4:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc5e8:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc5ec:
db 0Ah,0D7h,0A3h,03Ch,00h,00h,080h,03Fh,0DBh,0Fh,049h,03Fh,04Fh,0E4h,0BDh,03Fh
db 00h,00h,00h,00h
unk_8cc600:
db 066h,066h,0A6h,03Fh
unk_8cc604:
db 00h,00h,080h,03Fh
unk_8cc608:
db 0CDh,0CCh,0CCh,03Eh
unk_8cc60c:
db 00h,00h,020h,041h
unk_8cc610:
db 00h,00h,070h,041h
unk_8cc614:
db 00h,00h,00h,03Fh
unk_8cc618:
db 00h,00h,080h,03Fh,00h,00h,080h,03Fh
unk_8cc620:
db 09Ah,099h,059h,03Fh
unk_8cc624:
db 0CDh,0CCh,04Ch,03Eh
unk_8cc628:
db 09Ah,099h,099h,03Dh
unk_8cc62c:
db 0CDh,0CCh,04Ch,03Dh
unk_8cc630:
db 0CDh,0CCh,04Ch,03Fh
unk_8cc634:
db 0DBh,0Fh,049h,03Fh
unk_8cc638:
db 0F2h,0D3h,0C6h,03Fh,0CDh,0CCh,08Ch,03Fh,00h,00h,080h,03Fh,0CDh,0CCh,0CCh,03Dh
db 00h,00h,020h,041h,00h,00h,030h,041h,00h,00h,00h,03Fh,00h,00h,080h,03Fh
db 00h,00h,080h,03Fh,09Ah,099h,059h,03Fh,0CDh,0CCh,04Ch,03Eh,09Ah,099h,099h,03Dh
db 0CDh,0CCh,04Ch,03Dh,00h,00h,040h,03Fh,0DBh,0Fh,049h,03Fh,0F2h,0D3h,0C6h,03Fh
db 0CDh,0CCh,08Ch,03Fh,00h,00h,080h,03Fh,0CDh,0CCh,04Ch,03Eh,00h,00h,020h,041h
db 00h,00h,070h,041h,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Dh,00h,00h,00h,00h
db 066h,066h,066h,03Fh,0CDh,0CCh,04Ch,03Dh,0Ah,0D7h,023h,03Ch,0CDh,0CCh,04Ch,03Dh
db 00h,00h,080h,03Fh,0C3h,0B8h,032h,03Eh,0AAh,061h,09Ch,03Fh,0CDh,0CCh,08Ch,03Fh
db 00h,00h,060h,040h,0CDh,0CCh,04Ch,03Eh,00h,00h,020h,041h,00h,00h,0C8h,041h
db 00h,00h,00h,03Fh,00h,00h,080h,03Fh,00h,00h,080h,03Fh,00h,00h,040h,03Fh
db 0CDh,0CCh,0CCh,03Dh,0Ah,0D7h,0A3h,03Bh,0CDh,0CCh,04Ch,03Eh,00h,00h,080h,03Fh
db 0F2h,0D3h,0C6h,03Fh,0F2h,0D3h,0C6h,03Fh,066h,066h,0A6h,03Fh,00h,00h,080h,03Fh
db 0CDh,0CCh,0CCh,03Eh,00h,00h,020h,041h,00h,00h,070h,041h,00h,00h,00h,03Fh
db 00h,00h,080h,03Fh,00h,00h,00h,00h,066h,066h,066h,03Fh,0CDh,0CCh,04Ch,03Dh
db 0Ah,0D7h,0A3h,03Bh,0CDh,0CCh,04Ch,03Dh,00h,00h,080h,03Fh,0C3h,0B8h,0B2h,03Eh
db 0AAh,061h,09Ch,03Fh,0CDh,0CCh,08Ch,03Fh,00h,00h,080h,03Fh,0CDh,0CCh,04Ch,03Eh
db 00h,00h,020h,041h,00h,00h,0A0h,040h,00h,00h,00h,03Fh,00h,00h,080h,03Fh
db 00h,00h,080h,03Fh,00h,00h,040h,03Fh,0CDh,0CCh,0CCh,03Dh,0Ah,0D7h,0A3h,03Bh
db 0CDh,0CCh,04Ch,03Eh,00h,00h,080h,03Fh,0DBh,0Fh,049h,03Fh,0F2h,0D3h,0C6h,03Fh
db 0CDh,0CCh,08Ch,03Fh,00h,00h,080h,03Fh,0CDh,0CCh,04Ch,03Eh,00h,00h,020h,041h
db 00h,00h,0A0h,040h,00h,00h,00h,03Fh,00h,00h,080h,03Fh,00h,00h,080h,03Fh
db 00h,00h,040h,03Fh,0CDh,0CCh,0CCh,03Dh,0Ah,0D7h,0A3h,03Bh,0CDh,0CCh,04Ch,03Eh
db 00h,00h,080h,03Fh,0C3h,0B8h,0B2h,03Eh,0AAh,061h,09Ch,03Fh
a5:
db 014h,00h,00h,00h
unk_8cc7a8:
db 00h,00h,020h,041h,0C8h,00h,00h,00h,00h,00h,080h,03Fh
unk_8cc7b4:
db 09Ah,099h,019h,03Eh
unk_8cc7b8:
db 0ECh,051h,038h,03Eh
unk_8cc7bc:
db 00h,00h,00h,03Fh
unk_8cc7c0:
db 09Ah,099h,0D9h,03Fh
unk_8cc7c4:
db 00h,00h,00h,040h
unk_8cc7c8:
db 00h,00h,040h,040h
unk_8cc7cc:
db 0Ah,0D7h,023h,03Ch
unk_8cc7d0:
db 0CDh,0CCh,04Ch,03Fh
unk_8cc7d4:
db 02Dh,00h,00h,00h
unk_8cc7d8:
db 0AEh,047h,061h,0BEh
unk_8cc7dc:
db 0C3h,0F5h,0A8h,03Eh
unk_8cc7e0:
db 0CDh,0CCh,04Ch,03Eh
unk_8cc7e4:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc7e8:
db 0CDh,0CCh,04Ch,03Dh
unk_8cc7ec:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc7f0:
db 00h,00h,0A0h,040h
unk_8cc7f4:
db 00h,00h,020h,041h
unk_8cc7f8:
db 033h,033h,033h,03Fh
unk_8cc7fc:
db 00h,00h,020h,041h
unk_8cc800:
db 0CDh,0CCh,0CCh,03Dh
unk_8cc804:
db 00h,00h,00h,040h
unk_8cc808:
db 0Ah,0D7h,023h,03Dh
unk_8cc80c:
db 00h,00h,00h,040h
unk_8cc810:
db 00h,00h,016h,044h
unk_8cc814:
db 033h,033h,0B3h,0BEh,00h,00h,080h,03Fh
unk_8cc81c:
db 066h,066h,066h,03Fh
unk_8cc820:
db 033h,033h,093h,03Fh
unk_8cc824:
db 0FFh,0FFh,0FFh,0FFh
unk_8cc828:
db 014h,00h,00h,00h,016h,00h,00h,00h,07h,00h,00h,00h,03h,00h,00h,00h
db 016h,00h,00h,00h,01h,00h,00h,00h,015h,00h,00h,00h,08h,00h,00h,00h
db 02h,00h,00h,00h,016h,00h,00h,00h,05h,00h,00h,00h
unk_8cc854:
db 06h,00h,00h,00h
unk_8cc858:
db 014h,00h,00h,00h,016h,00h,00h,00h,02h,00h,00h,00h,015h,00h,00h,00h
db 03h,00h,00h,00h,00h,00h,00h,00h
unk_8cc870:
db 00h,00h,00h,00h
unk_8cc874:
db 01Ah,00h,00h,00h,01Bh,00h,00h,00h,017h,00h,00h,00h,014h,00h,00h,00h
db 016h,00h,00h,00h,01Ch,00h,00h,00h,017h,00h,00h,00h,00h,00h,00h,00h
unk_8cc894:
db 01Ah,00h,00h,00h,01Bh,00h,00h,00h,014h,00h,00h,00h,016h,00h,00h,00h
db 01Ch,00h,00h,00h,017h,00h,00h,00h,00h,00h,00h,00h
unk_8cc8b0:
db 014h,00h,00h,00h,03h,00h,00h,00h,012h,00h,00h,00h,00h,00h,00h,00h
unk_8cc8c0:
db 00h,00h,080h,03Fh
unk_8cc8c4:
db 00h,00h,00h,0C0h
unk_8cc8c8:
db 00h,00h,0A0h,040h
unk_8cc8cc:
db 00h,00h,040h,040h,033h,033h,0B3h,03Fh
unk_8cc8d4:
db 00h,00h,00h,041h
unk_8cc8d8:
db 00h,00h,088h,041h,00h,00h,00h,00h
unk_8cc8e0:
db 00h,00h,080h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,00h,00h,040h,03Fh
db 0Ah,0D7h,023h,03Dh,0CDh,0CCh,04Ch,03Eh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,09Ah,099h,099h,03Eh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,09Ah,099h,099h,03Eh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,09Ah,099h,099h,03Eh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,00h,00h,00h,03Fh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,09Ah,099h,099h,03Eh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,04Ch,03Dh,09Ah,099h,099h,03Eh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,00h,00h,00h,03Fh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,09Ah,099h,099h,03Eh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,04Ch,03Dh,09Ah,099h,099h,03Eh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,04Ch,03Eh
db 066h,066h,026h,03Fh,066h,066h,026h,03Fh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,066h,066h,026h,03Fh
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,066h,066h,026h,03Fh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,066h,066h,026h,03Fh
db 029h,05Ch,08Fh,03Dh,09Ah,099h,099h,03Eh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,066h,066h,026h,03Fh,0CDh,0CCh,04Ch,03Dh,09Ah,099h,099h,03Eh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,066h,066h,026h,03Fh
db 0Ah,0D7h,0A3h,03Ch,09Ah,099h,099h,03Eh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,00h,00h,040h,040h,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,00h,00h,040h,040h
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,00h,00h,080h,03Eh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,066h,066h,026h,03Fh
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,066h,066h,026h,03Fh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,066h,066h,026h,03Fh
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
db 066h,066h,026h,03Fh,066h,066h,026h,03Fh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh
db 0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh,066h,066h,026h,03Fh,066h,066h,026h,03Fh
db 0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,0CCh,03Dh,0CDh,0CCh,04Ch,03Dh,0CDh,0CCh,0CCh,03Dh
unk_8ccb80:
db 05h,00h,00h,00h
gCurDistForCam:
db 00h,00h,080h,03Fh,00h,00h,00h,040h
unk_8ccb8c:
db 00h,00h,080h,03Fh
unk_8ccb90:
db 010h,07Ah,096h,03Eh
unk_8ccb94:
db 09Ah,099h,099h,03Eh
unk_8ccb98:
db 09Ah,099h,099h,03Eh
unk_8ccb9c:
db 0FFh,0FFh,0FFh,0FFh
unk_8ccba0:
db 0FFh,0FFh,0FFh,0FFh
unk_8ccba4:
db 0FFh,0FFh,0FFh,0FFh
unk_8ccba8:
db 020h,04Eh,00h,00h
unk_8ccbac:
db 010h,027h,00h,00h
unk_8ccbb0:
db 088h,013h,00h,00h
unk_8ccbb4:
db 010h,027h,00h,00h,01h,00h,00h,00h,01h,00h,00h,00h
unk_8ccbc0:
db 0E0h,02Eh,00h,00h
unk_8ccbc4:
db 058h,01Bh,00h,00h
unk_8ccbc8:
db 088h,013h,00h,00h
unk_8ccbcc:
db 00h,00h,040h,040h,00h,00h,040h,040h,00h,00h,080h,03Fh,00h,00h,040h,040h
db 00h,00h,0A0h,040h,00h,00h,040h,040h,00h,00h,040h,040h,00h,00h,040h,040h
db 00h,00h,040h,040h
unk_8ccbf0:
db 00h,00h,039h,043h,00h,00h,0C8h,042h,00h,00h,0C8h,042h,00h,00h,0C8h,042h
db 00h,00h,0F0h,041h,00h,00h,0F0h,041h,00h,00h,0C8h,042h,00h,00h,0C8h,042h
db 00h,00h,0C8h,042h,0CDh,0CCh,0CCh,03Dh,00h,00h,0C0h,03Fh,0CDh,0CCh,0CCh,03Ch
db 0ECh,051h,0B8h,03Dh,09Ah,099h,019h,03Eh,0Ah,0D7h,0A3h,03Ch,0CDh,0CCh,04Ch,03Dh
db 00h,00h,080h,03Eh,0ECh,051h,078h,03Fh,09Ah,099h,099h,03Eh
unk_8ccc3c:
db 00h,00h,00h,00h
unk_8ccc40:
db 00h,00h,00h,00h
unk_8ccc44:
db 00h,040h,01Ch,046h,00h,00h,00h,00h,00h,00h,00h,00h,079h,0E9h,0A6h,03Eh
unk_8ccc54:
db 08Fh,0C2h,075h,03Dh
unk_8ccc58:
db 0CDh,0CCh,04Ch,03Dh
unk_8ccc5c:
db 00h,00h,00h,00h
unk_8ccc60:
db 00h,00h,00h,0BFh
unk_8ccc64:
db 0CDh,0CCh,04Ch,0BFh
unk_8ccc68:
db 09Ah,099h,099h,03Eh
unk_8ccc6c:
db 0CDh,0CCh,04Ch,03Eh
unk_8ccc70:
db 0CDh,0CCh,04Ch,0BEh
unk_8ccc74:
db 09Ah,099h,099h,0BEh
_DATA ends
end
