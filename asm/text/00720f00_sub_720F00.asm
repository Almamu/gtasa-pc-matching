.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
public _sub_720F00
.text segment byte public use32 'CODE'
_sub_720F00:
mov edx, dword ptr [esp + 8]
lea eax, [ecx + 0A4Ch]
push eax
mov eax, dword ptr [esp + 8]
push edx
push eax
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
setne al
ret 8
db 090h,090h
.text ends
end
