.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aM_empty_ped:byte
extern aM_norm_ped:byte
extern aM_steal_ped:byte
extern aM_tough_ped:byte
extern aM_weak_ped:byte
extern aMission_grp:byte
public unk_8d2358
public unk_8d235c
public unk_8d2360
public _ZN29CDecisionMakerTypesFileLoader15ms_ped_DM_NamesE
public unk_8d2378
public _ZN16CPedIntelligence20ms_iDesiredMoveStateE
public unk_8d2380
public unk_8d2384
public unk_8d2388
public unk_8d2398
_DATA segment byte public use32 'DATA'
unk_8d2358:
db 0F4h,01h,00h,00h
unk_8d235c:
db 0B8h,0Bh,00h,00h
unk_8d2360:
db 0C8h,00h,00h,00h
_ZN29CDecisionMakerTypesFileLoader15ms_ped_DM_NamesE:
dd offset aM_empty_ped
dd offset aM_norm_ped
dd offset aM_tough_ped
dd offset aM_weak_ped
dd offset aM_steal_ped
unk_8d2378:
dd offset aMission_grp
_ZN16CPedIntelligence20ms_iDesiredMoveStateE:
db 06h,00h,00h,00h
unk_8d2380:
db 09Ah,099h,099h,03Eh
unk_8d2384:
db 00h,00h,0F0h,041h
unk_8d2388:
db 00h,00h,048h,042h,00h,00h,00h,03Fh,00h,00h,00h,040h,00h,00h,080h,03Fh
unk_8d2398:
db 00h,00h,020h,040h
_DATA ends
end
