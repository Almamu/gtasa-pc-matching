.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public pDst
public unk_bd0170
public unk_bd0171
public unk_bd0172
public unk_bd0b70
public _screenshotFileHandle
public _screenshotFileBuf
public g_tmp_buffer
public g_tmp_buffer_size
_BSS segment para public use32 'BSS'
pDst:
db 16 dup (?)
unk_bd0170:
db 1 dup (?)
unk_bd0171:
db 1 dup (?)
unk_bd0172:
db 2558 dup (?)
unk_bd0b70:
db 4 dup (?)
_screenshotFileHandle:
db 4 dup (?)
_screenshotFileBuf:
db 204800 dup (?)
g_tmp_buffer:
db 4 dup (?)
g_tmp_buffer_size:
db 4 dup (?)
_BSS ends
end
