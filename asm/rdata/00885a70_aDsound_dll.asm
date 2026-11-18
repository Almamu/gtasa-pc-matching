.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aDsound_dll
public aDdraw_dll
.rdata segment para public use32 READONLY 'CONST'
aDsound_dll:
db 044h,053h,04Fh,055h,04Eh,044h,02Eh,064h,06Ch,06Ch,00h,00h,00h,00h,00h,00h
aDdraw_dll:
db 044h,044h,052h,041h,057h,02Eh,064h,06Ch,06Ch,00h,00h,00h
.rdata ends
end
