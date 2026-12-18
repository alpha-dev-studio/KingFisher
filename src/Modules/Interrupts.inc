;**** **** **** **** **** **** **** **** **** **** **** **** ****
;
; KingFisher Module: Interrupts.inc
;Hardware Interrupt Service Routines (T0, T1, T2, T3, INT0, INT1, PCA0)
;
;**** **** **** **** **** **** **** **** **** **** **** **** ****
t0_int:
	jnb	Flags2.3, t0_int_ext_only		; Flags0.3 = TLM_ACTIVE

	push	PSW
	mov	PSW, #10h					; Private Register Bank 2

	dec	Temp1
	cjne	Temp1, #(Tlm_Gcr_Buf - 1), t0_int_dshot_tlm_transition

	inc	Temp1
	jb	RTX_PORT.RTX_PIN, t0_int_dshot_tlm_finish

t0_int_dshot_tlm_transition:
	cpl	RTX_PORT.RTX_PIN			; Toggle signal level
	mov	TL0, @Temp1					; Schedule next edge duration
	pop	PSW
	reti

t0_int_dshot_tlm_finish:
	anl	RTX_MDOUT, #((NOT(1 SHL RTX_PIN)) AND 0FFh)	; Return P0.4 to open-drain input
	setb	RTX_PORT.RTX_PIN
	clr	IE_ET0
	clr	TCON_TR0					; Stop free-running Timer 0
	clr	Flags2.3					; Clear TLM_ACTIVE
	mov	CKCON0, DShot_Save_CKCON0	; Restore exact DShot Timer 0/1 clock
	mov	TMOD, #0AAh					; Restore gated Timer 0/1
	mov	TL0, #0
	setb	TCON_TR0					; Re-enable gated Timer 0
	clr	TCON_IE0
	clr	TCON_IE1
	setb	IE_EX0
	setb	IE_EX1
	pop	PSW
	reti


t0_int_ext_only:
IF MCU_48MHZ >= 1
	inc	Timer0_X
ENDIF
	reti

;**** **** **** **** **** **** **** **** **** **** **** **** ****
; Timer 1 Interrupt: DShot Frame Decode & Non-Blocking Telemetry Trigger
;**** **** **** **** **** **** **** **** **** **** **** **** ****
t1_int:
	clr 	IE_EA
	clr	IE_EX0
	anl	EIE1, #0EFh
	clr	TCON_TR1
	mov	TL1, DShot_Timer_Preset
	push	PSW
	setb	PSW.3					; Register Bank 1 (exact stock BLHeli_S)
	push	ACC
	push	B
	clr	TMR2CN0_TR2
	mov	Temp1, TMR2L
	mov	Temp2, TMR2H
	setb	TMR2CN0_TR2
	setb	IE_EA
	mov	TL0, #0

	clr	C
	mov	A, Temp1
	subb	A, DShot_Frame_Start_L
	mov	Temp1, A
	mov	A, Temp2
	subb	A, DShot_Frame_Start_H
	mov	Temp2, A

	clr	C
	mov	A, Temp2
	rrc	A
	mov	Temp2, A
	mov	A, Temp1
	rrc	A
	mov	Temp1, A
	mov	A, Clock_Set_At_48MHz
	jz	t1_int_frame_time_scaled

	clr	C
	mov	A, Temp2
	rrc	A
	mov	Temp2, A
	mov	A, Temp1
	rrc	A
	mov	Temp1, A

t1_int_frame_time_scaled:
	mov	A, Temp2
	jnz	t1_int_fail
	mov	A, Temp1
	subb	A, DShot_Frame_Length_Thr
	jc	t1_int_fail
	subb	A, DShot_Frame_Length_Thr
	jnc	t1_int_fail

	mov	A, DPL
	cjne	A, #16, t1_int_fail

	mov	Temp5, #0
	mov	Temp4, #0
	mov	Temp3, #0
	mov	Temp2, #8
	mov	DPTR, #0
	mov	Temp1, DShot_Pwm_Thr
	mov	A, Clock_Set_At_48MHz
	jnz	t1_int_decode

	clr	C
	mov	A, Temp1
	rrc	A
	mov	Temp1, A

t1_int_decode:
	mov	Temp2, #8
t1_dec_msb_loop:
	movx	A, @DPTR
	inc	DPTR
	clr	C
	subb	A, Temp1
	mov	A, Temp4
	rlc	A
	mov	Temp4, A
	djnz	Temp2, t1_dec_msb_loop

	mov	Temp2, #8
t1_dec_lsb_loop:
	movx	A, @DPTR
	inc	DPTR
	clr	C
	subb	A, Temp1
	mov	A, Temp3
	rlc	A
	mov	Temp3, A
	djnz	Temp2, t1_dec_lsb_loop

	; XOR check (inverted checksum for Bidirectional DShot)
	mov	A, Temp4
	swap	A
	xrl	A, Temp4
	xrl	A, Temp3
	jnb	Flags2.RCP_BIDIR_DSHOT, t1_xor_check_go
	cpl	A
t1_xor_check_go:
	anl	A, #0F0h
	mov	Temp2, A
	mov	A, Temp3
	swap	A
	anl	A, #0F0h
	clr	C
	subb	A, Temp2
	jz	t1_int_xor_ok

t1_int_fail:
	mov	DPTR, #0
	setb	IE_EX0
	setb	IE_EX1
	ljmp	int0_int_outside_range

t1_int_xor_ok:
	mov	A, Temp4
	cpl	A
	swap A
	mov	Temp4, A
	anl	A, #0F0h
	mov	Temp2, A
	mov	A, Temp3
	cpl	A
	swap	A
	anl	A, #0Fh
	orl	A, Temp2
	mov	Temp3, A
	mov	A, Temp4
	anl	A, #0Fh
	mov	Temp4, A

	clr	C
	mov	A, Temp3
	mov	Temp2, A
	subb	A, #96
	mov	Temp3, A
	mov	A, Temp4
	subb	A, #0
	mov	Temp4, A
	jnc 	t1_normal_range

	clr	C	
	mov	A, Temp2
	mov	Temp4, #0
	mov	Temp3, #0
	mov	Temp2, #0
	jz 	t1_normal_range
	
	clr	C
	rrc	A
	jnc 	t1_dshot_set_cmd

	mov 	Temp2, A
	clr	C
	subb A, Dshot_Cmd
	jz 	t1_dshot_inc_cmd_cnt

t1_dshot_set_cmd:
	mov 	A, Temp2
	mov	Dshot_Cmd, A
	mov	Dshot_Cmd_Cnt, #0
	mov	Temp2, #0
	jmp 	t1_normal_range
	
t1_dshot_inc_cmd_cnt:
	inc 	Dshot_Cmd_Cnt
	
t1_normal_range:
	jnb	Flags3.PGM_BIDIR, t1_int_not_bidir

	clr	C
	mov	A, Temp3
	subb	A, #0D0h
	mov	Temp1, A
	mov	A, Temp4
	subb	A, #07h
	mov	Temp2, A
	jc	t1_int_bidir_fwd

	mov	A, Temp1
	mov	Temp3, A
	mov	A, Temp2
	mov	Temp4, A
	jb	Flags2.RCP_DIR_REV, t1_int_bidir_rev_chk
	setb	Flags2.RCP_DIR_REV
	ajmp	t1_int_bidir_rev_chk

t1_int_bidir_fwd:
	jnb	Flags2.RCP_DIR_REV, t1_int_bidir_rev_chk
	clr	Flags2.RCP_DIR_REV

t1_int_bidir_rev_chk:
	jb	Flags3.PGM_BIDIR_REV, ($+5)
	cpl	Flags2.RCP_DIR_REV

	clr	C
	mov	A, Temp3
	rlc	A
	mov	Temp3, A
	mov	A, Temp4
	rlc	A
	mov	Temp4, A
t1_int_not_bidir:
	mov	A, Temp4
	add	A, Temp4
	addc	A, Temp4
	addc	A, Temp4
	mov	Temp2, A
	clr	C
	mov	A, Temp4
	rrc	A
	mov	Temp4, A
	mov	A, Temp3
	rrc	A
	mov	Temp3, A
	mov	A, Temp3
	add	A, Temp2
	mov	Temp3, A
	mov	A, Temp4
	addc	A, #0
	mov	Temp4, A
	jnb	ACC.3, ($+7)

	mov	Temp3, #0FFh
	mov	Temp4, #0FFh

	mov	A, Flags1
	anl	A, #((1 SHL STARTUP_PHASE)+(1 SHL INITIAL_RUN_PHASE))
	jz	t1_int_startup_boosted

	jb	Flags1.MOTOR_STARTED, t1_int_startup_boosted

	mov	A, Pwm_Limit_Beg
	rlc	A
	mov	Temp2, A
	mov	A, Temp4
	jnz	t1_int_startup_boost_stall

	clr	C
	mov	A, Temp2
	subb	A, Temp3
	jc	t1_int_startup_boost_stall

	mov	A, Temp2
	mov	Temp3, A

t1_int_startup_boost_stall:
	mov	A, Stall_Cnt
	swap	A
	rlc	A
	add	A, Temp3
	mov	Temp3, A
	mov	A, Temp4
	addc	A, #0
	mov	Temp4, A

t1_int_startup_boosted:
	clr	C
	mov	A, Temp3
	rlc	A
	swap	A
	anl	A, #0Fh
	mov	Temp1, A
	mov	A, Temp4
	rlc	A
	swap	A
	anl	A, #0F0h
	orl	A, Temp1
	mov	Temp1, A
	jnz	t1_int_zero_rcp_checked

	mov	A, Temp3
	jz	t1_int_zero_rcp_checked

	mov	Temp1, #1
t1_int_zero_rcp_checked:
IF MCU_48MHZ == 0
	clr	C
	mov	A, Temp4
	rrc	A
	mov	Temp4, A
	mov	A, Temp3
	rrc	A
	mov	Temp3, A
ENDIF
	mov	DPTR, #0
	mov	A, Rcp_Outside_Range_Cnt
	jz	($+4)
	dec	Rcp_Outside_Range_Cnt

	jnb	Flags2.RCP_BIDIR_DSHOT, t1_no_bidir_tlm
	mov	A, Tlm_End_Ptr
	jz	t1_no_bidir_tlm				; Wait until first GCR packet is ready

	clr	IE_EA
	push	PSW
	mov	PSW, #10h
	mov	Temp1, Tlm_End_Ptr
	pop	PSW

	mov	CKCON0, #01h				; Timer 0 = sysclk / 4 (Bluejay exact!)
	mov	TMOD, #0A2h					; Timer 0 free-running 8-bit auto-reload
	setb	RTX_PORT.RTX_PIN
	orl	RTX_MDOUT, #(1 SHL RTX_PIN)	; Push-pull drive for fast 3.3V rising edges!
	mov	TL0, DShot_GCR_Start_Delay
	setb	Flags2.3					
	clr	TCON_TF0
	setb	IE_ET0
	setb	TCON_TR0
	setb	IE_EA
	ljmp	int0_int_pulse_ready

t1_no_bidir_tlm:
	setb	IE_EX0
	setb	IE_EX1
	ljmp	int0_int_pulse_ready

;**** **** **** **** **** **** **** **** **** **** **** **** ****
; Timer 2 Interrupt
;**** **** **** **** **** **** **** **** **** **** **** **** ****
t2_int:
	push	PSW
	push	ACC
	clr	TMR2CN0_TF2H
	inc	Timer2_X
IF MCU_48MHZ >= 1
	mov	A, Clock_Set_At_48MHz
	jz 	t2_int_start

	mov	A, Skip_T2_Int
	jz	t2_int_start

	mov	Skip_T2_Int, #0
	ajmp	t2_int_exit

t2_int_start:
	mov	Skip_T2_Int, #1
ENDIF
	mov	A, Rcp_Timeout_Cntd
	jz	($+4)
	dec	Rcp_Timeout_Cntd

	clr	C
	mov	A, New_Rcp
	jz	t2_int_rcp_stop

	mov	Rcp_Stop_Cnt, #0
	ajmp	t2_int_exit

t2_int_rcp_stop:
	mov	A, Rcp_Stop_Cnt
	add	A, #1
	mov	Rcp_Stop_Cnt, A
	jnc	($+5)
	mov	Rcp_Stop_Cnt, #0FFh

t2_int_exit:
	pop	ACC
	pop	PSW
	reti

;**** **** **** **** **** **** **** **** **** **** **** **** ****
; Timer 3 Interrupt
;**** **** **** **** **** **** **** **** **** **** **** **** ****
t3_int:
	clr 	IE_EA
	anl	EIE1, #7Fh
	mov	TMR3RLL, #0FAh
	mov	TMR3RLH, #0FFh
	clr	Flags0.T3_PENDING
	anl	TMR3CN0, #07Fh
	setb	IE_EA
	reti

;**** **** **** **** **** **** **** **** **** **** **** **** ****
; Int0 Interrupt (100% Exact Stock BLHeli_S for Smooth PWM & OneShot125)
;**** **** **** **** **** **** **** **** **** **** **** **** ****
int0_int:
	push	ACC
	mov	A, TL0
	jnb	Flags2.RCP_DSHOT, int0_int_not_dshot

	mov	TL1, DShot_Timer_Preset
	movx	@DPTR, A
	inc	DPTR
	pop	ACC
	reti

int0_int_not_dshot:
	pop	ACC
	clr	IE_EA
	anl	EIE1, #0EFh
	push	PSW
	push	ACC
	push	B
	setb	PSW.3
	setb	IE_EA
	Get_Rcp_Capture_Values
	jnb	Flags2.RCP_ONESHOT125, int0_int_fall_not_oneshot_125

	mov	A, Temp1
	mov	B, #56h
	mul	AB
	mov	Temp3, B
	mov	A, Temp2
	mov	B, #56h
	mul	AB
	add	A, Temp3
	mov	Temp3, A
	xch	A, B
	addc	A, #0
	mov	Temp4, A
	ljmp	int0_int_fall_gain_done

int0_int_fall_not_oneshot_125:
IF MCU_48MHZ >= 1
	clr	C
	mov	A, Temp3
	rrc	A
	mov	Temp3, A
	mov	A, Temp2
	rrc	A
	mov	Temp2, A
	mov	A, Temp1
	rrc	A
	mov	Temp1, A
ENDIF
	mov	A, Temp1
IF MCU_48MHZ == 0
	mov	B, #2Bh
ELSE
	mov	B, #56h
ENDIF
	mul	AB
	mov	Temp3, B
	mov	A, Temp2
IF MCU_48MHZ == 0
	mov	B, #2Bh
ELSE
	mov	B, #56h
ENDIF
	mul	AB
	add	A, Temp3
	mov	Temp3, A
	xch	A, B
	addc	A, #0
	clr	C	
	rrc	A
	mov	Temp4, A
	mov	A, Temp3
	rrc	A
	mov	Temp3, A
	clr	C
	mov	A, Temp4
	rrc	A						
	mov	Temp4, A
	mov	A, Temp3
	rrc	A
	mov	Temp3, A

int0_int_fall_gain_done:
	clr	C
	mov	A, Temp4
IF MCU_48MHZ == 0
	subb A, #09h
ELSE
	subb A, #12h
ENDIF
	jnc	int0_int_outside_range

	clr	C
	mov	A, Temp3
IF MCU_48MHZ == 0
	subb A, #9Ah
ELSE
	subb A, #34h
ENDIF
	mov	A, Temp4
IF MCU_48MHZ == 0
	subb A, #03h
ELSE
	subb A, #07h
ENDIF
	jnc	int0_int_check_full_range

int0_int_outside_range:
	inc	Rcp_Outside_Range_Cnt
	mov	A, Rcp_Outside_Range_Cnt
	jnz	($+4)
	dec	Rcp_Outside_Range_Cnt

	clr	C
	mov	A, Rcp_Outside_Range_Cnt
	subb	A, #50
	jnc	($+5)
	ljmp	int0_int_set_timeout

	mov	New_Rcp, #0
	ljmp	int0_int_exit

int0_int_check_full_range:
	mov	A, Rcp_Outside_Range_Cnt
	jz	($+4)
	dec	Rcp_Outside_Range_Cnt

	jnb	Flags2.RCP_FULL_RANGE, int0_int_set_min

	mov	Temp5, #0
IF MCU_48MHZ == 0
	mov	Temp6, #4
ELSE
	mov	Temp6, #8
ENDIF
	ajmp	int0_int_calculate

int0_int_set_min:
	mov	Temp5, Min_Throttle_L
	mov	Temp6, Min_Throttle_H
	jnb	Flags3.PGM_BIDIR, ($+7)
	mov	Temp5, Center_Throttle_L
	mov	Temp6, Center_Throttle_H

int0_int_calculate:
	clr	C
	mov	A, Temp3
	subb	A, Temp5
	mov	Temp3, A
	mov	A, Temp4					
	subb	A, Temp6
	mov	Temp4, A
	mov	Bit_Access_Int.0, C
	mov	Temp7, Throttle_Gain
	mov	Temp8, Throttle_Gain_M
	jnb	Flags3.PGM_BIDIR, int0_int_not_bidir

	jnc	int0_int_bidir_fwd

	jb	Flags2.RCP_DIR_REV, int0_int_bidir_rev_chk
	setb	Flags2.RCP_DIR_REV
	ajmp	int0_int_bidir_rev_chk

int0_int_bidir_fwd:
	jnb	Flags2.RCP_DIR_REV, int0_int_bidir_rev_chk
	clr	Flags2.RCP_DIR_REV

int0_int_bidir_rev_chk:
	jnb	Flags2.RCP_DIR_REV, ($+7)
	mov	Temp7, Throttle_Gain_BD_Rev
	mov	Temp8, Throttle_Gain_BD_Rev_M

	jb	Flags3.PGM_BIDIR_REV, ($+5)
	cpl	Flags2.RCP_DIR_REV

	clr	C
	mov	A, Temp3
	rlc	A
	mov	Temp3, A
	mov	A, Temp4
	rlc	A
	mov	Temp4, A
	mov	C, Bit_Access_Int.0
	jnc	int0_int_bidir_do_deadband

	mov	A, Temp3
	cpl	A
	add	A, #1
	mov	Temp3, A
	mov	A, Temp4
	cpl	A
	addc	A, #0
	mov	Temp4, A
int0_int_bidir_do_deadband:
clr	C
mov	A, Temp3
IF MCU_48MHZ == 0
subb	A, #40
ELSE
subb	A, #80
ENDIF
mov	Temp3, A
mov	A, Temp4
subb	A, #0
mov	Temp4, A
jnc	int0_int_do_throttle_gain
mov	Temp1, #0
mov	Temp3, #0
mov	Temp4, #0
ljmp	int0_int_do_throttle_gain
int0_int_not_bidir:
mov	C, Bit_Access_Int.0
jnc	int0_int_do_throttle_gain
int0_int_unidir_neg:
mov	Temp1, #0
mov	Temp3, #0
mov	Temp4, #0
ajmp	int0_int_pulse_ready
int0_int_do_throttle_gain:
mov	A, Flags1
anl	A, #((1 SHL STARTUP_PHASE)+(1 SHL INITIAL_RUN_PHASE))
jz	int0_int_startup_boosted
jb	Flags1.MOTOR_STARTED, int0_int_startup_boosted
mov	A, Pwm_Limit_Beg
IF MCU_48MHZ >= 1
rlc	A
ENDIF
mov	Temp2, A
mov	A, Temp4
jnz	int0_int_startup_boost_stall
clr	C
mov	A, Temp2
subb	A, Temp3
jc	int0_int_startup_boost_stall
mov	A, Temp2
mov	Temp3, A
int0_int_startup_boost_stall:
mov	A, Stall_Cnt
swap	A
IF MCU_48MHZ >= 1
rlc	A
ENDIF
add	A, Temp3
mov	Temp3, A
mov	A, Temp4
addc	A, #0
mov	Temp4, A
int0_int_startup_boosted:
mov	A, Temp3
mov	B, Temp7
mul	AB
mov	Temp2, A
mov	Temp3, B
mov	A, Temp4
mov	B, Temp7
mul	AB
add	A, Temp3
mov	Temp3, A
xch	A, B
addc	A, #0
mov	Temp4, A
clr	C
mov	A, Temp4
rrc	A
mov	Temp6, A
mov	A, Temp3
rrc	A
mov	Temp1, A
IF MCU_48MHZ >= 1
clr	C
mov	A, Temp6
rrc	A
mov	Temp6, A
mov	A, Temp1
rrc	A
mov	Temp1, A
ENDIF
inc	Temp8
int0_int_gain_loop:
mov	A, Temp8
dec	A
jz	int0_int_gain_rcp_done
clr	C
mov	A, Temp1
rlc	A
mov	Temp1, A
int0_int_gain_rcp_done:
clr	C
mov	A, Temp2
rlc	A
mov	A, Temp3
rlc	A
mov	Temp3, A
mov	A, Temp4
rlc	A
mov	Temp4, A
djnz	Temp8, int0_int_gain_loop
mov	A, Temp4
IF MCU_48MHZ == 0
jnb	ACC.2, int0_int_pulse_ready
ELSE
jnb	ACC.3, int0_int_pulse_ready
ENDIF
mov	Temp1, #0FFh
mov	Temp3, #0FFh
IF MCU_48MHZ == 0
mov	Temp4, #3
ELSE
mov	Temp4, #7
ENDIF
int0_int_pulse_ready:
mov	New_Rcp, Temp1
setb	Flags2.RCP_UPDATED
mov	A, Temp1
jz	($+5)
mov	Rcp_Stop_Cnt, #0
clr	C
mov	A, Pwm_Limit
mov	Temp5, A
subb	A, Pwm_Limit_By_Rpm
jc	($+4)
mov	Temp5, Pwm_Limit_By_Rpm
clr	C
mov	A, Temp5
subb	A, New_Rcp
jnc	int0_int_set_pwm_registers
mov	A, Temp5
IF MCU_48MHZ == 0
mov	B, #4
ELSE
mov	B, #8
ENDIF
mul	AB
mov	Temp3, A
mov	Temp4, B
int0_int_set_pwm_registers:
mov	A, Temp3
cpl	A
mov	Temp1, A
mov	A, Temp4
cpl	A
IF MCU_48MHZ == 0
anl	A, #3
ELSE
anl	A, #7
ENDIF
mov	Temp2, A
IF FETON_DELAY != 0
clr	C
mov	A, Temp1
IF MCU_48MHZ == 0
subb	A, #FETON_DELAY
ELSE
subb	A, #(FETON_DELAY SHL 1)
ENDIF
mov	Temp3, A
mov	A, Temp2
subb	A, #0
mov	Temp4, A
jnc	int0_int_set_pwm_damp_set
mov	Temp3, #0
mov	Temp4, #0
int0_int_set_pwm_damp_set:
ENDIF
mov	Power_Pwm_Reg_L, Temp1
mov	Power_Pwm_Reg_H, Temp2
IF FETON_DELAY != 0
mov	Damp_Pwm_Reg_L, Temp3
mov	Damp_Pwm_Reg_H, Temp4
ENDIF
mov	Rcp_Timeout_Cntd, #10
IF FETON_DELAY != 0
pop	B
pop	ACC
pop	PSW
Clear_COVF_Interrupt
Enable_COVF_Interrupt
orl	EIE1, #10h
reti
ELSE
mov	A, Current_Power_Pwm_Reg_H
IF MCU_48MHZ == 0
jnb	ACC.1, int0_int_set_pca_int_hi_pwm
ELSE
jnb	ACC.2, int0_int_set_pca_int_hi_pwm
ENDIF
pop	B
pop	ACC
pop	PSW
Clear_COVF_Interrupt
Enable_COVF_Interrupt
orl	EIE1, #10h
reti
int0_int_set_pca_int_hi_pwm:
pop	B
pop	ACC
pop	PSW
Clear_CCF_Interrupt
Enable_CCF_Interrupt
orl	EIE1, #10h
reti
ENDIF
int0_int_set_timeout:
mov	Rcp_Timeout_Cntd, #10
int0_int_exit:
pop	B
pop	ACC
pop	PSW
orl	EIE1, #10h
reti
;**** **** **** **** **** **** **** **** **** **** **** **** ****
; Int1 Interrupt
;**** **** **** **** **** **** **** **** **** **** **** **** ****
int1_int:
clr	IE_EX1
setb	TCON_TR1
clr	TMR2CN0_TR2
mov	DShot_Frame_Start_L, TMR2L
mov	DShot_Frame_Start_H, TMR2H
setb	TMR2CN0_TR2
reti
;**** **** **** **** **** **** **** **** **** **** **** **** ****
; PCA0 Interrupt
;**** **** **** **** **** **** **** **** **** **** **** **** ****
pca_int:
clr	IE_EA
push	PSW
push	ACC
setb	PSW.3
IF FETON_DELAY != 0
mov	Temp1, PCA0L
mov	A, Current_Power_Pwm_Reg_H
IF MCU_48MHZ == 0
jnb	ACC.1, pca_int_hi_pwm
ELSE
jnb	ACC.2, pca_int_hi_pwm
ENDIF
mov	A, PCA0H
IF MCU_48MHZ == 0
jb	ACC.1, pca_int_exit
jb	ACC.0, pca_int_exit
ELSE
jb	ACC.2, pca_int_exit
jb	ACC.1, pca_int_exit
ENDIF
ajmp	pca_int_set_pwm
pca_int_hi_pwm:
mov	A, PCA0H
IF MCU_48MHZ == 0
jnb	ACC.1, pca_int_exit
jb	ACC.0, pca_int_exit
ELSE
jnb	ACC.2, pca_int_exit
jb	ACC.1, pca_int_exit
ENDIF
pca_int_set_pwm:
Set_Power_Pwm_Regs
Set_Damp_Pwm_Regs
mov	Current_Power_Pwm_Reg_H, Power_Pwm_Reg_H
Disable_COVF_Interrupt
ELSE
Set_Power_Pwm_Regs
mov	Current_Power_Pwm_Reg_H, Power_Pwm_Reg_H
Disable_COVF_Interrupt
Disable_CCF_Interrupt
ENDIF
setb	IE_EX0
jnb	Flags2.RCP_DSHOT, ($+5)
setb	IE_EX1
anl	EIE1, #0EFh
pca_int_exit:
Clear_COVF_Interrupt
IF FETON_DELAY == 0
Clear_CCF_Interrupt
ENDIF
pop	ACC
pop	PSW
setb	IE_EA
reti