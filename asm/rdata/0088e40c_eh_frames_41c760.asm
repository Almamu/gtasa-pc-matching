.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _eh_unwind_41c760_0:near
extern _eh_unwind_41c760_1:near
public _eh_frames_41c760
public _eh_funcinfo_41c760
.rdata segment byte public use32 READONLY 'CONST'
_eh_frames_41c760:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_41c760_0
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_41c760_1
_eh_funcinfo_41c760:
db 020h,05h,093h,019h,02h,00h,00h,00h
dd offset _eh_frames_41c760
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
