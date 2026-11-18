.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _eh_unwind_470150_0:near
extern _eh_unwind_470150_1:near
extern _eh_unwind_470150_2:near
public _eh_frames_470150
public _eh_funcinfo_470150
.rdata segment byte public use32 READONLY 'CONST'
_eh_frames_470150:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_470150_0
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_470150_1
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_470150_2
_eh_funcinfo_470150:
db 020h,05h,093h,019h,03h,00h,00h,00h
dd offset _eh_frames_470150
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
