.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_DATA segment byte public use32 'DATA'
db 09Ah,099h,019h,0BFh,01h,00h,00h,00h,00h,00h,080h,03Fh
db 00h,00h,080h,03Fh,00h,00h,080h,03Fh
_DATA ends
end
