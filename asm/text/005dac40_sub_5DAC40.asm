.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_:near
extern _Z24setMatColourAndTextureCBP10RpMaterialPv:near
extern tmptexture_:byte
public _sub_5DAC40
.text segment byte public use32 'CODE'
_sub_5DAC40:
lea ecx, [esp + 4]
push ecx
mov dword ptr ds:[tmptexture_], eax
mov eax, dword ptr [edx + 018h]
push offset _Z24setMatColourAndTextureCBP10RpMaterialPv
push eax
call near ptr _Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_
add esp, 0Ch
ret
db 090h,090h,090h,090h
.text ends
end
