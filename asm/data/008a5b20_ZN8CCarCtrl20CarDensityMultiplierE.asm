.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN8CCarCtrl20CarDensityMultiplierE
public _ZN8CCarCtrl20MaxNumberOfCarsInUseE
public _ZN8CCarCtrl34bAllowEmergencyServicesToBeCreatedE
_DATA segment para public use32 'DATA'
_ZN8CCarCtrl20CarDensityMultiplierE:
db 00h,00h,080h,03Fh
_ZN8CCarCtrl20MaxNumberOfCarsInUseE:
db 0Ch,00h,00h,00h
_ZN8CCarCtrl34bAllowEmergencyServicesToBeCreatedE:
db 01h,00h,00h,00h
_DATA ends
end
