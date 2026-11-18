.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _frameTKList
_DATA segment para public use32 'DATA'
_frameTKList:
db 0A4h,00h,00h,00h,0A4h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_DATA ends
end
