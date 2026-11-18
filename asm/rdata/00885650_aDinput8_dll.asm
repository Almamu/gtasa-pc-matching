.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aDinput8_dll
.rdata segment para public use32 READONLY 'CONST'
aDinput8_dll:
db 044h,049h,04Eh,050h,055h,054h,038h,02Eh,064h,06Ch,06Ch,00h,00h,00h,00h,00h
.rdata ends
end
