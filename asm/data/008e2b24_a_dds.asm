.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public a_dds
_DATA segment byte public use32 'DATA'
a_dds:
db 02Eh,064h,064h,073h,00h,00h,00h,00h
_DATA ends
end
