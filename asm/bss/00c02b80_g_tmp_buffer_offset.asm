.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public g_tmp_buffer_offset
public unk_c02b84
public unk_c02b88
public unk_c02b8c
public unk_c02b90
public unk_c02b94
public unk_c02b98
_BSS segment para public use32 'BSS'
g_tmp_buffer_offset:
db 4 dup (?)
unk_c02b84:
db 4 dup (?)
unk_c02b88:
db 4 dup (?)
unk_c02b8c:
db 4 dup (?)
unk_c02b90:
db 4 dup (?)
unk_c02b94:
db 4 dup (?)
unk_c02b98:
db 4 dup (?)
_BSS ends
end
