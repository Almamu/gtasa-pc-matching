.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _MatrixOrthoNormalize:near
public _RwMatrixOrthoNormalize
.text segment byte public use32 'CODE'
_RwMatrixOrthoNormalize:
jmp near ptr _MatrixOrthoNormalize
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
