;**** **** **** **** **** **** **** **** **** **** **** **** ****
;
; KingFisher Module: ThrottleLink.inc
; DShot Command Handler & GCR Telemetry Encoder
;
;**** **** **** **** **** **** **** **** **** **** **** **** ****
GCR_Add_Time MACRO reg
	LOCAL gcr_add_time_set
	mov	B, @reg
	mov	A, DShot_GCR_Pulse_Time_2
	cjne	A, B, gcr_add_time_set
	mov	A, DShot_GCR_Pulse_Time_3
gcr_add_time_set:
	mov	@reg, A
ENDM

imov_gcr MACRO reg, val
	inc	reg
	mov	@reg, val
ENDM

; --- Pre-encode Run-Length GCR Telemetry Pulses into Tlm_Gcr_Buf (Bank 2) ---
bidir_dshot_prep_gcr:
	jb	Flags2.RCP_BIDIR_DSHOT, bidir_prep_go
	ret
bidir_prep_go:
	jb	Flags2.3, bidir_prep_busy	; Skip if t0_int is currently transmitting
	push	PSW
	mov	PSW, #10h					; Private Register Bank 2
	push	ACC
	push	B

	mov	Temp3, #0FFh
	mov	Temp4, #0Fh
	jnb	Flags1.MOTOR_STARTED, bidir_tlm_pack

	; Read Comm_Period4x atomically
	clr	IE_EA
	mov	A, Comm_Period4x_L
	mov	Temp2, Comm_Period4x_H
	setb	IE_EA

	; Convert Comm_Period4x (4 comms in 500ns) to 1us ePeriod: (period * 3) >> 2
	mov	B, #3
	mul	AB
	mov	Temp1, A
	mov	Temp6, B
	mov	A, Temp2
	mov	B, #3
	mul	AB
	add	A, Temp6
	mov	Temp2, A
	clr	C
	rrc	A
	mov	Temp2, A
	mov	A, Temp1
	rrc	A
	mov	Temp1, A
	clr	C
	mov	A, Temp2
	rrc	A
	mov	Temp2, A
	mov	A, Temp1
	rrc	A
	mov	Temp1, A

	mov	Temp5, #0
bidir_tlm_norm:
	mov	A, Temp2
	anl	A, #0FEh
	jz	bidir_tlm_mantissa_ok
	clr	C
	mov	A, Temp2
	rrc	A
	mov	Temp2, A
	mov	A, Temp1
	rrc	A
	mov	Temp1, A
	inc	Temp5
	cjne	Temp5, #7, bidir_tlm_norm
bidir_tlm_mantissa_ok:
	mov	A, Temp1
	mov	Temp3, A
	mov	A, Temp5
	swap	A
	rl	A
	anl	A, #0Eh
	orl	A, Temp2
	mov	Temp4, A

bidir_tlm_pack:
	; Inverted 4-bit XOR checksum
	mov	A, Temp3
	swap	A
	xrl	A, Temp3
	xrl	A, Temp4
	cpl	A

	; Encode 4 nibbles (LSB-first run-length pulse durations) into Tlm_Gcr_Buf
	mov	Temp1, #Tlm_Gcr_Buf
	mov	@Temp1, DShot_GCR_Pulse_Time_1
	call	dshot_gcr_encode

	mov	A, Temp3
	call	dshot_gcr_encode

	mov	A, Temp3
	swap	A
	call	dshot_gcr_encode

	mov	A, Temp4
	call	dshot_gcr_encode

	inc	Temp1
	mov	Tlm_End_Ptr, Temp1			; Save end pointer for t0_int

	pop	B
	pop	ACC
	pop	PSW
bidir_prep_busy:
	ret

dshot_gcr_encode:
	anl	A, #0Fh
	rl	A
	mov	DPTR, #dshot_gcr_jump_table
	jmp	@A+DPTR

dshot_gcr_jump_table:
	ajmp	gcr_enc_0
	ajmp	gcr_enc_1
	ajmp	gcr_enc_2
	ajmp	gcr_enc_3
	ajmp	gcr_enc_4
	ajmp	gcr_enc_5
	ajmp	gcr_enc_6
	ajmp	gcr_enc_7
	ajmp	gcr_enc_8
	ajmp	gcr_enc_9
	ajmp	gcr_enc_A
	ajmp	gcr_enc_B
	ajmp	gcr_enc_C
	ajmp	gcr_enc_D
	ajmp	gcr_enc_E
	ajmp	gcr_enc_F

gcr_enc_0:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_3
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_1:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_2:
	GCR_Add_Time Temp1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_3
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_3:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_3
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_4:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_5:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_6:
	GCR_Add_Time Temp1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_7:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_8:
	GCR_Add_Time Temp1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_9:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_3
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	ret
gcr_enc_A:
	GCR_Add_Time Temp1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	ret
gcr_enc_B:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	ret
gcr_enc_C:
	GCR_Add_Time Temp1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	ret
gcr_enc_D:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	ret
gcr_enc_E:
	GCR_Add_Time Temp1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	ret
gcr_enc_F:
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_1
	imov_gcr Temp1, DShot_GCR_Pulse_Time_2
	ret

; --- DShot Command Processor ---
check_dshot_cmd:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #1
	jnz 	dshot_beep_2
	clr 	IE_EA
	call	switch_power_off
	mov	Temp1, #Pgm_Beacon_Strength
	mov	Beep_Strength, @Temp1
	call beep_f1
	mov	Temp1, #Pgm_Beep_Strength
	mov	Beep_Strength, @Temp1
	setb	IE_EA	
	call wait100ms	
	jmp 	clear_dshot_cmd

dshot_beep_2:	
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #2
	jnz 	dshot_beep_3
	clr 	IE_EA
	call	switch_power_off
	mov	Temp1, #Pgm_Beacon_Strength
	mov	Beep_Strength, @Temp1
	call beep_f2
	mov	Temp1, #Pgm_Beep_Strength
	mov	Beep_Strength, @Temp1
	setb	IE_EA	
	call wait100ms	
	jmp 	clear_dshot_cmd

dshot_beep_3:		
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #3
	jnz 	dshot_beep_4
	clr 	IE_EA
	call	switch_power_off
	mov	Temp1, #Pgm_Beacon_Strength
	mov	Beep_Strength, @Temp1
	call beep_f3
	mov	Temp1, #Pgm_Beep_Strength
	mov	Beep_Strength, @Temp1
	setb	IE_EA	
	call wait100ms	
	jmp 	clear_dshot_cmd

dshot_beep_4:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #4
	jnz 	dshot_beep_5
	clr 	IE_EA
	call	switch_power_off
	mov	Temp1, #Pgm_Beacon_Strength
	mov	Beep_Strength, @Temp1
	call beep_f4
	mov	Temp1, #Pgm_Beep_Strength
	mov	Beep_Strength, @Temp1
	setb	IE_EA	
	call wait100ms		
	jmp 	clear_dshot_cmd

dshot_beep_5:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #5
	jnz 	dshot_direction_1
	clr 	IE_EA
	call	switch_power_off
	mov	Temp1, #Pgm_Beacon_Strength
	mov	Beep_Strength, @Temp1
	call beep_f4
	mov	Temp1, #Pgm_Beep_Strength
	mov	Beep_Strength, @Temp1
	setb	IE_EA	
	call wait100ms	
	jmp 	clear_dshot_cmd

dshot_direction_1:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #7
	jnz 	dshot_direction_2
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jnc 	($+4)
	ljmp wait_for_power_on_not_missing
	mov	A, #1
	jnb	Flags3.PGM_BIDIR, ($+5)
	mov	A, #3
	mov	Temp1, #Pgm_Direction
	mov	@Temp1, A
	clr 	Flags3.PGM_DIR_REV
	clr 	Flags3.PGM_BIDIR_REV
	jmp 	clear_dshot_cmd

dshot_direction_2:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #8
	jnz 	dshot_direction_bidir_off
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jnc 	($+4)
	ljmp wait_for_power_on_not_missing
	mov	A, #2
	jnb	Flags3.PGM_BIDIR, ($+5)
	mov	A, #4
	mov	Temp1, #Pgm_Direction
	mov	@Temp1, A
	setb Flags3.PGM_DIR_REV
	setb Flags3.PGM_BIDIR_REV
	jmp 	clear_dshot_cmd

dshot_direction_bidir_off:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #9
	jnz 	dshot_direction_bidir_on
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jnc 	($+4)
	ljmp wait_for_power_on_not_missing
	jnb	Flags3.PGM_BIDIR, dshot_direction_bidir_on
	clr	C
	mov	Temp1, #Pgm_Direction
	mov	A, @Temp1
	subb	A, #2
	mov	@Temp1, A
	clr 	Flags3.PGM_BIDIR
	jmp 	clear_dshot_cmd

dshot_direction_bidir_on:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #10
	jnz 	dshot_direction_normal
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jnc 	($+4)
	ljmp wait_for_power_on_not_missing
	jb	Flags3.PGM_BIDIR, dshot_direction_normal
	mov	Temp1, #Pgm_Direction
	mov	A, @Temp1
	add	A, #2
	mov	@Temp1, A
	setb	Flags3.PGM_BIDIR
	jmp 	clear_dshot_cmd

dshot_direction_normal: 
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #20
	jnz 	dshot_direction_reverse
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jnc 	($+4)
	ljmp wait_for_power_on_not_missing
	clr	IE_EA
	mov	DPTR, #Eep_Pgm_Direction
	mov	A, #0
	movc	A, @A+DPTR
	setb	IE_EA
	mov	Temp1, #Pgm_Direction
	mov	@Temp1, A
	rrc	A
	clr 	Flags3.PGM_DIR_REV
	clr 	Flags3.PGM_BIDIR_REV
	jc	($+4)
	setb	Flags3.PGM_DIR_REV
	jc	($+4)
	setb	Flags3.PGM_BIDIR_REV
	jmp 	clear_dshot_cmd

dshot_direction_reverse:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #21
	jnz 	dshot_save_settings
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jc 	dont_clear_dshot_cmd
	clr	IE_EA
	mov	DPTR, #Eep_Pgm_Direction
	mov	A, #0
	movc	A, @A+DPTR
	setb	IE_EA
	mov	Temp1, A
	cjne	Temp1, #1, ($+5)
	mov	A, #2
	cjne	Temp1, #2, ($+5)
	mov	A, #1
	cjne	Temp1, #3, ($+5)
	mov	A, #4
	cjne	Temp1, #4, ($+5)
	mov	A, #3
	mov	Temp1, #Pgm_Direction
	mov	@Temp1, A
	rrc	A
	clr 	Flags3.PGM_DIR_REV
	clr 	Flags3.PGM_BIDIR_REV
	jc	($+4)
	setb	Flags3.PGM_DIR_REV
	jc	($+4)
	setb	Flags3.PGM_BIDIR_REV
	jmp 	clear_dshot_cmd

dshot_save_settings:
	clr	C
	mov 	A, Dshot_Cmd
	subb A, #12
	jnz 	clear_dshot_cmd
	mov	Flash_Key_1, #0A5h
	mov	Flash_Key_2, #0F1h
	clr 	C
	mov 	A, Dshot_Cmd_Cnt
	subb A, #6
	jc 	dont_clear_dshot_cmd
	call erase_and_store_all_in_eeprom
	setb	IE_EA
	
clear_dshot_cmd:
	mov 	Dshot_Cmd, #0
	mov 	Dshot_Cmd_Cnt, #0

dont_clear_dshot_cmd:
	mov	Flash_Key_1, #0
	mov	Flash_Key_2, #0
	jmp 	wait_for_power_on_not_missing
