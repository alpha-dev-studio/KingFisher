$NOMOD51
;**** **** **** **** ****
;
; KingFisher ESC Firmware (EFM8BB10 / EFM8BB21)
; Forked from BLHeli_S (Copyright 2011, 2012 Steffen Skaug)
; Distributed under the GNU General Public License v3.0
;
;**** **** **** **** ****

; List of enumerated supported ESC layouts (A..Z)
A_			EQU 1
B_			EQU 2
C_			EQU 3
D_			EQU 4
E_			EQU 5
F_			EQU 6
G_			EQU 7
H_			EQU 8
I_			EQU 9
J_			EQU 10
K_			EQU 11
L_			EQU 12
M_			EQU 13
N_			EQU 14
O_			EQU 15
P_			EQU 16
Q_			EQU 17
R_			EQU 18
S_			EQU 19
T_			EQU 20
U_			EQU 21
V_			EQU 22
W_			EQU 23
X_			EQU 24
Y_			EQU 25
Z_			EQU 26

; Layout includes (resolved via INCDIR)
IF ESCNO == A_
$include (A.inc)
ENDIF
IF ESCNO == B_
$include (B.inc)
ENDIF
IF ESCNO == C_
$include (C.inc)
ENDIF
IF ESCNO == D_
$include (D.inc)
ENDIF
IF ESCNO == E_
$include (E.inc)
ENDIF
IF ESCNO == F_
$include (F.inc)
ENDIF
IF ESCNO == G_
$include (G.inc)
ENDIF
IF ESCNO == H_
$include (H.inc)
ENDIF
IF ESCNO == I_
$include (I.inc)
ENDIF
IF ESCNO == J_
$include (J.inc)
ENDIF
IF ESCNO == K_
$include (K.inc)
ENDIF
IF ESCNO == L_
$include (L.inc)
ENDIF
IF ESCNO == M_
$include (M.inc)
ENDIF
IF ESCNO == N_
$include (N.inc)
ENDIF
IF ESCNO == O_
$include (O.inc)
ENDIF
IF ESCNO == P_
$include (P.inc)
ENDIF
IF ESCNO == Q_
$include (Q.inc)
ENDIF
IF ESCNO == R_
$include (R.inc)
ENDIF
IF ESCNO == S_
$include (S.inc)
ENDIF
IF ESCNO == T_
$include (T.inc)
ENDIF
IF ESCNO == U_
$include (U.inc)
ENDIF
IF ESCNO == V_
$include (V.inc)
ENDIF
IF ESCNO == W_
$include (W.inc)
ENDIF
IF ESCNO == Z_
$include (Z.inc)
ENDIF

;**** **** **** **** ****
; Programming defaults
;**** **** **** **** ****
DEFAULT_PGM_STARTUP_PWR 			EQU 9
DEFAULT_PGM_COMM_TIMING				EQU 3
DEFAULT_PGM_DEMAG_COMP 				EQU 2
DEFAULT_PGM_DIRECTION				EQU 1
DEFAULT_PGM_BEEP_STRENGTH			EQU 40
DEFAULT_PGM_BEACON_STRENGTH			EQU 80
DEFAULT_PGM_BEACON_DELAY			EQU 4
DEFAULT_PGM_ENABLE_TX_PROGRAM 		EQU 1
DEFAULT_PGM_MIN_THROTTLE			EQU 37
DEFAULT_PGM_MAX_THROTTLE			EQU 208
DEFAULT_PGM_CENTER_THROTTLE			EQU 122
DEFAULT_PGM_ENABLE_TEMP_PROT	 	EQU 7
DEFAULT_PGM_ENABLE_POWER_PROT 		EQU 1
DEFAULT_PGM_BRAKE_ON_STOP	 		EQU 0
DEFAULT_PGM_LED_CONTROL	 			EQU 0
DEFAULT_PGM_IPD_ENABLE				EQU 0

;**** **** **** **** ****
; Temporary register definitions
;**** **** **** **** ****
Temp1		EQU	R0
Temp2		EQU	R1
Temp3		EQU	R2
Temp4		EQU	R3
Temp5		EQU	R4
Temp6		EQU	R5
Temp7		EQU	R6
Temp8		EQU	R7

;**** **** **** **** ****
; Bit-addressable RAM (0x20..0x2F)
;**** **** **** **** ****
DSEG AT 20h
Bit_Access:				DS	1
Bit_Access_Int:			DS	1
Rcp_Outside_Range_Cnt:	DS	1
Rcp_Timeout_Cntd:		DS	1

Flags0:					DS	1
T3_PENDING				EQU 0
DEMAG_DETECTED			EQU 1
COMP_TIMED_OUT			EQU 2

Flags1:					DS	1
STARTUP_PHASE			EQU 0
INITIAL_RUN_PHASE		EQU	1
MOTOR_STARTED			EQU 2
DIR_CHANGE_BRAKE		EQU 3
HIGH_RPM				EQU 4

Flags2:					DS	1
RCP_UPDATED				EQU 0
RCP_ONESHOT125			EQU 1
RCP_ONESHOT42			EQU 2
RCP_MULTISHOT			EQU 3
RCP_DSHOT				EQU 4
RCP_DIR_REV				EQU 5
RCP_FULL_RANGE			EQU 6
RCP_BIDIR_DSHOT			EQU 7

Flags3:					DS	1
PGM_DIR_REV				EQU 0
PGM_BIDIR_REV			EQU 1
PGM_BIDIR				EQU 2

;**** **** **** **** ****
; Direct RAM (0x30..0x7F)
;**** **** **** **** ****
DSEG AT 30h
Initial_Arm:			DS	1
Min_Throttle_L:			DS	1
Min_Throttle_H:			DS	1
Center_Throttle_L:		DS	1
Center_Throttle_H:		DS	1
Max_Throttle_L:			DS	1
Max_Throttle_H:			DS	1
Power_On_Wait_Cnt_L: 	DS	1
Power_On_Wait_Cnt_H: 	DS	1
Startup_Cnt:			DS	1
Startup_Zc_Timeout_Cntd:DS	1
Initial_Run_Rot_Cntd:	DS	1
Stall_Cnt:				DS	1
Demag_Detected_Metric:	DS	1
Demag_Pwr_Off_Thresh:	DS	1
Low_Rpm_Pwr_Slope:		DS	1
Timer0_X:				DS	1
Timer2_X:				DS	1
Prev_Comm_L:			DS	1
Prev_Comm_H:			DS	1
Prev_Comm_X:			DS	1
Prev_Prev_Comm_L:		DS	1
Prev_Prev_Comm_H:		DS	1
Comm_Period4x_L:		DS	1
Comm_Period4x_H:		DS	1
Comparator_Read_Cnt: 	DS	1
Wt_Adv_Start_L:			DS	1
Wt_Adv_Start_H:			DS	1
Wt_Zc_Scan_Start_L:		DS	1
Wt_Zc_Scan_Start_H:		DS	1
Wt_Zc_Tout_Start_L:		DS	1
Wt_Zc_Tout_Start_H:		DS	1
Wt_Comm_Start_L:		DS	1
Wt_Comm_Start_H:		DS	1
Dshot_Cmd:				DS	1
Dshot_Cmd_Cnt:			DS  1
New_Rcp:				DS	1
Rcp_Stop_Cnt:			DS	1
Power_Pwm_Reg_L:		DS	1
Power_Pwm_Reg_H:		DS	1
Damp_Pwm_Reg_L:			DS	1
Damp_Pwm_Reg_H:			DS	1
Current_Power_Pwm_Reg_H:DS	1
Pwm_Limit:				DS	1
Pwm_Limit_By_Rpm:		DS	1
Pwm_Limit_Beg:			DS	1
Adc_Conversion_Cnt:		DS	1
Current_Average_Temp:	DS	1
Throttle_Gain:			DS	1
Throttle_Gain_M:		DS	1
Throttle_Gain_BD_Rev:	DS	1
Throttle_Gain_BD_Rev_M:	DS	1
Beep_Strength:			DS	1
Skip_T2_Int:			DS	1
Clock_Set_At_48MHz:		DS	1
Flash_Key_1:			DS	1
Flash_Key_2:			DS	1
Temp_Prot_Limit:		DS	1
DShot_Pwm_Thr:			DS	1
DShot_Timer_Preset:		DS	1
DShot_Frame_Start_L:	DS	1
DShot_Frame_Start_H:	DS	1
DShot_Frame_Length_Thr:	DS	1
DShot_GCR_Pulse_Time_1:		DS	1
DShot_GCR_Pulse_Time_2:		DS	1
DShot_GCR_Pulse_Time_3:		DS	1
DShot_GCR_Start_Delay:		DS	1
DShot_Save_CKCON0:			DS	1
Tlm_End_Ptr:				DS	1
;**** **** **** **** ****
; Indirect RAM (0x80..0xFE)
;**** **** **** **** ****
ISEG AT 080h					
_Pgm_Gov_P_Gain:		DS	1
_Pgm_Gov_I_Gain:		DS	1
_Pgm_Gov_Mode:			DS	1
_Pgm_Low_Voltage_Lim:	DS	1
_Pgm_Motor_Gain:		DS	1
_Pgm_Motor_Idle:		DS	1
Pgm_Startup_Pwr:		DS	1
_Pgm_Pwm_Freq:			DS	1
Pgm_Direction:			DS	1
Pgm_Input_Pol:			DS	1
Initialized_L_Dummy:	DS	1
Initialized_H_Dummy:	DS	1
Pgm_Enable_TX_Program:	DS 	1
_Pgm_Main_Rearm_Start:	DS 	1
_Pgm_Gov_Setup_Target:	DS 	1
_Pgm_Startup_Rpm:		DS	1
_Pgm_Startup_Accel:		DS	1
_Pgm_Volt_Comp:			DS	1
Pgm_Comm_Timing:		DS	1
_Pgm_Damping_Force:		DS	1
_Pgm_Gov_Range:			DS	1
_Pgm_Startup_Method:	DS	1
Pgm_Min_Throttle:		DS	1
Pgm_Max_Throttle:		DS	1
Pgm_Beep_Strength:		DS	1
Pgm_Beacon_Strength:	DS	1
Pgm_Beacon_Delay:		DS	1
_Pgm_Throttle_Rate:		DS	1
Pgm_Demag_Comp:			DS	1
_Pgm_BEC_Voltage_High:	DS	1
Pgm_Center_Throttle:	DS	1
_Pgm_Main_Spoolup_Time:	DS	1
Pgm_Enable_Temp_Prot:	DS	1
Pgm_Enable_Power_Prot:	DS	1
_Pgm_Enable_Pwm_Input:	DS	1
_Pgm_Pwm_Dither:		DS	1
Pgm_Brake_On_Stop:		DS	1
Pgm_LED_Control:		DS	1
Pgm_IPD_Enable:			DS	1
Pgm_Startup_Pwr_Decoded:DS	1

ISEG AT 0A9h
Temp_Storage:			DS	83		; 48 tag bytes + 32 melody bytes + 3 IPD bytes
Ram_IPD_Status:			DS	1
Ram_IPD_Pulse_Us:		DS	1
Ram_IPD_Base_Ticks:		DS	1
Ram_IPD_Start_Step:		DS	1
Ram_IPD_Ticks_Table		EQU	Temp_Storage
Tlm_Gcr_Buf					EQU	Temp_Storage

;**** **** **** **** ****
; EEPROM Flash Layout (0x1A00..0x1A92)
;**** **** **** **** ****
CSEG AT 1A00h
EEPROM_FW_MAIN_REVISION	EQU	1
EEPROM_FW_SUB_REVISION	EQU	0
EEPROM_LAYOUT_REVISION	EQU	35

Eep_FW_Main_Revision:	DB	EEPROM_FW_MAIN_REVISION
Eep_FW_Sub_Revision:	DB	EEPROM_FW_SUB_REVISION
Eep_Layout_Revision:	DB	EEPROM_LAYOUT_REVISION

_Eep_Pgm_Gov_P_Gain:	DB	0FFh
_Eep_Pgm_Gov_I_Gain:	DB	0FFh
_Eep_Pgm_Gov_Mode:		DB	0FFh
_Eep_Pgm_Low_Voltage_Lim:DB	0FFh
_Eep_Pgm_Motor_Gain:	DB	0FFh
_Eep_Pgm_Motor_Idle:	DB	0FFh
Eep_Pgm_Startup_Pwr:	DB	DEFAULT_PGM_STARTUP_PWR
_Eep_Pgm_Pwm_Freq:		DB	0FFh
Eep_Pgm_Direction:		DB	DEFAULT_PGM_DIRECTION
_Eep_Pgm_Input_Pol:		DB	0FFh
Eep_Initialized_L:		DB	055h
Eep_Initialized_H:		DB	0AAh
Eep_Enable_TX_Program:	DB	DEFAULT_PGM_ENABLE_TX_PROGRAM
_Eep_Main_Rearm_Start:	DB	0FFh
_Eep_Pgm_Gov_Setup_Target:DB	0FFh
_Eep_Pgm_Startup_Rpm:	DB	0FFh
_Eep_Pgm_Startup_Accel:	DB	0FFh
_Eep_Pgm_Volt_Comp:		DB	0FFh
Eep_Pgm_Comm_Timing:	DB	DEFAULT_PGM_COMM_TIMING
_Eep_Pgm_Damping_Force:	DB	0FFh
_Eep_Pgm_Gov_Range:		DB	0FFh
_Eep_Pgm_Startup_Method:DB	0FFh
Eep_Pgm_Min_Throttle:	DB	DEFAULT_PGM_MIN_THROTTLE
Eep_Pgm_Max_Throttle:	DB	DEFAULT_PGM_MAX_THROTTLE
Eep_Pgm_Beep_Strength:	DB	DEFAULT_PGM_BEEP_STRENGTH
Eep_Pgm_Beacon_Strength:DB	DEFAULT_PGM_BEACON_STRENGTH
Eep_Pgm_Beacon_Delay:	DB	DEFAULT_PGM_BEACON_DELAY
_Eep_Pgm_Throttle_Rate:	DB	0FFh
Eep_Pgm_Demag_Comp:		DB	DEFAULT_PGM_DEMAG_COMP
_Eep_Pgm_BEC_Voltage_High:DB	0FFh
Eep_Pgm_Center_Throttle:DB	DEFAULT_PGM_CENTER_THROTTLE
_Eep_Pgm_Main_Spoolup_Time:DB	0FFh
Eep_Pgm_Temp_Prot_Enable:DB	DEFAULT_PGM_ENABLE_TEMP_PROT
Eep_Pgm_Enable_Power_Prot:DB	DEFAULT_PGM_ENABLE_POWER_PROT
_Eep_Pgm_Enable_Pwm_Input:DB	0FFh
_Eep_Pgm_Pwm_Dither:	DB	0FFh
Eep_Pgm_Brake_On_Stop:	DB	DEFAULT_PGM_BRAKE_ON_STOP
Eep_Pgm_LED_Control:	DB	DEFAULT_PGM_LED_CONTROL
Eep_Pgm_IPD_Enable:		DB	DEFAULT_PGM_IPD_ENABLE

Eep_Dummy:				DB	0FFh

CSEG AT 1A60h
Eep_Name:				DB	"KingFisher      "
Eep_Melody:				DB	20, 120, 16, 140, 13, 180
						DB	0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh
						DB	0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh
						DB	0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh, 0FFh
						DB	0FFh, 0FFh
Eep_IPD_Status:			DB	0FFh
Eep_IPD_Pulse_Us:		DB	0FFh
Eep_IPD_Base_Ticks:		DB	0FFh

;**** **** **** **** ****
; Interrupt Vector Table & Core Modules
;**** **** **** **** ****
Interrupt_Table_Definition
CSEG AT 80h

STARTUP_POWER_TABLE:  	DB 	04h, 06h, 08h, 0Ch, 10h, 18h, 20h, 30h, 40h, 60h, 80h, 0A0h, 0C0h

$include (Interrupts.inc)
$include (GateDrive.inc)
$include (BemfSync.inc)
$include (Melody.inc)
$include (Ipd.inc)
$include (ThrottleLink.inc)

;**** **** **** **** ****
; Utility & Configuration Helpers
;**** **** **** **** ****
wait1ms:	
	mov	Temp2, #1
	jmp	waitxms_o
wait3ms:	
	mov	Temp2, #3
	jmp	waitxms_o
wait10ms:	
	mov	Temp2, #10
	jmp	waitxms_o
wait30ms:	
	mov	Temp2, #30
	jmp	waitxms_o
wait100ms:	
	mov	Temp2, #100
	jmp	waitxms_o
wait200ms:	
	mov	Temp2, #200
	jmp	waitxms_o
waitxms_o:
	mov	Temp1, #23
waitxms_m:
	clr	A
 	djnz	ACC, $
	djnz	Temp1, waitxms_m
	djnz	Temp2, waitxms_o
	ret

set_pwm_limit_low_rpm:
	mov	Temp1, #0FFh
	jb	Flags1.STARTUP_PHASE, set_pwm_limit_low_rpm_exit
	mov	Temp2, #Pgm_Enable_Power_Prot
	mov	A, @Temp2
	jz	set_pwm_limit_low_rpm_exit
	mov	A, Comm_Period4x_H
	jz	set_pwm_limit_low_rpm_exit
	mov	A, #255
	mov	B, Comm_Period4x_H
	div	AB
	mov	B, Low_Rpm_Pwr_Slope
	jnb	Flags1.INITIAL_RUN_PHASE, ($+6)
	mov	B, #5
	mul	AB
	mov	Temp1, A
	xch	A, B
	jz	($+4)
	mov	Temp1, #0FFh
	clr	C
	mov	A, Temp1
	subb	A, Pwm_Limit_Beg
	jnc	set_pwm_limit_low_rpm_exit
	mov	Temp1, Pwm_Limit_Beg
set_pwm_limit_low_rpm_exit:
	mov	Pwm_Limit_By_Rpm, Temp1
	ret

set_pwm_limit_high_rpm:
IF MCU_48MHZ >= 1
	clr	C
	mov	A, Comm_Period4x_L
	subb	A, #0A0h
	mov	A, Comm_Period4x_H
	subb	A, #00h
ELSE
	clr	C
	mov	A, Comm_Period4x_L
	subb	A, #0E4h
	mov	A, Comm_Period4x_H
	subb	A, #00h
ENDIF
	mov	A, Pwm_Limit_By_Rpm
	jnc	set_pwm_limit_high_rpm_inc_limit
	dec	A
	ajmp	set_pwm_limit_high_rpm_store

set_pwm_limit_high_rpm_inc_limit:
inc	A
set_pwm_limit_high_rpm_store:
jz	($+4)
mov	Pwm_Limit_By_Rpm, A
ret
start_adc_conversion:
Start_Adc
ret
check_temp_voltage_and_limit_power:
inc	Adc_Conversion_Cnt
clr	C
mov	A, Adc_Conversion_Cnt
subb	A, #8
jc	check_voltage_start
jnb	ADC0CN0_ADINT, check_temp_voltage_and_limit_power
Read_Adc_Result
Stop_Adc
mov	Adc_Conversion_Cnt, #0
mov	A, Temp2
mov	Temp3, A
mov	Temp2, #Pgm_Enable_Temp_Prot
mov	A, @Temp2
jz	temp_check_exit
mov	A, Temp3
jnz	temp_average_inc_dec
mov	A, Current_Average_Temp
jz	temp_average_updated
jmp	temp_average_dec
temp_average_inc_dec:
clr	C
mov	A, Temp1
subb	A, Current_Average_Temp
jz	temp_average_updated_load_acc
mov	A, Current_Average_Temp
jnc	temp_average_inc
jz	temp_average_updated
temp_average_dec:
dec	A
jmp	temp_average_updated
temp_average_inc:
inc	A
jz	temp_average_dec
jmp	temp_average_updated
temp_average_updated_load_acc:
mov	A, Current_Average_Temp
temp_average_updated:
mov	Current_Average_Temp, A
clr	C
subb	A, Temp_Prot_Limit
jc	temp_check_exit
mov  Pwm_Limit, #192
clr	C
subb	A, #(TEMP_LIMIT_STEP/2)
jc	temp_check_exit
mov  Pwm_Limit, #128
clr	C
subb	A, #(TEMP_LIMIT_STEP/2)
jc	temp_check_exit
mov  Pwm_Limit, #64
clr	C
subb	A, #(TEMP_LIMIT_STEP/2)
jc	temp_check_exit
mov  Pwm_Limit, #0
temp_check_exit:
ret
check_voltage_start:
mov  A, Pwm_Limit
add	A, #16			
jnc	($+4)
mov	A, #255
mov	Pwm_Limit, A
ret
set_startup_pwm:	
mov	A, #50
mov	Temp2, #Pgm_Startup_Pwr_Decoded
mov	B, @Temp2
mul	AB
xch	A, B
mov	C, B.7
rlc	A
mov	Pwm_Limit_Beg, A
ret
set_default_parameters:
mov	Temp1, #_Pgm_Gov_P_Gain
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh	
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_STARTUP_PWR
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_DIRECTION
mov	Temp1, #Pgm_Enable_TX_Program
mov	@Temp1, #DEFAULT_PGM_ENABLE_TX_PROGRAM
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_COMM_TIMING
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_MIN_THROTTLE
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_MAX_THROTTLE
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_BEEP_STRENGTH
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_BEACON_STRENGTH
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_BEACON_DELAY
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_DEMAG_COMP
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_CENTER_THROTTLE
inc	Temp1
mov	@Temp1, #0FFh	
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_ENABLE_TEMP_PROT
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_ENABLE_POWER_PROT
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #0FFh
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_BRAKE_ON_STOP
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_LED_CONTROL
inc	Temp1
mov	@Temp1, #DEFAULT_PGM_IPD_ENABLE
ret
scale_throttle_cal:
mov	Temp3, A
mov	B, #0Ch
mul	AB
mov	Temp4, B
mov	A, Temp3
clr	C
rlc	A
mov	Temp1, A
mov	A, #1
rlc	A
mov	Temp2, A
mov	A, Temp1
clr	C
rlc	A
mov	Temp1, A
mov	A, Temp2
rlc	A
mov	Temp2, A
mov	A, Temp1
clr	C
add	A, Temp4
mov	Temp1, A
mov	A, Temp2
addc	A, #0
mov	Temp2, A
IF MCU_48MHZ >= 1
mov	A, Temp1
clr	C
rlc	A
mov	Temp1, A
mov	A, Temp2
rlc	A
mov	Temp2, A
ENDIF
ret
decode_settings:
mov	Temp1, #Pgm_Direction	
mov	A, @Temp1				
clr	C
subb	A, #3
setb	Flags3.PGM_BIDIR
jnc	($+4)
clr	Flags3.PGM_BIDIR
clr	Flags3.PGM_DIR_REV
mov	A, @Temp1				
jnb	ACC.1, ($+5)
setb	Flags3.PGM_DIR_REV
mov	C, Flags3.PGM_DIR_REV
mov	Flags3.PGM_BIDIR_REV, C
mov	Temp1, #Pgm_Startup_Pwr		
mov	A, @Temp1				
dec	A	
mov	DPTR, #STARTUP_POWER_TABLE
movc A, @A+DPTR	
mov	Temp1, #Pgm_Startup_Pwr_Decoded
mov	@Temp1, A	
mov	Temp1, #Pgm_Startup_Pwr
mov	A, @Temp1
mov	Low_Rpm_Pwr_Slope, A
clr	C
subb	A, #2
jnc	($+5)
mov	Low_Rpm_Pwr_Slope, #2
mov	Temp1, #Pgm_Demag_Comp		
mov	A, @Temp1				
mov	Demag_Pwr_Off_Thresh, #255
cjne	A, #2, decode_demag_high
mov	Demag_Pwr_Off_Thresh, #160
decode_demag_high:
cjne	A, #3, decode_demag_done
mov	Demag_Pwr_Off_Thresh, #130
decode_demag_done:
mov	Temp1, #Pgm_Enable_Temp_Prot
mov	A, @Temp1
mov	Temp1, A
jz	decode_temp_done
mov	A, #(TEMP_LIMIT-TEMP_LIMIT_STEP)
decode_temp_step:
add	A, #TEMP_LIMIT_STEP
djnz	Temp1, decode_temp_step
decode_temp_done:
mov	Temp_Prot_Limit, A
mov	Temp1, #Pgm_Min_Throttle
mov	A, @Temp1
call	scale_throttle_cal
mov	Min_Throttle_L, Temp1
mov	Min_Throttle_H, Temp2
mov	Temp1, #Pgm_Center_Throttle
mov	A, @Temp1
call	scale_throttle_cal
mov	Center_Throttle_L, Temp1
mov	Center_Throttle_H, Temp2
mov	Temp1, #Pgm_Max_Throttle
mov	A, @Temp1
call	scale_throttle_cal
mov	Max_Throttle_L, Temp1
mov	Max_Throttle_H, Temp2
call	switch_power_off
ret
find_throttle_gains:
jnb	Flags2.RCP_FULL_RANGE, find_throttle_gains_normal
mov	Temp3, #0
mov	Temp4, #0
mov	Temp5, #255
mov	Temp6, #0
mov	Temp7, #0
call	find_throttle_gain
mov	Throttle_Gain_M, Temp4
mov	Throttle_Gain, Temp3
ret
find_throttle_gains_normal:
jnb	Flags3.PGM_BIDIR, find_throttle_gains_bidir_done
mov	Temp1, #Pgm_Min_Throttle
mov	A, @Temp1
mov	Temp3, A
mov	Temp4, #0
mov	Temp1, #Pgm_Center_Throttle
mov	A, @Temp1
mov	Temp5, A
mov	Temp6, #0
clr	C
mov	A, Temp3
rlc	A
mov	Temp3, A
mov	A, Temp4
rlc	A
mov	Temp4, A
clr	C
mov	A, Temp5
rlc	A
mov	Temp5, A
mov	A, Temp6
rlc	A
mov	Temp6, A
mov	Temp7, #10
call	find_throttle_gain
mov	Throttle_Gain_BD_Rev_M, Temp4
mov	Throttle_Gain_BD_Rev, Temp3
find_throttle_gains_bidir_done:
mov	Temp1, #Pgm_Min_Throttle
jnb	Flags3.PGM_BIDIR, ($+5)
mov	Temp1, #Pgm_Center_Throttle
mov	A, @Temp1
mov	Temp3, A
mov	Temp4, #0
mov	Temp1, #Pgm_Max_Throttle
mov	A, @Temp1
mov	Temp5, A
mov	Temp6, #0
mov	Temp7, #0
jnb	Flags3.PGM_BIDIR, find_throttle_gain_fwd
clr	C
mov	A, Temp3
rlc	A
mov	Temp3, A
mov	A, Temp4
rlc	A
mov	Temp4, A
clr	C
mov	A, Temp5
rlc	A
mov	Temp5, A
mov	A, Temp6
rlc	A
mov	Temp6, A
mov	Temp7, #10
find_throttle_gain_fwd:
call	find_throttle_gain
mov	Throttle_Gain_M, Temp4
mov	Throttle_Gain, Temp3
ret
find_throttle_gain:
clr	C
mov	A, Temp5
subb	A, Temp7
mov	Temp5, A
mov	A, Temp6
subb	A, #0
mov	Temp6, A
clr	C
mov	A, Temp5
subb	A, Temp3
mov	Temp5, A
mov	A, Temp6
subb	A, Temp4
mov	Temp6, A
clr	C
mov	A, Temp5
subb	A, #35
mov	A, Temp6
subb	A, #0
jnc	($+6)
mov	Temp5, #35
mov	Temp6, #0
clr	C
mov	A, Temp5
subb	A, #255
mov	A, Temp6
subb	A, #1
jc	($+6)
mov	Temp5, #255
mov	Temp6, #1
mov	Temp4, #0FFh
find_throttle_gain_loop:
inc	Temp4
mov	Temp3, #0
test_throttle_gain:
inc	Temp3
mov	A, Temp3
jnz	test_throttle_gain_mult
clr	C
mov	A, Temp5
rlc	A
mov	Temp5, A
mov	A, Temp6
rlc	A
mov	Temp6, A
ajmp	find_throttle_gain_loop
test_throttle_gain_mult:
mov	A, Temp5
mov	B, Temp3
mul	AB
mov	Temp7, B
mov	A, Temp6
mov	B, Temp3
mul	AB
add	A, Temp7
subb	A, #124
jc	test_throttle_gain
mov	A, Temp3
cpl	A
jz	find_throttle_gain_loop
ret
average_throttle:
setb	Flags2.RCP_FULL_RANGE
call	find_throttle_gains
call wait30ms		
call wait30ms
mov	Temp3, #0
mov	Temp4, #0
mov	Temp5, #16
average_throttle_meas:
call	wait3ms
mov	A, New_Rcp
add	A, Temp3
mov	Temp3, A
mov	A, #0
addc A, Temp4
mov	Temp4, A
djnz	Temp5, average_throttle_meas
mov	Temp5, #4
average_throttle_div:
clr	C
mov	A, Temp4
rrc	A
mov	Temp4, A
mov	A, Temp3
rrc	A
mov	Temp3, A
djnz	Temp5, average_throttle_div
mov	Temp8, A
mov	A, Temp4
jz	($+4)
mov	Temp8, #0FFh
clr	Flags2.RCP_FULL_RANGE
call	find_throttle_gains
ret
led_control:
mov	Temp1, #Pgm_LED_Control
mov	A, @Temp1
mov	Temp2, A
anl	A, #03h
Set_LED_0
jnz	led_0_done
Clear_LED_0
led_0_done:
mov	A, Temp2
anl	A, #0Ch
Set_LED_1
jnz	led_1_done
Clear_LED_1
led_1_done:
mov	A, Temp2
anl	A, #030h
Set_LED_2
jnz	led_2_done
Clear_LED_2
led_2_done:
mov	A, Temp2
anl	A, #0C0h
Set_LED_3
jnz	led_3_done
Clear_LED_3
led_3_done:
ret
;**** **** **** **** ****
; Main Program Entry & Control Loop
;**** **** **** **** ****
pgm_start:
mov	Flash_Key_1, #0
mov	Flash_Key_2, #0
mov	WDTCN, #0DEh
mov	WDTCN, #0ADh		
mov	SP, #0c0h
orl	VDM0CN, #080h
mov 	RSTSRC, #06h
mov	CLKSEL, #00h
call	switch_power_off
mov	P0, #P0_INIT
mov	P0MDIN, #P0_DIGITAL
mov	P0MDOUT, #P0_PUSHPULL
mov	P0, #P0_INIT
mov	P0SKIP, #P0_SKIP				
mov	P1, #P1_INIT
mov	P1MDIN, #P1_DIGITAL
mov	P1MDOUT, #P1_PUSHPULL
mov	P1, #P1_INIT
mov	P1SKIP, #P1_SKIP				
mov	P2MDOUT, #P2_PUSHPULL				
Initialize_Xbar
call	switch_power_off
clr	A
mov	Temp1, A
clear_ram:	
mov	@Temp1, A
djnz Temp1, clear_ram
call	set_default_parameters
call read_all_eeprom_parameters
mov	Temp1, #Pgm_Beep_Strength
mov	Beep_Strength, @Temp1
mov	Initial_Arm, #1
call	play_startup_melody
call	led_control
init_no_signal:
clr	IE_EA
mov	Flash_Key_1, #0
mov	Flash_Key_2, #0
mov	Temp1, #250
input_high_check_1:
mov	Temp2, #250
input_high_check_2:
jnb	RTX_PORT.RTX_PIN, bootloader_done
djnz	Temp2, input_high_check_2
djnz	Temp1, input_high_check_1
ljmp	1C00h
bootloader_done:
call	decode_settings
call	find_throttle_gains
mov	Temp1, #Pgm_Beep_Strength
mov	Beep_Strength, @Temp1
call	switch_power_off
IF MCU_48MHZ >= 1
Set_MCU_Clk_24MHz
ENDIF
mov	IT01CF, #RTX_PIN
mov	TCON, #11h
mov	CKCON0, #04h
mov	TMOD, #09h
mov	TMR2CN0, #04h
mov	TMR3CN0, #04h
Initialize_PCA
Set_Pwm_Polarity
Enable_Power_Pwm_Module
Enable_Damp_Pwm_Module
IF MCU_48MHZ == 0
mov	IE, #21h
ELSE
mov	IE, #23h
ENDIF
mov	EIE1, #90h
mov	IP, #03h
Initialize_Comparator
Initialize_Adc
call	wait1ms
setb	IE_EA
mov	Stall_Cnt, #0
clr	Flags2.RCP_UPDATED
call wait200ms
clr	Flags2.RCP_ONESHOT125
clr	Flags2.RCP_ONESHOT42
clr	Flags2.RCP_MULTISHOT
clr	Flags2.RCP_DSHOT
clr	Flags2.RCP_BIDIR_DSHOT
mov 	Dshot_Cmd, #0
mov 	Dshot_Cmd_Cnt, #0
; 1. Regular PWM (1-2ms)
mov	Rcp_Outside_Range_Cnt, #0
call wait100ms
clr	C
mov	A, Rcp_Outside_Range_Cnt
subb	A, #10
jnc	($+4)
ajmp	validate_rcp_start
; 2. OneShot125
setb	Flags2.RCP_ONESHOT125
mov	Rcp_Outside_Range_Cnt, #0
call wait100ms
clr	C
mov	A, Rcp_Outside_Range_Cnt
subb	A, #10
jnc	($+4)
ajmp	validate_rcp_start
	; 3. DShot150
	mov	IT01CF, #(80h+(RTX_PIN SHL 4)+(RTX_PIN))
	mov	TCON, #51h
	mov	CKCON0, #01h
	mov	TMOD, #0AAh
	mov	TH0, #0
	mov	TH1, #0
	clr	IE_ET0
	setb	IE_ET1
	setb	IE_EX1
IF MCU_48MHZ >= 1
	mov	DShot_Timer_Preset, #128
ELSE
	mov	DShot_Timer_Preset, #192
ENDIF
	mov	DShot_Pwm_Thr, #20
	mov	DShot_Frame_Length_Thr, #80
	mov	DShot_Save_CKCON0, #01h
	mov	DShot_GCR_Pulse_Time_1, #(7 - 33)	; -26 (5.33us @ 6.125MHz)
	mov	DShot_GCR_Pulse_Time_2, #(7 - 65)	; -58 (10.67us)
	mov	DShot_GCR_Pulse_Time_3, #(7 - 98)	; -91 (16.00us)
	mov	DShot_GCR_Start_Delay, #(-12)
	clr	Flags2.RCP_ONESHOT125
	setb	Flags2.RCP_DSHOT
	mov	Rcp_Outside_Range_Cnt, #10
	call wait100ms
	mov	DShot_Pwm_Thr, #16
	clr	C
	mov	A, Rcp_Outside_Range_Cnt
	subb	A, #10
	mov 	Dshot_Cmd, #0
	mov 	Dshot_Cmd_Cnt, #0
	jnc	($+5)
	ljmp	validate_rcp_start


	; 4. DShot300
	mov	CKCON0, #0Ch
IF MCU_48MHZ >= 1
	mov	DShot_Timer_Preset, #0
ELSE
	mov	DShot_Timer_Preset, #128
ENDIF
	mov	DShot_Pwm_Thr, #40
	mov	DShot_Frame_Length_Thr, #40
	mov	DShot_Save_CKCON0, #0Ch
	mov	DShot_GCR_Pulse_Time_1, #(7 - 16)	; -9  (2.67us @ 6.125MHz)
	mov	DShot_GCR_Pulse_Time_2, #(7 - 33)	; -26 (5.33us)
	mov	DShot_GCR_Pulse_Time_3, #(7 - 49)	; -42 (8.00us)
	mov	DShot_GCR_Start_Delay, #(-12)
	mov	Rcp_Outside_Range_Cnt, #10
	call wait100ms
	mov	DShot_Pwm_Thr, #32
	clr	C
	mov	A, Rcp_Outside_Range_Cnt
	subb	A, #10
	mov 	Dshot_Cmd, #0
	mov 	Dshot_Cmd_Cnt, #0
	jc	validate_rcp_start

	; 5. Bidirectional DShot300
	mov	TMOD, #0AAh
	mov	IT01CF, #(08h + (RTX_PIN SHL 4) + RTX_PIN)
	setb	Flags2.RCP_BIDIR_DSHOT
	mov	Rcp_Outside_Range_Cnt, #10
	call	wait100ms
	mov	DShot_Pwm_Thr, #32
	clr	C
	mov	A, Rcp_Outside_Range_Cnt
	subb	A, #10
	mov	Dshot_Cmd, #0
	mov	Dshot_Cmd_Cnt, #0
	jc	validate_rcp_start

	; 6. Bidirectional DShot150
	mov	CKCON0, #01h
IF MCU_48MHZ >= 1
	mov	DShot_Timer_Preset, #128
ELSE
	mov	DShot_Timer_Preset, #192
ENDIF
	mov	DShot_Pwm_Thr, #20
	mov	DShot_Frame_Length_Thr, #80
	mov	DShot_Save_CKCON0, #01h
	mov	DShot_GCR_Pulse_Time_1, #(7 - 33)
	mov	DShot_GCR_Pulse_Time_2, #(7 - 65)
	mov	DShot_GCR_Pulse_Time_3, #(7 - 98)
	mov	DShot_GCR_Start_Delay, #(-12)
	mov	Rcp_Outside_Range_Cnt, #10
	call	wait100ms
	mov	DShot_Pwm_Thr, #16
	clr	C
	mov	A, Rcp_Outside_Range_Cnt
	subb	A, #10
	mov	Dshot_Cmd, #0
	mov	Dshot_Cmd_Cnt, #0
	jc	validate_rcp_start
validate_rcp_start:
call wait3ms
jb	Flags2.RCP_UPDATED, ($+6)
ljmp	init_no_signal
clr 	IE_EA
call beep_f1
call beep_f1
call beep_f1
setb	IE_EA
call wait200ms
arming_start:
jb	Flags2.RCP_DSHOT, ($+6)
jnb	Flags3.PGM_BIDIR, ($+6)
ljmp	program_by_tx_checked
call wait3ms
mov	Temp1, #Pgm_Enable_TX_Program
mov	A, @Temp1				
clr	C
subb	A, #1
jnc 	arming_initial_arm_check
jmp	program_by_tx_checked
arming_initial_arm_check:
mov	A, Initial_Arm
clr	C
subb	A, #1
jnc 	arming_check
jmp 	program_by_tx_checked
arming_check:
mov	Flash_Key_1, #0A5h
mov	Flash_Key_2, #0F1h
mov	Temp8, #2
throttle_high_cal:			
setb	Flags2.RCP_FULL_RANGE
call	find_throttle_gains
call wait100ms
clr	IE_EA
clr	Flags2.RCP_FULL_RANGE
call	find_throttle_gains
clr	C
mov	A, New_Rcp
subb	A, #(255/2)
setb	IE_EA
jc	program_by_tx_checked
call wait1ms		
clr	IE_EA
call beep_f4
setb	IE_EA
djnz	Temp8, throttle_high_cal
call	average_throttle
clr	C
mov	A, Temp8
mov	Temp1, #Pgm_Max_Throttle
mov	@Temp1, A			
call wait200ms				
call	success_beep
throttle_low_cal_start:
mov	Temp8, #10
throttle_low_cal:			
setb	Flags2.RCP_FULL_RANGE
call	find_throttle_gains
call wait100ms
clr	IE_EA
clr	Flags2.RCP_FULL_RANGE
call	find_throttle_gains
clr	C
mov	A, New_Rcp
subb	A, #(255/2)
setb	IE_EA
jnc	throttle_low_cal_start
call wait1ms		
clr	IE_EA
call beep_f1
call wait10ms
call beep_f1
setb	IE_EA
djnz	Temp8, throttle_low_cal
call	average_throttle
mov	A, Temp8
add	A, #3
mov	Temp1, #Pgm_Min_Throttle
mov	@Temp1, A			
mov	Temp1, A
mov	Temp2, #Pgm_Max_Throttle
mov	A, @Temp2
clr	C
subb	A, #35
jc	program_by_tx_entry_limit
subb	A, Temp1
jnc	program_by_tx_entry_store
program_by_tx_entry_limit:
mov	A, Temp1
add	A, #35
mov	Temp1, #Pgm_Max_Throttle
mov	@Temp1, A
program_by_tx_entry_store:
call wait200ms				
call erase_and_store_all_in_eeprom	
call	success_beep_inverted
program_by_tx_entry_wait:
call wait100ms
call	find_throttle_gains
ljmp	init_no_signal
program_by_tx_checked:
mov	Flash_Key_1, #0
mov	Flash_Key_2, #0
call wait100ms
clr	C
mov	A, New_Rcp
subb	A, #1
jc	arm_end_beep
jmp	arming_start
arm_end_beep:
clr 	IE_EA
call beep_f4
call beep_f4
call beep_f4
setb	IE_EA
call wait200ms
call	ipd_startup_detect
mov	Initial_Arm, #0
wait_for_power_on:
clr	A
mov	Power_On_Wait_Cnt_L, A
mov	Power_On_Wait_Cnt_H, A	
wait_for_power_on_loop:
call	bidir_dshot_prep_gcr
inc	Power_On_Wait_Cnt_L
mov	A, Power_On_Wait_Cnt_L
cpl	A
jnz	wait_for_power_on_no_beep
inc	Power_On_Wait_Cnt_H
mov	Temp1, #Pgm_Beacon_Delay
mov	A, @Temp1
mov	Temp1, #25
dec	A
jz	beep_delay_set
mov	Temp1, #50
dec	A
jz	beep_delay_set
mov	Temp1, #125
dec	A
jz	beep_delay_set
mov	Temp1, #250
dec	A
jz	beep_delay_set
mov	Power_On_Wait_Cnt_H, #0
beep_delay_set:
clr	C
mov	A, Power_On_Wait_Cnt_H
subb	A, Temp1
jc	wait_for_power_on_no_beep
call	switch_power_off
call	wait1ms
dec	Power_On_Wait_Cnt_H
mov	Power_On_Wait_Cnt_L, #0
mov	Temp1, #Pgm_Beacon_Strength
mov	Beep_Strength, @Temp1
clr 	IE_EA
call beep_f4
setb	IE_EA
mov	Temp1, #Pgm_Beep_Strength
mov	Beep_Strength, @Temp1
call wait100ms
wait_for_power_on_no_beep:
call wait10ms
mov	A, Rcp_Timeout_Cntd
jnz	wait_for_power_on_not_missing
jmp	init_no_signal
wait_for_power_on_not_missing:
clr	C
mov	A, New_Rcp
subb	A, #1
jnc	wait_for_power_on_nonzero
clr	C
mov	A, Dshot_Cmd
subb	A, #1
jnc	check_dshot_cmd_jump
ljmp	wait_for_power_on_loop
check_dshot_cmd_jump:
ljmp	check_dshot_cmd
wait_for_power_on_nonzero:
lcall wait100ms
mov	A, Rcp_Timeout_Cntd
jnz	($+5)
ljmp	init_no_signal
mov 	Dshot_Cmd, #0
mov 	Dshot_Cmd_Cnt, #0
ljmp init_start
init_start:
clr	IE_EA
call switch_power_off
clr	A
setb	IE_EA
clr	A
mov	Adc_Conversion_Cnt, A
mov	Flags0, A
mov	Flags1, A
mov	Demag_Detected_Metric, A
mov	Adc_Conversion_Cnt, #8
call wait1ms
call start_adc_conversion
read_initial_temp:
jnb	ADC0CN0_ADINT, read_initial_temp
Read_Adc_Result
mov	A, Temp2
jnz	($+3)
mov	Temp1, A
mov	Current_Average_Temp, Temp1
call check_temp_voltage_and_limit_power
mov	Adc_Conversion_Cnt, #8
clr	IE_EA
call set_startup_pwm
mov	Pwm_Limit, Pwm_Limit_Beg
mov	Pwm_Limit_By_Rpm, Pwm_Limit_Beg
setb	IE_EA
call	ipd_startup_detect
IF MCU_48MHZ >= 1
Set_MCU_Clk_48MHz
ENDIF
jnb	Flags3.PGM_BIDIR, init_start_bidir_done
clr	Flags3.PGM_DIR_REV
jnb	Flags2.RCP_DIR_REV, ($+5)
setb	Flags3.PGM_DIR_REV
init_start_bidir_done:
setb	Flags1.STARTUP_PHASE
mov	Startup_Cnt, #0
call comm5comm6
call comm6comm1
mov	Temp1, #Ram_IPD_Start_Step
mov	A, @Temp1
cjne	A, #0FFh, ipd_step_check
clr	A
ipd_step_check:
jz	ipd_timing_init
push	ACC
call	comm1comm2
pop	ACC
dec	A
jz	ipd_timing_init
push	ACC
call	comm2comm3
pop	ACC
dec	A
jz	ipd_timing_init
push	ACC
call	comm3comm4
pop	ACC
dec	A
jz	ipd_timing_init
push	ACC
call	comm4comm5
pop	ACC
dec	A
jz	ipd_timing_init
call	comm5comm6
ipd_timing_init:
call initialize_timing
call	calc_next_comm_timing
call initialize_timing
call	calc_next_comm_timing		
call	initialize_timing
mov	Temp1, #Ram_IPD_Start_Step
mov	A, @Temp1
cjne	A, #0FFh, ipd_dispatch
ajmp	run1
ipd_dispatch:
cjne	A, #0, ipd_j1
ljmp	run1
ipd_j1:
cjne	A, #1, ipd_j2
ljmp	run2
ipd_j2:
cjne	A, #2, ipd_j3
ljmp	run3
ipd_j3:
cjne	A, #3, ipd_j4
ljmp	run4
ipd_j4:
cjne	A, #4, ipd_j5
ljmp	run5
ipd_j5:
ljmp	run6
run1:
call wait_for_comp_out_high
call wait_for_comm
call comm1comm2
call calc_next_comm_timing
run2:
call wait_for_comp_out_low
jb	Flags1.HIGH_RPM, ($+6)
lcall set_pwm_limit_low_rpm
jnb	Flags1.HIGH_RPM, ($+6)
lcall set_pwm_limit_high_rpm
call wait_for_comm
call comm2comm3
call calc_next_comm_timing
run3:
call wait_for_comp_out_high
call wait_for_comm
call comm3comm4
call calc_next_comm_timing
run4:
call wait_for_comp_out_low
call wait_for_comm
call comm4comm5
call calc_next_comm_timing
run5:
call wait_for_comp_out_high
call wait_for_comm
call comm5comm6
call calc_next_comm_timing
run6:
call start_adc_conversion
call wait_for_comp_out_low
call wait_for_comm
call comm6comm1
call check_temp_voltage_and_limit_power
call calc_next_comm_timing
call	bidir_dshot_prep_gcr
jnb	Flags1.STARTUP_PHASE, normal_run_checks
mov	Pwm_Limit, Pwm_Limit_Beg
mov	Temp2, #24
mov	Temp3, #12
clr	C
mov	A, Startup_Cnt
subb	A, Temp2
jc	direct_start_check_rcp
clr	Flags1.STARTUP_PHASE
setb	Flags1.INITIAL_RUN_PHASE
mov	Initial_Run_Rot_Cntd, Temp3
mov	Pwm_Limit, Pwm_Limit_Beg
mov	Pwm_Limit_By_Rpm, Pwm_Limit_Beg
jmp	normal_run_checks
direct_start_check_rcp:
clr	C
mov	A, New_Rcp
subb	A, #1
jc	($+5)
ljmp	run1
jmp	run_to_wait_for_power_on
normal_run_checks:
jnb	Flags1.INITIAL_RUN_PHASE, initial_run_phase_done
jb	Flags1.DIR_CHANGE_BRAKE, initial_run_phase_done
mov	A, Initial_Run_Rot_Cntd
dec	A
jnz 	initial_run_check_startup_rot
clr	Flags1.INITIAL_RUN_PHASE
setb	Flags1.MOTOR_STARTED
jmp run1
initial_run_check_startup_rot:
mov	Initial_Run_Rot_Cntd, A
jb	Flags3.PGM_BIDIR, initial_run_continue_run
clr	C
mov	A, New_Rcp
subb	A, #1
jc	($+5)
initial_run_continue_run:
ljmp	run1
jmp	run_to_wait_for_power_on
initial_run_phase_done:
mov	Stall_Cnt, #0
jb	Flags3.PGM_BIDIR, run6_check_timeout
mov	Temp1, #250
mov	Temp2, #Pgm_Brake_On_Stop
mov	A, @Temp2
jz	($+4)
mov	Temp1, #3
clr	C
mov	A, Rcp_Stop_Cnt
subb	A, Temp1
jnc	run_to_wait_for_power_on
run6_check_timeout:
mov	A, Rcp_Timeout_Cntd
jz	run_to_wait_for_power_on
run6_check_dir:
jnb	Flags3.PGM_BIDIR, run6_check_speed
jb	Flags3.PGM_DIR_REV, run6_check_dir_rev
jb	Flags2.RCP_DIR_REV, run6_check_dir_change
jmp	run6_check_speed
run6_check_dir_rev:
jnb	Flags2.RCP_DIR_REV, run6_check_dir_change
jmp	run6_check_speed
run6_check_dir_change:
jb	Flags1.DIR_CHANGE_BRAKE, run6_check_speed
setb	Flags1.DIR_CHANGE_BRAKE
mov	Pwm_Limit, Pwm_Limit_Beg
jmp	run4
run6_check_speed:
mov	Temp1, #0F0h
jnb	Flags1.DIR_CHANGE_BRAKE, run6_brake_done
mov	Pwm_Limit, Pwm_Limit_Beg
mov	Temp1, #20h
run6_brake_done:
clr	C
mov	A, Comm_Period4x_H
subb	A, Temp1
jnc	($+5)
ljmp	run1
jnb	Flags1.DIR_CHANGE_BRAKE, run_to_wait_for_power_on
clr	Flags1.DIR_CHANGE_BRAKE
clr	Flags3.PGM_DIR_REV
jnb	Flags2.RCP_DIR_REV, ($+5)
setb	Flags3.PGM_DIR_REV
setb	Flags1.INITIAL_RUN_PHASE
mov	Initial_Run_Rot_Cntd, #18
mov	Pwm_Limit, Pwm_Limit_Beg
jmp	run1
run_to_wait_for_power_on_fail:	
inc	Stall_Cnt
mov	A, New_Rcp
jz	run_to_wait_for_power_on
ajmp	run_to_wait_for_power_on_stall_done
run_to_wait_for_power_on:	
mov	Stall_Cnt, #0
run_to_wait_for_power_on_stall_done:
clr	IE_EA
call switch_power_off
mov	Flags0, #0
mov	Flags1, #0
IF MCU_48MHZ >= 1
Set_MCU_Clk_24MHz
ENDIF
setb	IE_EA
call	wait100ms
call switch_power_off
mov	Temp1, #Pgm_Brake_On_Stop
mov	A, @Temp1
jz	run_to_wait_for_power_on_brake_done
AcomFET_on
BcomFET_on
CcomFET_on
run_to_wait_for_power_on_brake_done:
clr	C
mov	A, Stall_Cnt
subb	A, #4
jc	jmp_wait_for_power_on
jmp	init_no_signal
jmp_wait_for_power_on:
jmp	wait_for_power_on
;**** **** **** **** ****
; EEPROM & Bootloader Includes
;**** **** **** **** ****
$include (BLHeliPgm.inc)
$include (BLHeliBootLoad.inc)
CSEG AT 19FDh
reset:
ljmp	pgm_start
END