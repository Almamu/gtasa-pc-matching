.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _Z35RpAnimBlendClumpExtractAssociationsP7RpClump
.text segment byte public use32 'CODE'
_Z35RpAnimBlendClumpExtractAssociationsP7RpClump:
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [esp + 4]
mov eax, dword ptr [ecx + eax*1]
mov ecx, dword ptr [eax]
mov dword ptr [eax], 0
mov dword ptr [ecx + 4], 0
lea eax, [ecx - 4]
ret
.text ends
end
