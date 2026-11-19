.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public EmptyNodeAddress
_DATA segment byte public use32 'DATA'
EmptyNodeAddress:
db 0FFh,0FFh,00h,00h
_DATA ends
end
