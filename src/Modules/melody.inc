;**** **** **** **** **** **** **** **** **** **** **** **** ****
;
; KingFisher Module: Chime.inc
; 16-Note EEPROM Startup Melody Player & Motor Tone Generator
;
;**** **** **** **** **** **** **** **** **** **** **** **** ****
play_startup_melody:
	clr	IE_EA			; Disable interrupts explicitly
	call wait200ms	
	mov	DPTR, #Eep_Melody
	mov	Temp5, #16		; Max 16 notes
play_melody_loop:
	clr	A
	movc	A, @A+DPTR		; Read pitch divider
	cjne	A, #0FFh, play_melody_note
	ajmp	play_melody_done
play_melody_note:
	mov	Temp3, A
	inc	DPTR
	clr	A
	movc	A, @A+DPTR		; Read duration
	mov	Temp4, A
	inc	DPTR
	mov	A, Temp3
	jz	play_melody_rest	; 0x00 = rest
	push	DPL
	push	DPH
	mov	A, Temp5
	push	ACC
	call	beep
	pop	ACC
	mov	Temp5, A
	pop	DPH
	pop	DPL
	ajmp	play_melody_gap
play_melody_rest:
	call	wait30ms
	djnz	Temp4, play_melody_rest
play_melody_gap:
	call	wait10ms
	djnz	Temp5, play_melody_loop
play_melody_done:
	ret

beep_f1:	; Entry point 1, load beeper frequency 1 settings
	mov	Temp3, #20	; Off wait loop length
	mov	Temp4, #120	; Number of beep pulses
	jmp	beep

beep_f2:	; Entry point 2, load beeper frequency 2 settings
	mov	Temp3, #16
	mov	Temp4, #140
	jmp	beep

beep_f3:	; Entry point 3, load beeper frequency 3 settings
	mov	Temp3, #13
	mov	Temp4, #180
	jmp	beep

beep_f4:	; Entry point 4, load beeper frequency 4 settings
	mov	Temp3, #11
	mov	Temp4, #200
	jmp	beep

beep:	; Beep loop start
	mov	A, Beep_Strength
	djnz	ACC, beep_start
	ret

beep_start:
	mov	Temp2, #2
beep_onoff:
	clr	A
	BcomFET_off		; BcomFET off
	djnz	ACC, $		; Allow some time after comfet is turned off
	BpwmFET_on		; BpwmFET on (in order to charge the driver of the BcomFET)
	djnz	ACC, $		; Let the pwmfet be turned on a while
	BpwmFET_off		; BpwmFET off again
	djnz	ACC, $		; Allow some time after pwmfet is turned off
	BcomFET_on		; BcomFET on
	djnz	ACC, $		; Allow some time after comfet is turned on
	; Turn on pwmfet
	mov	A, Temp2
	jb	ACC.0, beep_apwmfet_on
	ApwmFET_on		; ApwmFET on
beep_apwmfet_on:
	jnb	ACC.0, beep_cpwmfet_on
	CpwmFET_on		; CpwmFET on
beep_cpwmfet_on:
	mov	A, Beep_Strength
	djnz	ACC, $		
	; Turn off pwmfet
	mov	A, Temp2
	jb	ACC.0, beep_apwmfet_off
	ApwmFET_off		; ApwmFET off
beep_apwmfet_off:
	jnb	ACC.0, beep_cpwmfet_off
	CpwmFET_off		; CpwmFET off
beep_cpwmfet_off:
	mov	A, #150		; 25us off
	djnz	ACC, $		
	djnz	Temp2, beep_onoff
	; Copy variable
	mov	A, Temp3
	mov	Temp1, A	
beep_off:		; Fets off loop
	djnz	ACC, $
	djnz	Temp1,	beep_off
	djnz	Temp4,	beep
	BcomFET_off		; BcomFET off
	ret
