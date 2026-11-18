.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public aD3d9_dll
public aC_1
.rdata segment para public use32 READONLY 'CONST'
aD3d9_dll:
db 064h,033h,064h,039h,02Eh,064h,06Ch,06Ch,00h
aC_1:
db 096h,00h,00h,00h,00h,00h,00h
.rdata ends
end
