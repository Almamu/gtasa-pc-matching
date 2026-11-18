.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public Scene
public Camera
_BSS segment byte public use32 'BSS'
Scene:
db 4 dup (?)
Camera:
db 4 dup (?)
_BSS ends
end
