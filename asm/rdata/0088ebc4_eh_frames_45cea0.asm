.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _eh_unwind_45cea0_0:near
extern _eh_unwind_45cea0_1:near
public _eh_frames_45cea0
public _eh_funcinfo_45cea0
.rdata segment byte public use32 READONLY 'CONST'
_eh_frames_45cea0:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_45cea0_0
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_45cea0_1
_eh_funcinfo_45cea0:
db 020h,05h,093h,019h,02h,00h,00h,00h
dd offset _eh_frames_45cea0
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
