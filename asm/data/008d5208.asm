.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_DATA segment byte public use32 'DATA'
db 01h,00h,00h,00h,00h,00h,02h,043h,0CDh,0CCh,04Ch,03Fh
db 01h,00h,00h,00h
_DATA ends
end
