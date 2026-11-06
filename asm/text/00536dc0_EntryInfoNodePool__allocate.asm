.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPool_CEntryInfoNode__allocate:near
extern _ZN6CPools21ms_pEntryInfoNodePoolE:byte
public _EntryInfoNodePool__allocate
.text segment byte public use32 'CODE'
_EntryInfoNodePool__allocate:
mov ecx, dword ptr ds:[_ZN6CPools21ms_pEntryInfoNodePoolE]
jmp near ptr CPool_CEntryInfoNode__allocate
db 090h,090h,090h,090h,090h
.text ends
end
