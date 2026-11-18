.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_DATA segment para public use32 'DATA'
db 0FFh,0FFh,0FFh,0FFh,0FFh,00h,00h,0FFh,0FFh,00h,0FFh,00h
db 0FFh,0FFh,00h,00h,0FFh,00h,0FFh,0FFh,0FFh,0FFh,00h,0FFh,0FFh,0FFh,0FFh,00h
db 0FFh,00h,00h,00h
_DATA ends
end
