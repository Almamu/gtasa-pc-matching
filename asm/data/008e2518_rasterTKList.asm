.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _rasterTKList
_DATA segment byte public use32 'DATA'
_rasterTKList:
db 034h,00h,00h,00h,034h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_DATA ends
end
