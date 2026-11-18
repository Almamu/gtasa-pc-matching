.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_DATA segment para public use32 'DATA'
db 00h,00h,01h,00h,02h,00h,00h,00h,02h,00h,03h,00h
db 01h,00h,00h,00h,080h,080h,080h,0FFh,01h,00h,00h,00h
_DATA ends
end
