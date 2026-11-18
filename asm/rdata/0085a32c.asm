.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
.rdata segment byte public use32 READONLY 'CONST'
db 0FFh,00h,00h,020h,0FFh,00h,00h,0FFh
.rdata ends
end
