; Weak externals for the matching link by LINK 7.0 (link/gta_sa.rsp gives this right after src_Game_Control_phones.obj): each
; ALIAS joins a name an object asks for to the one its definition has, as nothing defines the first. Written by
; tools/link7.py --write-response from config/aliases; each goes when the sources ask for the defined name (#4819, #4820)
EXTERNDEF ?AddMessage@CMessages@@SAXPADIG_N@Z:PROC
ALIAS <?AddMessage@CMessages@@SAXPAGIG_N@Z> = <?AddMessage@CMessages@@SAXPADIG_N@Z>
END
