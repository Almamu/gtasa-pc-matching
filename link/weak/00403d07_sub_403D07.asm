; Weak externals for the matching link by LINK 7.0 (link/gta_sa.rsp gives this right after 00403d07_sub_403D07.obj): each
; ALIAS joins a name an object asks for to the one its definition has, as nothing defines the first. Written by
; tools/link7.py --write-response from config/aliases; each goes when the sources ask for the defined name (#4819, #4820)
EXTERNDEF _GetModuleHandleA@4:PROC
EXTERNDEF _GetProcAddress@8:PROC
EXTERNDEF _LoadLibraryA@4:PROC
ALIAS <GetModuleHandleA> = <_GetModuleHandleA@4>
ALIAS <GetProcAddress> = <_GetProcAddress@8>
ALIAS <LoadLibraryA> = <_LoadLibraryA@4>
END
