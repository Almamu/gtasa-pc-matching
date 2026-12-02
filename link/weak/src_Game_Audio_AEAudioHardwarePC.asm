; Weak externals for the matching link by LINK 7.0 (link/gta_sa.rsp gives this right after src_Game_Audio_AEAudioHardwarePC.obj): each
; ALIAS joins a name an object asks for to the one its definition has, as nothing defines the first. Written by
; tools/link7.py --write-response from config/aliases; each goes when the sources ask for the defined name (#4819, #4820)
EXTERNDEF ??0CAEBankLoader@@QAE@XZ:PROC
EXTERNDEF ??1CAEBankLoader@@QAE@XZ:PROC
ALIAS <??0CAEMP3BankLoader@@QAE@XZ> = <??0CAEBankLoader@@QAE@XZ>
ALIAS <??1CAEMP3BankLoader@@QAE@XZ> = <??1CAEBankLoader@@QAE@XZ>
END
