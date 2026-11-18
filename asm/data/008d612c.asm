.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_DATA segment byte public use32 'DATA'
db 00h,00h,00h,03Fh,033h,033h,033h,03Fh,00h,00h,040h,03Fh
db 00h,00h,040h,03Fh,033h,033h,033h,03Fh
_DATA ends
end
