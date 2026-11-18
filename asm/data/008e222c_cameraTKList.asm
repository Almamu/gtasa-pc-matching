.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _cameraTKList
_DATA segment byte public use32 'DATA'
_cameraTKList:
db 084h,01h,00h,00h,084h,01h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_DATA ends
end
