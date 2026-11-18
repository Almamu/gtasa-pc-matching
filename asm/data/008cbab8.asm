.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aActionallowed_:byte
extern aActionallowed_backup:byte
extern aActionallowed_play:byte
extern aActionallowed_print_redbook:byte
extern aActionallowed_transfer_nonsdmi:byte
extern aActionallowed_transfer_sdmi:byte
extern aBackup:byte
extern aBaselaurl:byte
extern aDrmheader_:byte
extern aDrmheader_cid:byte
extern aDrmheader_contentdistributor:byte
extern aDrmheader_kid:byte
extern aDrmheader_lainfo:byte
extern aDrmheader_securityversion:byte
extern aDrmheader_subscriptioncontentid:byte
extern aIsdrm:byte
extern aIsdrmcached:byte
extern aLicensestatedata_:byte
extern aLicensestatedata_play:byte
extern aLicensestatedata_print_redbook:byte
extern aLicensestatedata_transfer_nonsdmi:byte
extern aLicensestatedata_transfer_sdmi:byte
extern aLid:byte
extern aPlay:byte
extern aPrint_redbook:byte
extern aRights:byte
extern aTransfer_nonsdmi:byte
extern aTransfer_sdmi:byte
public _audioFileTypes
public unk_8cbb30
public unk_8cbb3c
_DATA segment byte public use32 'DATA'
dd offset aPlay
dd offset aPrint_redbook
dd offset aTransfer_sdmi
dd offset aTransfer_nonsdmi
dd offset aBackup
dd offset aIsdrm
dd offset aIsdrmcached
dd offset aBaselaurl
dd offset aRights
dd offset aLid
dd offset aActionallowed_
dd offset aActionallowed_play
dd offset aActionallowed_print_redbook
dd offset aActionallowed_transfer_sdmi
dd offset aActionallowed_transfer_nonsdmi
dd offset aActionallowed_backup
dd offset aLicensestatedata_
dd offset aLicensestatedata_play
dd offset aLicensestatedata_print_redbook
dd offset aLicensestatedata_transfer_sdmi
dd offset aLicensestatedata_transfer_nonsdmi
dd offset aDrmheader_
dd offset aDrmheader_kid
dd offset aDrmheader_lainfo
dd offset aDrmheader_cid
dd offset aDrmheader_securityversion
dd offset aDrmheader_contentdistributor
dd offset aDrmheader_subscriptioncontentid
_audioFileTypes:
db 02Eh,06Fh,067h,067h,00h,00h,00h,00h
unk_8cbb30:
db 01h,00h,00h,00h,02Eh,06Dh,070h,033h,00h,00h,00h,00h
unk_8cbb3c:
db 04h,00h,00h,00h,02Eh,077h,061h,076h,00h,00h,00h,00h,02h,00h,00h,00h
db 02Eh,077h,06Dh,061h,00h,00h,00h,00h,03h,00h,00h,00h,02Eh,077h,06Dh,076h
db 00h,00h,00h,00h,03h,00h,00h,00h,02Eh,061h,061h,063h,00h,00h,00h,00h
db 04h,00h,00h,00h,02Eh,06Dh,034h,061h,00h,00h,00h,00h,04h,00h,00h,00h
db 02Eh,06Dh,06Fh,076h,00h,00h,00h,00h,04h,00h,00h,00h
_DATA ends
end
