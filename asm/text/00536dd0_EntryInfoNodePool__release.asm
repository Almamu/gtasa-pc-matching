.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CPools21ms_pEntryInfoNodePoolE:byte
public _EntryInfoNodePool__release
public loc_536dff
.text segment byte public use32 'CODE'
_EntryInfoNodePool__release:
mov ecx, dword ptr [esp + 4]
push esi
mov esi, dword ptr ds:[_ZN6CPools21ms_pEntryInfoNodePoolE]
sub ecx, dword ptr [esi]
mov eax, 066666667h
imul ecx
mov ecx, dword ptr [esi + 4]
sar edx, 3
mov eax, edx
shr eax, 01Fh
add edx, eax
lea eax, [ecx + edx*1]
or byte ptr [eax], 080h
cmp edx, dword ptr [esi + 0Ch]
jge short loc_536dff
mov dword ptr [esi + 0Ch], edx
loc_536dff:
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
