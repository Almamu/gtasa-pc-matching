.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public gbLARiots
public gbLARiots_NoPoliceCars
public gbBigWhiteDebugLightSwitchedOn
_BSS segment para public use32 'BSS'
db 24 dup (?)
gbLARiots:
db 1 dup (?)
gbLARiots_NoPoliceCars:
db 1 dup (?)
gbBigWhiteDebugLightSwitchedOn:
db 6 dup (?)
_BSS ends
end
