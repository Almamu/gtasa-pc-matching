.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _eh_unwind_49ca50_0:near
public _eh_frames_49ca50
public _eh_funcinfo_49ca50
.rdata segment para public use32 READONLY 'CONST'
_eh_frames_49ca50:
db 0FFh,0FFh,0FFh,0FFh
dd offset _eh_unwind_49ca50_0
_eh_funcinfo_49ca50:
db 020h,05h,093h,019h,01h,00h,00h,00h
dd offset _eh_frames_49ca50
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
.rdata ends
end
