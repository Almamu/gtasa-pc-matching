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
_DATA ends
end
