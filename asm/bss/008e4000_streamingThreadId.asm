.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _streamingThreadId
public _streamSemaphore
public _streamingThread
public _streamHandles
public unk_8e4014
public unk_8e4018
public unk_8e401c
public unk_8e4020
public unk_8e4024
public unk_8e4028
public unk_8e402c
public _streamCount
public _openStreamCount
public _streamNames
public unk_8e4898
_BSS segment para public use32 'BSS'
_streamingThreadId:
db 4 dup (?)
_streamSemaphore:
db 4 dup (?)
_streamingThread:
db 8 dup (?)
_streamHandles:
db 4 dup (?)
unk_8e4014:
db 4 dup (?)
unk_8e4018:
db 4 dup (?)
unk_8e401c:
db 4 dup (?)
unk_8e4020:
db 4 dup (?)
unk_8e4024:
db 4 dup (?)
unk_8e4028:
db 4 dup (?)
unk_8e402c:
db 100 dup (?)
_streamCount:
db 4 dup (?)
_openStreamCount:
db 4 dup (?)
_streamNames:
db 2048 dup (?)
unk_8e4898:
db 8 dup (?)
_BSS ends
end
