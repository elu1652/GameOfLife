.global _start
_start:
        bl      draw_test_screen
end:
        b       end
@ TODO: Insert VGA driver functions here.

VGA_draw_point_ASM:
	//A1=x, A2=y, A3=c
	CMP A1, #0 //x<0
	BLT draw_point_return
	LDR A4, =319
	CMP A1, A4 //x>319
	BGT draw_point_return
	
	CMP A2, #0 //y<0
	BLT draw_point_return
	MOV A4, #239
	CMP A2, A4 //y>239
	BGT draw_point_return
	
	LDR A4, =0xC8000000 //Pixel buffer
	LSL A2, A2, #10 //Offset y
	LSL A1, A1, #1 //Offset x
	ADD A1, A2, A1 //Combine
	ADD A1, A1, A4 //Add base
	
	STRH A3, [A1]
	
	draw_point_return:
		BX LR
		
VGA_clear_pixelbuff_ASM:
	//No inputs or outputs
	PUSH {V1-V4, LR}
	MOV V1, #-1 //Column
	MOV V2, #0 //Row
	LDR V3, =319
	LDR V4, =239
	clear_outer_loop:
		ADD V1, V1, #1 //Increment column
		CMP V1, V3 //Check if column exceed limit, if so done
		BGT clear_done
		MOV V2, #0 //Reset row
		clear_inner_loop:
			CMP V2, V4 //Check if row exceed limit, if so loop back to inner
			BGT clear_outer_loop
			MOV A1, V1 //Move x to A1
			MOV A2, V2 //Move y to A2
			MOV A3, #0 //Color
			BL VGA_draw_point_ASM //Draw 
			ADD V2, V2, #1 //Increment row
			B clear_inner_loop //Loop
	clear_done:
		POP {V1-V4, LR}
		BX LR

VGA_write_char_ASM:
	//A1=x, A2=y, A3=c
	CMP A1, #0 //x<0
	BLT write_char_return
	MOV A4, #79
	CMP A1, A4 //x>79
	BGT write_char_return
	
	CMP A2, #0 //y<0
	BLT write_char_return
	MOV A4, #59
	CMP A2, A4 //y>59
	BGT write_char_return
	
	LDR A4, =0xC9000000 //Char buffer
	LSL A2, A2, #7 //Offset y
	ADD A1, A2, A1 //Combine
	ADD A1, A1, A4 //Add base
	
	STRB A3, [A1]
	
	write_char_return:
		BX LR
		
VGA_clear_charbuff_ASM:
	//No inputs or outputs
	PUSH {V1-V2, LR}
	MOV V1, #-1 //Column
	MOV V2, #0 //Row
	clear_char_outer_loop:
		ADD V1, V1, #1 //Increment column
		CMP V1, #79 //Check if column exceed limit, if so done
		BGT clear_char_done
		MOV V2, #0 //Reset row
		clear_char_inner_loop:
			CMP V2, #59 //Check if row exceed limit, if so loop back to inner
			BGT clear_char_outer_loop
			MOV A1, V1 //Move x to A1
			MOV A2, V2 //Move y to A2
			MOV A3, #0 //Char
			BL VGA_write_char_ASM //Draw 
			ADD V2, V2, #1 //Increment row
			B clear_char_inner_loop //Loop
	clear_char_done:
		POP {V1-V2, LR}
		BX LR

draw_test_screen:
        push    {r4, r5, r6, r7, r8, r9, r10, lr}
        bl      VGA_clear_pixelbuff_ASM
        bl      VGA_clear_charbuff_ASM
        mov     r6, #0
        ldr     r10, .draw_test_screen_L8
        ldr     r9, .draw_test_screen_L8+4
        ldr     r8, .draw_test_screen_L8+8
        b       .draw_test_screen_L2
.draw_test_screen_L7:
        add     r6, r6, #1
        cmp     r6, #320
        beq     .draw_test_screen_L4
.draw_test_screen_L2:
        smull   r3, r7, r10, r6
        asr     r3, r6, #31
        rsb     r7, r3, r7, asr #2
        lsl     r7, r7, #5
        lsl     r5, r6, #5
        mov     r4, #0
.draw_test_screen_L3:
        smull   r3, r2, r9, r5
        add     r3, r2, r5
        asr     r2, r5, #31
        rsb     r2, r2, r3, asr #9
        orr     r2, r7, r2, lsl #11
        lsl     r3, r4, #5
        smull   r0, r1, r8, r3
        add     r1, r1, r3
        asr     r3, r3, #31
        rsb     r3, r3, r1, asr #7
        orr     r2, r2, r3
        mov     r1, r4
        mov     r0, r6
        bl      VGA_draw_point_ASM
        add     r4, r4, #1
        add     r5, r5, #32
        cmp     r4, #240
        bne     .draw_test_screen_L3
        b       .draw_test_screen_L7
.draw_test_screen_L4:
        mov     r2, #72
        mov     r1, #5
        mov     r0, #20
        bl      VGA_write_char_ASM
        mov     r2, #101
        mov     r1, #5
        mov     r0, #21
        bl      VGA_write_char_ASM
        mov     r2, #108
        mov     r1, #5
        mov     r0, #22
        bl      VGA_write_char_ASM
        mov     r2, #108
        mov     r1, #5
        mov     r0, #23
        bl      VGA_write_char_ASM
        mov     r2, #111
        mov     r1, #5
        mov     r0, #24
        bl      VGA_write_char_ASM
        mov     r2, #32
        mov     r1, #5
        mov     r0, #25
        bl      VGA_write_char_ASM
        mov     r2, #87
        mov     r1, #5
        mov     r0, #26
        bl      VGA_write_char_ASM
        mov     r2, #111
        mov     r1, #5
        mov     r0, #27
        bl      VGA_write_char_ASM
        mov     r2, #114
        mov     r1, #5
        mov     r0, #28
        bl      VGA_write_char_ASM
        mov     r2, #108
        mov     r1, #5
        mov     r0, #29
        bl      VGA_write_char_ASM
        mov     r2, #100
        mov     r1, #5
        mov     r0, #30
        bl      VGA_write_char_ASM
        mov     r2, #33
        mov     r1, #5
        mov     r0, #31
        bl      VGA_write_char_ASM
        pop     {r4, r5, r6, r7, r8, r9, r10, pc}
.draw_test_screen_L8:
        .word   1717986919
        .word   -368140053
        .word   -2004318071