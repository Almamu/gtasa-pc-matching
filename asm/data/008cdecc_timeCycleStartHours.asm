.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public timeCycleStartHours
public unk_8cdecd
public unk_8cdece
_DATA segment byte public use32 'DATA'
timeCycleStartHours:
db 00h
unk_8cdecd:
db 05h
unk_8cdece:
db 06h,07h,0Ch,013h,014h,016h,018h,00h,00h,00h
_DATA ends
end
