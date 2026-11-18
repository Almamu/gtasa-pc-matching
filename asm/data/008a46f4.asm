.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern sub_84c6c0:near
extern sub_84c6e0:near
extern sub_84c700:near
extern sub_84c720:near
extern sub_84c740:near
extern sub_84c760:near
extern sub_84c780:near
extern sub_84c7a0:near
extern sub_84c7c0:near
extern sub_84c7e0:near
extern sub_84c800:near
extern sub_84c820:near
extern sub_84c840:near
extern sub_84c860:near
extern sub_84c880:near
extern sub_84c8a0:near
extern sub_84c8c0:near
extern sub_84c8e0:near
extern sub_84c900:near
extern sub_84c920:near
extern sub_84c940:near
extern sub_84c960:near
extern sub_84c980:near
extern sub_84c9a0:near
_DATA segment byte public use32 'DATA'
dd offset sub_84c6c0
dd offset sub_84c6e0
dd offset sub_84c700
dd offset sub_84c720
dd offset sub_84c740
dd offset sub_84c760
dd offset sub_84c780
dd offset sub_84c7a0
dd offset sub_84c7c0
dd offset sub_84c7e0
dd offset sub_84c800
dd offset sub_84c820
dd offset sub_84c840
dd offset sub_84c860
dd offset sub_84c880
dd offset sub_84c8a0
dd offset sub_84c8c0
dd offset sub_84c8e0
dd offset sub_84c900
dd offset sub_84c920
dd offset sub_84c940
dd offset sub_84c960
dd offset sub_84c980
dd offset sub_84c9a0
_DATA ends
end
