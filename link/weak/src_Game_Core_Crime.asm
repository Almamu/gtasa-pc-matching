; Weak externals for the matching link by LINK 7.0 (link/gta_sa.rsp gives this right after src_Game_Core_Crime.obj): each
; ALIAS joins a name an object asks for to the one its definition has, as nothing defines the first. Written by
; tools/link7.py --write-response from config/aliases; each goes when the sources ask for the defined name (#4819, #4820)
EXTERNDEF ?GetWantedLevel@CPlayerPed@@QAEHXZ:PROC
ALIAS <?GetWantedLevel@CPed@@QAEHXZ> = <?GetWantedLevel@CPlayerPed@@QAEHXZ>
END
