.global _start
_start:
        bl      input_loop
end:
        b       end

@ TODO: copy VGA driver here.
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


@ TODO: insert PS/2 driver here.
read_PS2_data_ASM:
	//A1=data
	LDR A2, =0xFF200100 //PS2 data register
	LDR A3, [A2] //Load data
	
	LSR A4, A3, #15
	AND A4, A4, #1
	
	CMP A4, #1
	BNE no_data
	
	AND A3, A3, #0xFF
	STRB A3, [A1]
	MOV A1, #1
	BX LR
	
	
	no_data:
		MOV A1, #0
		BX LR
	

write_hex_digit:
        push    {r4, lr}
        cmp     r2, #9
        addhi   r2, r2, #55
        addls   r2, r2, #48
        and     r2, r2, #255
        bl      VGA_write_char_ASM
        pop     {r4, pc}
write_byte:
        push    {r4, r5, r6, lr}
        mov     r5, r0
        mov     r6, r1
        mov     r4, r2
        lsr     r2, r2, #4
        bl      write_hex_digit
        and     r2, r4, #15
        mov     r1, r6
        add     r0, r5, #1
        bl      write_hex_digit
        pop     {r4, r5, r6, pc}
input_loop:
        push    {r4, r5, lr}
        sub     sp, sp, #12
        bl      VGA_clear_pixelbuff_ASM
        bl      VGA_clear_charbuff_ASM
        mov     r4, #0
        mov     r5, r4
        b       .input_loop_L9
.input_loop_L13:
        ldrb    r2, [sp, #7]
        mov     r1, r4
        mov     r0, r5
        bl      write_byte
        add     r5, r5, #3
        cmp     r5, #79
        addgt   r4, r4, #1
        movgt   r5, #0
.input_loop_L8:
        cmp     r4, #59
        bgt     .input_loop_L12
.input_loop_L9:
        add     r0, sp, #7
        bl      read_PS2_data_ASM
        cmp     r0, #0
        beq     .input_loop_L8
        b       .input_loop_L13
.input_loop_L12:
        add     sp, sp, #12
        pop     {r4, r5, pc}
