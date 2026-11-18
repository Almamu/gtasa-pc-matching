.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _eh_unwind_6513a0_0:near
extern _eh_unwind_6513a0_1:near
extern _eh_unwind_6513a0_2:near
extern _eh_unwind_6513a0_3:near
extern _eh_unwind_6513a0_4:near
extern _eh_unwind_6513a0_5:near
extern _eh_unwind_6513a0_6:near
extern _eh_unwind_6513a0_7:near
public _eh_frames_6513a0
public _eh_funcinfo_6513a0
.rdata segment byte public use32 READONLY 'CONST'
_eh_frames_6513a0:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_6513a0_0
db 00h,00h,00h,00h
dd offset _eh_unwind_6513a0_1
db 00h,00h,00h,00h
dd offset _eh_unwind_6513a0_2
db 02h,00h,00h,00h
dd offset _eh_unwind_6513a0_3
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_6513a0_4
db 04h,00h,00h,00h
dd offset _eh_unwind_6513a0_5
db 05h,00h,00h,00h
dd offset _eh_unwind_6513a0_6
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_6513a0_7
_eh_funcinfo_6513a0:
db 020h,05h,093h,019h,08h,00h,00h,00h
dd offset _eh_frames_6513a0
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
