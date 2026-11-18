.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern aAbseil_0:byte
extern aArrestgun:byte
extern aAtm:byte
extern aBike_elbowl:byte
extern aBike_elbowr:byte
extern aBike_fall_off:byte
extern aBike_fallr:byte
extern aBike_pickupl:byte
extern aBike_pickupr:byte
extern aBike_pullupl:byte
extern aBike_pullupr:byte
extern aBomber:byte
extern aCar_crawloutrhs:byte
extern aCar_dead_lhs:byte
extern aCar_dead_rhs:byte
extern aCar_hookertalk:byte
extern aCar_lb:byte
extern aCar_lb_pro:byte
extern aCar_lb_weak:byte
extern aCar_lsit:byte
extern aCar_rollout_lhs:byte
extern aCar_rollout_rhs:byte
extern aCar_sit:byte
extern aCar_sit_pro:byte
extern aCar_sit_weak:byte
extern aCar_sitp:byte
extern aCar_sitplo:byte
extern aCar_tune_radio:byte
extern aClimb_idle:byte
extern aClimb_jump:byte
extern aClimb_jump2fall:byte
extern aClimb_jump_b:byte
extern aClimb_pull:byte
extern aClimb_stand:byte
extern aClimb_stand_finish:byte
extern aCrouch_roll_l:byte
extern aCrouch_roll_r:byte
extern aDam_arml_frmbk:byte
extern aDam_arml_frmft:byte
extern aDam_arml_frmlt:byte
extern aDam_armr_frmbk:byte
extern aDam_armr_frmft:byte
extern aDam_armr_frmrt:byte
extern aDam_legl_frmbk:byte
extern aDam_legl_frmft:byte
extern aDam_legl_frmlt:byte
extern aDam_legr_frmbk:byte
extern aDam_legr_frmft:byte
extern aDam_legr_frmrt:byte
extern aDam_stomach_frmbk:byte
extern aDam_stomach_frmft:byte
extern aDam_stomach_frmlt:byte
extern aDam_stomach_frmrt:byte
extern aDrive_boat:byte
extern aDrive_boat_back:byte
extern aDrive_boat_l:byte
extern aDrive_boat_r:byte
extern aDrive_l:byte
extern aDrive_l_pro:byte
extern aDrive_l_pro_slow:byte
extern aDrive_l_slow:byte
extern aDrive_l_weak:byte
extern aDrive_l_weak_slow:byte
extern aDrive_lo_l:byte
extern aDrive_lo_r:byte
extern aDrive_r:byte
extern aDrive_r_pro:byte
extern aDrive_r_pro_slow:byte
extern aDrive_r_slow:byte
extern aDrive_r_weak:byte
extern aDrive_r_weak_slow:byte
extern aDrive_truck:byte
extern aDrive_truck_back:byte
extern aDrive_truck_l:byte
extern aDrive_truck_r:byte
extern aDriveby_l:byte
extern aDriveby_r:byte
extern aDrivebyl_l:byte
extern aDrivebyl_r:byte
extern aDrown:byte
extern aDuck_cower:byte
extern aEndchat_01:byte
extern aEndchat_02:byte
extern aEndchat_03:byte
extern aEv_dive:byte
extern aEv_step:byte
extern aFacanger:byte
extern aFacgum:byte
extern aFacsurp:byte
extern aFacsurpm:byte
extern aFactalk:byte
extern aFacurios:byte
extern aFall_back:byte
extern aFall_collapse:byte
extern aFall_fall:byte
extern aFall_front:byte
extern aFall_glide:byte
extern aFall_land:byte
extern aFight2idle:byte
extern aFightsh_bwd:byte
extern aFightsh_fwd:byte
extern aFightsh_left:byte
extern aFightsh_right:byte
extern aFightshb:byte
extern aFightshf:byte
extern aFlee_lkaround_01:byte
extern aFloor_hit:byte
extern aFloor_hit_f:byte
extern aFucku:byte
extern aGang_gunstand:byte
extern aGas_cwr:byte
extern aGetup:byte
extern aGetup_front:byte
extern aGun_2_idle:byte
extern aGun_stand:byte
extern aGuncrouchbwd:byte
extern aGuncrouchfwd:byte
extern aGunmove_bwd:byte
extern aGunmove_fwd:byte
extern aGunmove_l:byte
extern aGunmove_r:byte
extern aHandscower:byte
extern aHandsup_0:byte
extern aHit_back:byte
extern aHit_behind:byte
extern aHit_front:byte
extern aHit_l:byte
extern aHit_r:byte
extern aHit_walk:byte
extern aHit_wall:byte
extern aIdle_armed:byte
extern aIdle_chat:byte
extern aIdle_hbhb:byte
extern aIdle_stance:byte
extern aIdle_taxi:byte
extern aIdle_tired:byte
extern aJump_glide:byte
extern aJump_land:byte
extern aJump_launch:byte
extern aJump_launch_r:byte
extern aKart_drive:byte
extern aKart_l:byte
extern aKart_lb:byte
extern aKart_r:byte
extern aKd_left:byte
extern aKd_right:byte
extern aKo_shot_face:byte
extern aKo_shot_front:byte
extern aKo_shot_stom:byte
extern aKo_skid_back:byte
extern aKo_skid_front:byte
extern aKo_spin_l:byte
extern aKo_spin_r:byte
extern aPass_smoke_in_car:byte
extern aPhone_in:byte
extern aPhone_out:byte
extern aPhone_talk:byte
extern aRoadcross:byte
extern aRun_civi:byte
extern aRun_stop:byte
extern aRun_stopr:byte
extern aSeat_down:byte
extern aSeat_idle:byte
extern aSeat_up:byte
extern aShot_leftp:byte
extern aShot_partial:byte
extern aShot_partial_b:byte
extern aShot_rightp:byte
extern aShove_partial:byte
extern aSmoke_in_car:byte
extern aSprint_panic:byte
extern aSwim_tread:byte
extern aTap_hand:byte
extern aTap_handp:byte
extern aTurn_180:byte
extern aTurn_l:byte
extern aTurn_r:byte
extern aWalk_civi:byte
extern aWalk_doorpartial:byte
extern aWalk_start:byte
extern aWeapon_crouch:byte
extern aXpressscratch:byte
public pedAnim
_DATA segment para public use32 'DATA'
pedAnim:
dd offset aWalk_civi
dd offset aRun_civi
dd offset aSprint_panic
dd offset aIdle_stance
dd offset aRoadcross
dd offset aWalk_start
dd offset aRun_stop
dd offset aRun_stopr
dd offset aIdle_hbhb
dd offset aIdle_hbhb
dd offset aIdle_tired
dd offset aIdle_armed
dd offset aIdle_chat
dd offset aIdle_taxi
dd offset aSwim_tread
dd offset aKo_shot_front
dd offset aKo_shot_front
dd offset aKo_shot_front
dd offset aKo_shot_front
dd offset aKo_shot_face
dd offset aKo_shot_stom
dd offset aGas_cwr
dd offset aKd_left
dd offset aKd_right
dd offset aKo_skid_front
dd offset aKo_spin_r
dd offset aKo_skid_back
dd offset aKo_spin_l
dd offset aShot_partial
dd offset aShot_leftp
dd offset aShot_partial_b
dd offset aShot_rightp
dd offset aHit_front
dd offset aHit_l
dd offset aHit_back
dd offset aHit_r
dd offset aFloor_hit
dd offset aHit_walk
dd offset aHit_wall
dd offset aFloor_hit_f
dd offset aHit_behind
dd offset aFightsh_fwd
dd offset aFightsh_left
dd offset aFightsh_bwd
dd offset aFightsh_right
dd offset aFightshf
dd offset aFightshb
dd offset aFight2idle
dd offset aBomber
dd offset aGun_stand
dd offset aGunmove_fwd
dd offset aGunmove_l
dd offset aGunmove_bwd
dd offset aGunmove_r
dd offset aGun_2_idle
dd offset aWeapon_crouch
dd offset aGuncrouchfwd
dd offset aCrouch_roll_l
dd offset aGuncrouchbwd
dd offset aCrouch_roll_r
dd offset aCar_sit
dd offset aCar_lsit
dd offset aCar_sit_weak
dd offset aCar_sit_pro
dd offset aCar_sitp
dd offset aCar_sitplo
dd offset aDrive_l
dd offset aDrive_r
dd offset aDrive_lo_l
dd offset aDrive_lo_r
dd offset aDrive_l_weak
dd offset aDrive_r_weak
dd offset aDrive_l_pro
dd offset aDrive_r_pro
dd offset aDriveby_l
dd offset aDriveby_r
dd offset aDrivebyl_l
dd offset aDrivebyl_r
dd offset aCar_lb
dd offset aCar_lb_weak
dd offset aCar_lb_pro
dd offset aDrive_boat
dd offset aDrive_boat_l
dd offset aDrive_boat_r
dd offset aDrive_boat_back
dd offset aDrive_l_slow
dd offset aDrive_r_slow
dd offset aDrive_l_weak_slow
dd offset aDrive_r_weak_slow
dd offset aDrive_l_pro_slow
dd offset aDrive_r_pro_slow
dd offset aDrive_truck
dd offset aDrive_truck_l
dd offset aDrive_truck_r
dd offset aDrive_truck_back
dd offset aKart_drive
dd offset aKart_l
dd offset aKart_r
dd offset aKart_lb
dd offset aBike_pickupr
dd offset aBike_pickupl
dd offset aBike_pullupr
dd offset aBike_pullupl
dd offset aBike_elbowl
dd offset aBike_elbowr
dd offset aBike_fall_off
dd offset aBike_fallr
dd offset aCar_hookertalk
dd offset aCar_crawloutrhs
dd offset aCar_crawloutrhs
dd offset aCar_rollout_lhs
dd offset aCar_rollout_rhs
dd offset aGetup
dd offset aGetup
dd offset aGetup
dd offset aGetup_front
dd offset aJump_launch
dd offset aJump_launch_r
dd offset aJump_glide
dd offset aJump_land
dd offset aFall_fall
dd offset aFall_glide
dd offset aFall_land
dd offset aFall_collapse
dd offset aFall_back
dd offset aFall_front
dd offset aEv_step
dd offset aEv_dive
dd offset aClimb_jump
dd offset aClimb_idle
dd offset aClimb_pull
dd offset aClimb_stand
dd offset aClimb_stand_finish
dd offset aClimb_jump_b
dd offset aClimb_jump2fall
dd offset aXpressscratch
dd offset aTurn_180
dd offset aTurn_l
dd offset aTurn_r
dd offset aArrestgun
dd offset aDrown
dd offset aDuck_cower
dd offset aHandsup_0
dd offset aHandscower
dd offset aFucku
dd offset aPhone_in
dd offset aPhone_out
dd offset aPhone_talk
dd offset aSeat_down
dd offset aSeat_up
dd offset aSeat_idle
dd offset aAtm
dd offset aAbseil_0
dd offset aWalk_doorpartial
dd offset aFacsurp
dd offset aFacsurpm
dd offset aFacurios
dd offset aFacanger
dd offset aFacanger
dd offset aFacanger
dd offset aFactalk
dd offset aFacgum
dd offset aTap_hand
dd offset aTap_handp
dd offset aShove_partial
dd offset aFlee_lkaround_01
dd offset aEndchat_01
dd offset aEndchat_02
dd offset aEndchat_03
dd offset aSmoke_in_car
dd offset aPass_smoke_in_car
dd offset aDam_arml_frmbk
dd offset aDam_arml_frmft
dd offset aDam_arml_frmlt
dd offset aDam_armr_frmbk
dd offset aDam_armr_frmft
dd offset aDam_armr_frmrt
dd offset aDam_legl_frmbk
dd offset aDam_legl_frmft
dd offset aDam_legl_frmlt
dd offset aDam_legr_frmbk
dd offset aDam_legr_frmft
dd offset aDam_legr_frmrt
dd offset aDam_stomach_frmbk
dd offset aDam_stomach_frmft
dd offset aDam_stomach_frmlt
dd offset aDam_stomach_frmrt
dd offset aCar_dead_lhs
dd offset aCar_dead_rhs
dd offset aCar_tune_radio
dd offset aGang_gunstand
_DATA ends
end
