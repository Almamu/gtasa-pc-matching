.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
.rdata segment para public use32 READONLY 'CONST'
db 00h,00h,080h,03Fh
db 00h,00h,00h,00h
.rdata ends
end
