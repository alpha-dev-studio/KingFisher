;**** **** **** **** **** **** **** **** **** **** **** **** ****
;
; KingFisher Module: Ipd.inc
; 2-Pass Self-Learning Initial Position Detection (0 RPM)
;
;**** **** **** **** **** **** **** **** **** **** **** **** ****
ipd_startup_detect:
	mov	Temp1, #Ram_IPD_Start_Step
	mov	@Temp1, #0FFh				; Default = stock startup (run1)
	mov	Temp1, #Pgm_IPD_Enable
	mov	A, @Temp1
	jnz	ipd_enabled_ok
	ajmp	ipd_done					; 0 = Disabled in ESC settings -> stock startup
ipd_enabled_ok:
	mov	Temp1, #Ram_IPD_Status
	mov	A, @Temp1
	cjne	A, #0FEh, ipd_check_state
	ajmp	ipd_done					; 0xFE = Calib Failed -> stock startup				
ipd_check_state:
	cjne	A, #1, ipd_start_calib		; Anything other than 0x01 -> calibrate

	; --- Cached Mode (0x01): Validate & Clamp Pulse Width (2..14 us) ---
	mov	Temp1, #Ram_IPD_Pulse_Us
	mov	A, @Temp1
	clr	C
	subb	A, #2
	jc	ipd_start_calib
	mov	A, @Temp1
	clr	C
	subb	A, #15
	jnc	ipd_start_calib

	; --- Whoop-Swap Canary Check: If cached > 6us, test 2us first! ---
	mov	A, @Temp1
	clr	C
	subb	A, #7
	jc	ipd_run_cached				; <= 6us is already safe for tiny whoops

	mov	Temp7, #2					; Fire 2us canary scan
	call	ipd_run_2pass_scan
	clr	C
	mov	A, Temp6
	subb	A, Temp5
	subb	A, #2						; Did 2us already saturate the motor?
	jc	ipd_run_cached				; No -> big motor still attached, safe to run cached!
	ajmp	ipd_motor_swapped			; Yes -> tiny whoop swapped in! Recalibrate from 2us!

ipd_run_cached:
	mov	Temp1, #Ram_IPD_Pulse_Us
	mov	A, @Temp1
	mov	Temp7, A					; Temp7 = active pulse width in us
	call	ipd_run_2pass_scan			; Temp5=Min, Temp6=Max, Temp8=BestIdx, B=Avg

	; Check for >50% motor swap against Ram_IPD_Base_Ticks
	mov	Temp1, #Ram_IPD_Base_Ticks
	mov	A, @Temp1
	clr	C
	rrc	A							; A = 50% of baseline ticks
	mov	Temp2, A
	clr	C
	mov	A, B
	subb	A, Temp2
	jnc	ipd_check_spread			; Current ticks >= 50% of baseline -> valid
	ajmp	ipd_motor_swapped			; Current ticks < 50% -> motor swapped!

ipd_check_spread:
	; Verify 2-pass spread (Max - Min >= 2 ticks)
	clr	C
	mov	A, Temp6
	subb	A, Temp5
	subb	A, #2
	jnc	ipd_apply_step				; Spread >= 2 -> valid!
	ajmp	ipd_start_calib

ipd_motor_swapped:
	mov	Temp1, #Ram_IPD_Status
	mov	@Temp1, #0FFh

ipd_start_calib:
	mov	Temp7, #2					; Start ultra-safe at 2us (whoop-safe)
ipd_calib_loop:
	call	ipd_run_2pass_scan
	clr	C
	mov	A, Temp6
	subb	A, Temp5
	subb	A, #2						; Require >= 2 ticks spread across 2 passes
	jnc	ipd_calib_success

	mov	A, Temp7
	add	A, #2
	mov	Temp7, A
	clr	C
	subb	A, #15						; Hard safety ceiling = 14us max
	jc	ipd_calib_loop

	; Reached 14us ceiling with no valid signal -> Mark 0xFE (Calib Failed) & fallback
	mov	Temp1, #Ram_IPD_Status
	mov	@Temp1, #0FEh
ipd_exit_stock:
	ajmp	ipd_done

ipd_calib_success:
	mov	Temp1, #Ram_IPD_Status
	mov	@Temp1, #1
	mov	Temp1, #Ram_IPD_Pulse_Us
	mov	A, Temp7
	mov	@Temp1, A
	mov	Temp1, #Ram_IPD_Base_Ticks
	mov	A, B
	mov	@Temp1, A

	; --- Calib Success confirmation beep ---
	clr	IE_EA
	mov	Temp3, #11					
	mov	Temp4, #55					
	call	beep
	call	wait30ms
	mov	Temp3, #11
	mov	Temp4, #55					
	call	beep
	setb	IE_EA
ipd_apply_step:
	; Save detected sector (0..5) into Ram_IPD_Start_Step
	mov	Temp1, #Ram_IPD_Start_Step
	mov	A, Temp8
	mov	@Temp1, A
ipd_done:
	call	switch_power_off
	mov	TMR3CN0, #04h				; Re-enable Timer 3 as BLHeli_S expects
	orl	EIE1, #80h					; Re-enable Timer 3 interrupt
	ret

; --- Helper: 2-Pass Averaged 6-Pulse Scan (Cancels Noise & Vbat Common-Mode) ---
ipd_run_2pass_scan:
	mov	Temp1, #Ram_IPD_Ticks_Table
	mov	Temp2, #6
ipd_zero_tbl:
	mov	@Temp1, #0
	inc	Temp1
	djnz	Temp2, ipd_zero_tbl

	mov	Startup_Zc_Timeout_Cntd, #2	; 2 full passes

ipd_pass_loop:
	mov	Power_On_Wait_Cnt_L, #0		; Pair index 0..5

ipd_pair_loop:
	mov	A, Temp7
	clr	C
	rlc	A							; A = ticks at 24MHz (4..28)
	mov	Temp1, A
	clr	C
	clr	A
	subb	A, Temp1
	mov	Temp3, A					; TMR3L reload

	clr	IE_EA
	anl	EIE1, #7Fh					; Disable Timer 3 interrupt
	call	switch_power_off
	mov	A, #30						; ~5us dead-time
	djnz	ACC, $

	mov	A, Power_On_Wait_Cnt_L
	cjne	A, #0, ipd_p1
	Set_Comp_Phase_C
	ApwmFET_on
	BcomFET_on
	ajmp	ipd_fire_timer
ipd_p1:
	cjne	A, #1, ipd_p2
	Set_Comp_Phase_C
	BpwmFET_on
	AcomFET_on
	ajmp	ipd_fire_timer
ipd_p2:
	cjne	A, #2, ipd_p3
	Set_Comp_Phase_B
	ApwmFET_on
	CcomFET_on
	ajmp	ipd_fire_timer
ipd_p3:
	cjne	A, #3, ipd_p4
	Set_Comp_Phase_B
	CpwmFET_on
	AcomFET_on
	ajmp	ipd_fire_timer
ipd_p4:
	cjne	A, #4, ipd_p5
	Set_Comp_Phase_A
	BpwmFET_on
	CcomFET_on
	ajmp	ipd_fire_timer
ipd_p5:
	Set_Comp_Phase_A
	CpwmFET_on
	BcomFET_on

ipd_fire_timer:
	mov	TMR3CN0, #00h
	mov	TMR3L, Temp3
	mov	TMR3H, #0FFh
	mov	TMR3CN0, #04h				; Start Timer 3 hardware cap immediately!

	; ~0.7us blanking wait (filters switching spike without missing fast saturation!)
	mov	A, #4
	djnz	ACC, $

	Read_Comp_Out
	anl	A, #40h
	mov	Bit_Access, A				; Capture ACTIVE 0.5*Vbat comparator baseline!
	mov	Temp2, #0

ipd_poll:
	inc	Temp2
	Read_Comp_Out
	anl	A, #40h
	cjne	A, Bit_Access, ipd_pulse_stop	; Exit immediately when saturation shifts V_star!
	mov	A, TMR3CN0
	jnb	ACC.7, ipd_poll

ipd_pulse_stop:
	call	switch_power_off			; GUARANTEED OFF within <= 14us hardware limit
	mov	TMR3CN0, #00h
	setb	IE_EA

	; Add Temp2 to Ram_IPD_Ticks_Table[Pair_Index]
	mov	A, #Ram_IPD_Ticks_Table
	add	A, Power_On_Wait_Cnt_L
	mov	Temp1, A
	mov	A, @Temp1
	add	A, Temp2
	jnc	ipd_no_ovf
	mov	A, #0FFh
ipd_no_ovf:
	mov	@Temp1, A

	mov	Temp1, #180					; Mandatory >= 360us cooldown
ipd_cool:
	mov	A, #24
	djnz	ACC, $
	djnz	Temp1, ipd_cool

	inc	Power_On_Wait_Cnt_L
	mov	A, Power_On_Wait_Cnt_L
	cjne	A, #6, ipd_next_pair
	ajmp	ipd_pass_done
ipd_next_pair:
	ajmp	ipd_pair_loop

ipd_pass_done:
	dec	Startup_Zc_Timeout_Cntd
	mov	A, Startup_Zc_Timeout_Cntd
	jz	ipd_eval_start
	ljmp	ipd_pass_loop
ipd_eval_start:

	; Evaluate 6-sector sums: find Min (Temp5), Max (Temp6), BestIdx (Temp8), Avg (B)
	mov	Temp5, #0FFh
	mov	Temp6, #0
	mov	Temp8, #0
	mov	Power_On_Wait_Cnt_L, #0
	mov	Power_On_Wait_Cnt_H, #0

ipd_eval_loop:
	mov	A, #Ram_IPD_Ticks_Table
	add	A, Power_On_Wait_Cnt_L
	mov	Temp1, A
	mov	A, @Temp1
	mov	Temp2, A

	add	A, Power_On_Wait_Cnt_H
	mov	Power_On_Wait_Cnt_H, A

	clr	C
	mov	A, Temp2
	subb	A, Temp5
	jnc	ipd_eval_not_min
	mov	A, Temp2
	mov	Temp5, A
	mov	Temp8, Power_On_Wait_Cnt_L
ipd_eval_not_min:
	clr	C
	mov	A, Temp6
	subb	A, Temp2
	jnc	ipd_eval_not_max
	mov	A, Temp2
	mov	Temp6, A
ipd_eval_not_max:
	inc	Power_On_Wait_Cnt_L
	mov	A, Power_On_Wait_Cnt_L
	cjne	A, #6, ipd_eval_loop

	mov	A, Power_On_Wait_Cnt_H
	mov	B, #6
	div	AB
	mov	B, A						; B = Avg_Ticks
	ret
