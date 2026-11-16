.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _sub_807C10:near
extern sub_817508:near
extern sub_818020:near
extern sub_818041:near
public __imp_DirectDrawCreateEx
public __imp_DirectInput8Create
public __imp_DSOUND_11
public __imp_Direct3DCreate9
public unk_8e3ee0
public unk_8e3ee4
public unk_8e3ee8
public unk_8e3eec
public unk_8e3ef0
public unk_8e3ef4
public unk_8e3ef8
public unk_8e3efc
public _iplInstBlockNum
public _iplInstBlocks
public unk_8e3fa8
public _ZN9CIplStore12ms_pQuadTreeE
public _ZN9CIplStore8ms_pPoolE
public unk_8e3fb8
public unk_8e3fbc
public unk_8e3fc0
public unk_8e3fc4
public unk_8e3fc8
public unk_8e3fcc
public unk_8e3fd0
public unk_8e3fd4
public unk_8e3fd8
public _streamCreateFlags
public _streamingInitialized
public _overlappedIO
public _requestQueue
public _requestQueueHead
public _requestQueueTail
public _requestQueueSize
public _streams
_DATA segment byte public use32 'DATA'
__imp_DirectDrawCreateEx:
dd offset sub_818041
db 00h,00h,00h,00h
__imp_DirectInput8Create:
dd offset sub_817508
db 00h,00h,00h,00h
__imp_DSOUND_11:
dd offset sub_818020
db 00h,00h,00h,00h
__imp_Direct3DCreate9:
dd offset _sub_807C10
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e3ee0:
db 00h,00h,00h,00h
unk_8e3ee4:
db 00h,00h,00h,00h
unk_8e3ee8:
db 00h,00h,00h,00h
unk_8e3eec:
db 00h,00h,00h,00h
unk_8e3ef0:
db 00h,00h,00h,00h
unk_8e3ef4:
db 00h,00h,00h,00h
unk_8e3ef8:
db 00h,00h,00h,00h
unk_8e3efc:
db 00h,00h,00h,00h
_iplInstBlockNum:
db 00h,00h,00h,00h,00h,00h,00h,00h
_iplInstBlocks:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e3fa8:
db 00h,00h,00h,00h
_ZN9CIplStore12ms_pQuadTreeE:
db 00h,00h,00h,00h
_ZN9CIplStore8ms_pPoolE:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e3fb8:
db 00h,00h,00h,00h
unk_8e3fbc:
db 00h,00h,00h,00h
unk_8e3fc0:
db 00h,00h,00h,00h
unk_8e3fc4:
db 00h,00h,00h,00h
unk_8e3fc8:
db 00h,00h,00h,00h
unk_8e3fcc:
db 00h,00h,00h,00h
unk_8e3fd0:
db 00h,00h,00h,00h
unk_8e3fd4:
db 00h,00h,00h,00h
unk_8e3fd8:
db 00h,00h,00h,00h,00h,00h,00h,00h
_streamCreateFlags:
db 00h,00h,00h,00h
_streamingInitialized:
db 00h,00h,00h,00h
_overlappedIO:
db 00h,00h,00h,00h
_requestQueue:
db 00h,00h,00h,00h
_requestQueueHead:
db 00h,00h,00h,00h
_requestQueueTail:
db 00h,00h,00h,00h
_requestQueueSize:
db 00h,00h,00h,00h
_streams:
db 00h,00h,00h,00h
_DATA ends
end
