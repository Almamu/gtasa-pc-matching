.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public __rxHeapInitialSize
public __rxPipelineMaxNodes
_DATA segment byte public use32 'DATA'
__rxHeapInitialSize:
db 00h,010h,00h,00h
__rxPipelineMaxNodes:
db 040h,00h,00h,00h
_DATA ends
end
