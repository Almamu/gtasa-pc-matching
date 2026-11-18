.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public unk_8d6214
public _videoModeNotSelected
public _ForegroundApp
_DATA segment byte public use32 'DATA'
unk_8d6214:
db 020h,00h,00h,00h
_videoModeNotSelected:
db 01h,00h,00h,00h
_ForegroundApp:
db 01h,00h,00h,00h
_DATA ends
end
