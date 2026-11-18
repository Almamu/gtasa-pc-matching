.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _eh_unwind_444530_0:near
extern _eh_unwind_444530_1:near
extern _eh_unwind_444530_2:near
extern _eh_unwind_444530_3:near
extern _eh_unwind_444530_4:near
extern _eh_unwind_444530_5:near
extern _eh_unwind_444530_6:near
extern _eh_unwind_444530_7:near
public _eh_frames_444530
public _eh_funcinfo_444530
.rdata segment byte public use32 READONLY 'CONST'
_eh_frames_444530:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_0
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_1
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_2
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_3
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_4
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_5
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_6
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_444530_7
_eh_funcinfo_444530:
db 020h,05h,093h,019h,08h,00h,00h,00h
dd offset _eh_frames_444530
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
