.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
_DATA segment para public use32 'DATA'
db 0B0h,0B0h,0B0h,0FFh,00h,00h,0FFh,0FFh,00h,0FFh,00h,0FFh
db 0A0h,079h,039h,0FFh,0FFh,00h,0FFh,0FFh,00h,0FFh,0FFh,0FFh,00h,00h,00h,0FFh
db 0FFh,0FFh,0FFh,0FFh,080h,080h,0FFh,0FFh,080h,0FFh,080h,0FFh,0FFh,080h,080h,0FFh
db 0FFh,080h,0FFh,0FFh,080h,0FFh,0FFh,0FFh,080h,080h,080h,0FFh
_DATA ends
end
