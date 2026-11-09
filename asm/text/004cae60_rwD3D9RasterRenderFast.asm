.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _rwD3D9RasterRenderGeneric:near
public __rwD3D9RasterRenderFast
.text segment byte public use32 'CODE'
__rwD3D9RasterRenderFast:
mov edx, dword ptr [esp + 8]
mov eax, dword ptr [esp + 4]
push 0
xor ecx, ecx
call near ptr _rwD3D9RasterRenderGeneric
add esp, 4
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
