.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN20CAERadioTrackManager18m_nStatsPassedCat1E:byte
extern _ZN20CAERadioTrackManager19m_nStatsPassedRiot1E:byte
extern _ZN20CAERadioTrackManager19m_nStatsStartedCat2E:byte
extern _ZN20CAERadioTrackManager20m_nStatsCitiesPassedE:byte
extern _ZN20CAERadioTrackManager20m_nStatsPassedLAFin2E:byte
extern _ZN20CAERadioTrackManager20m_nStatsPassedRyder2E:byte
extern _ZN20CAERadioTrackManager20m_nStatsPassedStrap4E:byte
extern _ZN20CAERadioTrackManager20m_nStatsPassedSweet2E:byte
extern _ZN20CAERadioTrackManager20m_nStatsPassedTruth2E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedCasino3E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedCasino6E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedDesert1E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedDesert3E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedDesert5E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedDesert8E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedFarlie3E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedSCrash1E:byte
extern _ZN20CAERadioTrackManager21m_nStatsPassedVCrash2E:byte
extern _ZN20CAERadioTrackManager21m_nStatsStartedCrash1E:byte
extern _ZN20CAERadioTrackManager22m_nStatsPassedCasino10E:byte
extern _ZN20CAERadioTrackManager22m_nStatsPassedDesert10E:byte
extern _ZN20CAERadioTrackManager22m_nStatsPassedMansion2E:byte
extern _ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE:byte
extern _ZN20CAERadioTrackManager23m_nStatsStartedBadlandsE:byte
extern _ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE:byte
extern _ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE:byte
extern _ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE:byte
extern _ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE:byte
extern _ZN6CClock17ms_nGameClockDaysE:byte
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN6CClock19ms_nGameClockMonthsE:byte
extern _ZN6CStats12GetStatValueEt:near
extern __ftol2:near
extern _ZN6CClock11daysInMonthE:byte
public _ZN20CAERadioTrackManager27CheckForMissionStatsChangesEv
public loc_4e8437
public loc_4e8443
public loc_4e846d
public loc_4e84b1
public loc_4e84de
public loc_4e854b
public loc_4e85b6
public loc_4e8623
public loc_4e8690
public loc_4e86fd
public loc_4e876a
public loc_4e87d7
public loc_4e8844
public loc_4e88b1
public loc_4e891e
public loc_4e898b
public loc_4e89f8
public loc_4e8a65
public loc_4e8ad2
public loc_4e8b3f
public loc_4e8bac
public loc_4e8c19
public loc_4e8c86
public loc_4e8cf3
public loc_4e8d60
public loc_4e8dcd
public loc_4e8e3a
.text segment byte public use32 'CODE'
_ZN20CAERadioTrackManager27CheckForMissionStatsChangesEv:
push ecx
cmp byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 3
je short loc_4e846d
movzx ecx, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE]
sub ecx, eax
jns short loc_4e8443
mov al, byte ptr ds:[_ZN6CClock19ms_nGameClockMonthsE]
dec al
jns short loc_4e8437
add al, 0Ch
loc_4e8437:
movsx edx, al
movzx eax, byte ptr [edx + _ZN6CClock11daysInMonthE]
add ecx, eax
loc_4e8443:
movsx edx, byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE]
movzx eax, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
lea ecx, [ecx + ecx*2]
shl ecx, 3
sub ecx, edx
movzx edx, byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE]
add ecx, eax
cmp ecx, edx
jl short loc_4e846d
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 3
loc_4e846d:
push 0B5h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsCitiesPassedE]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e84de
push 0B5h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsCitiesPassedE], al
je short loc_4e84b1
cmp al, 2
jne short loc_4e84de
loc_4e84b1:
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
dec al
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 018h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 1
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], al
loc_4e84de:
push 0147h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedCasino3E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e854b
push 0147h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedCasino3E], al
jne short loc_4e854b
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0
loc_4e854b:
push 0148h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedCasino6E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e85b6
push 0148h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedCasino6E], al
jne short loc_4e85b6
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], al
loc_4e85b6:
push 0149h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager22m_nStatsPassedCasino10E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8623
push 0149h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager22m_nStatsPassedCasino10E], al
jne short loc_4e8623
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 2
loc_4e8623:
push 013Eh
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager18m_nStatsPassedCat1E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8690
push 013Eh
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager18m_nStatsPassedCat1E], al
jne short loc_4e8690
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 3
loc_4e8690:
push 0140h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert1E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e86fd
push 0140h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert1E], al
jne short loc_4e86fd
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 4
loc_4e86fd:
push 014Ah
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert3E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e876a
push 014Ah
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert3E], al
jne short loc_4e876a
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 5
loc_4e876a:
push 014Bh
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert5E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e87d7
push 014Bh
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert5E], al
jne short loc_4e87d7
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 6
loc_4e87d7:
push 014Ch
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert8E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8844
push 014Ch
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedDesert8E], al
jne short loc_4e8844
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 7
loc_4e8844:
push 014Dh
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager22m_nStatsPassedDesert10E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e88b1
push 014Dh
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager22m_nStatsPassedDesert10E], al
jne short loc_4e88b1
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 8
loc_4e88b1:
push 0137h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedFarlie3E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e891e
push 0137h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedFarlie3E], al
jne short loc_4e891e
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 9
loc_4e891e:
push 0143h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedLAFin2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e898b
push 0143h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedLAFin2E], al
jne short loc_4e898b
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0Ah
loc_4e898b:
push 0134h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager22m_nStatsPassedMansion2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e89f8
push 0134h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager22m_nStatsPassedMansion2E], al
jne short loc_4e89f8
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0Bh
loc_4e89f8:
push 0136h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedRyder2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8a65
push 0136h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedRyder2E], al
jne short loc_4e8a65
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0Ch
loc_4e8a65:
push 014Fh
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager19m_nStatsPassedRiot1E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8ad2
push 014Fh
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager19m_nStatsPassedRiot1E], al
jne short loc_4e8ad2
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0Dh
loc_4e8ad2:
push 0150h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedSCrash1E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8b3f
push 0150h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedSCrash1E], al
jne short loc_4e8b3f
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0Eh
loc_4e8b3f:
push 0151h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedStrap4E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8bac
push 0151h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedStrap4E], al
jne short loc_4e8bac
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 0Fh
loc_4e8bac:
push 012Eh
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedSweet2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8c19
push 012Eh
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedSweet2E], al
jne short loc_4e8c19
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 010h
loc_4e8c19:
push 0152h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedTruth2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8c86
push 0152h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager20m_nStatsPassedTruth2E], al
jne short loc_4e8c86
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 011h
loc_4e8c86:
push 0153h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedVCrash2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8cf3
push 0153h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsPassedVCrash2E], al
jne short loc_4e8cf3
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 012h
loc_4e8cf3:
push 0154h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager23m_nStatsStartedBadlandsE]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8d60
push 0154h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nStatsStartedBadlandsE], al
jne short loc_4e8d60
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 013h
loc_4e8d60:
push 0155h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager19m_nStatsStartedCat2E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8dcd
push 0155h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager19m_nStatsStartedCat2E], al
jne short loc_4e8dcd
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 014h
loc_4e8dcd:
push 0156h
call near ptr _ZN6CStats12GetStatValueEt
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsStartedCrash1E]
mov dword ptr [esp + 4], eax
add esp, 4
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fcompp
fnstsw ax
test ah, 5
jp short loc_4e8e3a
push 0156h
call near ptr _ZN6CStats12GetStatValueEt
add esp, 4
call near ptr __ftol2
cmp al, 1
mov byte ptr ds:[_ZN20CAERadioTrackManager21m_nStatsStartedCrash1E], al
jne short loc_4e8e3a
mov cl, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov dl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
mov byte ptr ds:[_ZN20CAERadioTrackManager28m_nStatsLastHitGameClockDaysE], cl
mov byte ptr ds:[_ZN20CAERadioTrackManager29m_nStatsLastHitGameClockHoursE], dl
mov byte ptr ds:[_ZN20CAERadioTrackManager27m_nStatsLastHitTimeOutHoursE], 0A8h
mov byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE], 2
mov byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE], 015h
loc_4e8e3a:
pop ecx
ret
db 090h,090h,090h,090h
.text ends
end
