.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_R0?AVbad_alloc@std@@@8:byte
extern ??_R0?AVout_of_range@std@@@8:byte
extern __CT??_R0?AVexception@@@8_822DE5:byte
extern __CT??_R0?AVlogic_error@std@@@8_4F4230:byte
extern __imp_DSOUND_11:byte
extern __imp_Direct3DCreate9:byte
extern __imp_DirectDrawCreateEx:byte
extern __imp_DirectInput8Create:byte
extern _eh_unwind_8211fd_0:near
extern _eh_unwind_821255_0:near
extern aD3d9_dll:byte
extern aDdraw_dll:byte
extern aDinput8_dll:byte
extern aDsound_dll:byte
extern loc_82123d:near
extern sub_8211f2:near
extern sub_8212ae:near
extern sub_8212d5:near
extern unk_c9a6bc:byte
extern unk_c9abcc:byte
extern unk_c9abd0:byte
extern unk_c9abd4:byte
public __CT??_R0?AVout_of_range@std@@@8_82123D
public __CTA3?AVout_of_range@std@@
public __TI3?AVout_of_range@std@@
public _eh_frames_8211fd
public _eh_funcinfo_8211fd
public _eh_frames_821255
public _eh_funcinfo_821255
public unk_8a1eac
public unk_8a1ec8
public unk_8a1ed4
public d3d9_dll_import_table
public DINPUT8_dll_import_table
public DSOUND_dll_import_table
public DDRAW_dll_import_table
public DDRAW_dll_dint
public DINPUT8_dll_dint
public DSOUND_dll_dint
public d3d9_dll_dint
public unk_8a1fa4
public aDirect3dcreate
public unk_8a1fb6
public aDirectinput8cr
public unk_8a1fcc
public aDirectdrawcrea
public d3d9_dll_dbiat
public DINPUT8_dll_dbiat
public DSOUND_dll_dbiat
public DDRAW_dll_dbiat
.rdata segment byte public use32 READONLY 'CONST'
__CT??_R0?AVout_of_range@std@@@8_82123D:
db 00h,00h,00h,00h
dd offset ??_R0?AVout_of_range@std@@@8
db 00h,00h,00h,00h,0FFh,0FFh,0FFh,0FFh,00h,00h,00h,00h,028h,00h,00h,00h
dd offset loc_82123d
__CTA3?AVout_of_range@std@@:
db 03h,00h,00h,00h
dd offset __CT??_R0?AVout_of_range@std@@@8_82123D
dd offset __CT??_R0?AVlogic_error@std@@@8_4F4230
dd offset __CT??_R0?AVexception@@@8_822DE5
__TI3?AVout_of_range@std@@:
db 00h,00h,00h,00h
dd offset sub_8211f2
db 00h,00h,00h,00h
dd offset __CTA3?AVout_of_range@std@@
_eh_frames_8211fd:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_8211fd_0
_eh_funcinfo_8211fd:
db 020h,05h,093h,019h,01h,00h,00h,00h
dd offset _eh_frames_8211fd
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
_eh_frames_821255:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_821255_0
_eh_funcinfo_821255:
db 020h,05h,093h,019h,01h,00h,00h,00h
dd offset _eh_frames_821255
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8a1eac:
db 00h,00h,00h,00h
dd offset ??_R0?AVbad_alloc@std@@@8
db 00h,00h,00h,00h,0FFh,0FFh,0FFh,0FFh,00h,00h,00h,00h,0Ch,00h,00h,00h
dd offset sub_8212d5
unk_8a1ec8:
db 02h,00h,00h,00h
dd offset unk_8a1eac
dd offset __CT??_R0?AVexception@@@8_822DE5
unk_8a1ed4:
db 00h,00h,00h,00h
dd offset sub_8212ae
db 00h,00h,00h,00h
dd offset unk_8a1ec8
d3d9_dll_import_table:
db 01h,00h,00h,00h
dd offset aD3d9_dll-0400000h
dd offset unk_c9a6bc-0400000h
dd offset __imp_Direct3DCreate9-0400000h
dd offset d3d9_dll_dint-0400000h
dd offset d3d9_dll_dbiat-0400000h
db 00h,00h,00h,00h,00h,00h,00h,00h
DINPUT8_dll_import_table:
db 01h,00h,00h,00h
dd offset aDinput8_dll-0400000h
dd offset unk_c9abcc-0400000h
dd offset __imp_DirectInput8Create-0400000h
dd offset DINPUT8_dll_dint-0400000h
dd offset DINPUT8_dll_dbiat-0400000h
db 00h,00h,00h,00h,00h,00h,00h,00h
DSOUND_dll_import_table:
db 01h,00h,00h,00h
dd offset aDsound_dll-0400000h
dd offset unk_c9abd0-0400000h
dd offset __imp_DSOUND_11-0400000h
dd offset DSOUND_dll_dint-0400000h
dd offset DSOUND_dll_dbiat-0400000h
db 00h,00h,00h,00h,00h,00h,00h,00h
DDRAW_dll_import_table:
db 01h,00h,00h,00h
dd offset aDdraw_dll-0400000h
dd offset unk_c9abd4-0400000h
dd offset __imp_DirectDrawCreateEx-0400000h
dd offset DDRAW_dll_dint-0400000h
dd offset DDRAW_dll_dbiat-0400000h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
DDRAW_dll_dint:
dd offset unk_8a1fcc-0400000h
db 00h,00h,00h,00h
DINPUT8_dll_dint:
dd offset unk_8a1fb6-0400000h
db 00h,00h,00h,00h
DSOUND_dll_dint:
db 0Bh,00h,00h,080h,00h,00h,00h,00h
d3d9_dll_dint:
dd offset unk_8a1fa4-0400000h
db 00h,00h,00h,00h
unk_8a1fa4:
db 00h,00h
aDirect3dcreate:
db 044h,069h,072h,065h,063h,074h,033h,044h,043h,072h,065h,061h,074h,065h,039h,00h
unk_8a1fb6:
db 00h,00h
aDirectinput8cr:
db 044h,069h,072h,065h,063h,074h,049h,06Eh,070h,075h,074h,038h,043h,072h,065h,061h
db 074h,065h,00h,064h
unk_8a1fcc:
db 00h,00h
aDirectdrawcrea:
db 044h,069h,072h,065h,063h,074h,044h,072h,061h,077h,043h,072h,065h,061h,074h,065h
db 045h,078h,00h,06Ch,00h,00h
d3d9_dll_dbiat:
db 00h,00h,00h,00h,00h,00h,00h,00h
DINPUT8_dll_dbiat:
db 00h,00h,00h,00h,00h,00h,00h,00h
DSOUND_dll_dbiat:
db 00h,00h,00h,00h,00h,00h,00h,00h
DDRAW_dll_dbiat:
db 00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
