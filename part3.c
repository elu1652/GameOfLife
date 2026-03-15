#define COLOR_BG 0xA514
#define COLOR_ALIVE 0
#define COLOR_CURSOR 0xFFFF


int GoLBoard[12][16] = {
 //   0 1 2 3 4 5 6 7 8 9 a b c d e f   
    { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }, // 0
    { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }, // 1
    { 0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0 }, // 2
    { 0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0 }, // 3
    { 0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0 }, // 4
    { 0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0 }, // 5
    { 0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0 }, // 6
    { 0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0 }, // 7
    { 0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0 }, // 8
    { 0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0 }, // 9
    { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }, // a
    { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }, // b
};

int cursor_x = 0;
int cursor_y = 0;


void VGA_draw_point_ASM(int x, int y, short c){
	__asm (
		"VGA_draw_point_ASM:\n\t"
		"	//A1=x, A2=y, A3=c\n\t"
		"	CMP A1, #0 //x<0\n\t"
		"	BLT draw_point_return\n\t"
		"	LDR A4, =319\n\t"
		"	CMP A1, A4 //x>319\n\t"
		"	BGT draw_point_return\n\t"
		"	\n\t"
		"	CMP A2, #0 //y<0\n\t"
		"	BLT draw_point_return\n\t"
		"	MOV A4, #239\n\t"
		"	CMP A2, A4 //y>239\n\t"
		"	BGT draw_point_return\n\t"
		"	\n\t"
		"	LDR A4, =0xC8000000 //Pixel buffer\n\t"
		"	LSL A2, A2, #10 //Offset y\n\t"
		"	LSL A1, A1, #1 //Offset x\n\t"
		"	ADD A1, A2, A1 //Combine\n\t"
		"	ADD A1, A1, A4 //Add base\n\t"
		"	\n\t"
		"	STRH A3, [A1]\n\t"
		"	\n\t"
		"	draw_point_return:\n\t"
		"		BX LR\n\t"
	);
}

void VGA_clear_pixelbuff_ASM(){
	__asm (
		"VGA_clear_pixelbuff_ASM:\n\t"
		"	//No inputs or outputs\n\t"
		"	PUSH {V1-V5, LR}\n\t"
		"	MOV V1, #-1 //Column\n\t"
		"	MOV V2, #0 //Row\n\t"
		"	LDR V3, =319\n\t"
		"	LDR V4, =239\n\t"
		"	LDR V5, =0xA514 //Gray\n\t"
		"	clear_outer_loop:\n\t"
		"		ADD V1, V1, #1 //Increment column\n\t"
		"		CMP V1, V3 //Check if column exceed limit, if so done\n\t"
		"		BGT clear_done\n\t"
		"		MOV V2, #0 //Reset row\n\t"
		"		clear_inner_loop:\n\t"
		"			CMP V2, V4 //Check if row exceed limit, if so loop back to inner\n\t"
		"			BGT clear_outer_loop\n\t"
		"			MOV A1, V1 //Move x to A1\n\t"
		"			MOV A2, V2 //Move y to A2\n\t"
		"			MOV A3, V5 //Color\n\t"
		"			BL VGA_draw_point_ASM //Draw \n\t"
		"			ADD V2, V2, #1 //Increment row\n\t"
		"			B clear_inner_loop //Loop\n\t"
		"	clear_done:\n\t"
		"		POP {V1-V5, LR}\n\t"
		"		BX LR\n\t"
	);
}

void VGA_write_char_ASM(int x, int y, char c){
	__asm (
		"VGA_write_char_ASM:\n\t"
		"	//A1=x, A2=y, A3=c\n\t"
		"	CMP A1, #0 //x<0\n\t"
		"	BLT write_char_return\n\t"
		"	MOV A4, #79\n\t"
		"	CMP A1, A4 //x>79\n\t"
		"	BGT write_char_return\n\t"
		"	\n\t"
		"	CMP A2, #0 //y<0\n\t"
		"	BLT write_char_return\n\t"
		"	MOV A4, #59\n\t"
		"	CMP A2, A4 //y>59\n\t"
		"	BGT write_char_return\n\t"
		"	\n\t"
		"	LDR A4, =0xC9000000 //Char buffer\n\t"
		"	LSL A2, A2, #7 //Offset y\n\t"
		"	ADD A1, A2, A1 //Combine\n\t"
		"	ADD A1, A1, A4 //Add base\n\t"
		"	\n\t"
		"	STRB A3, [A1]\n\t"
		"	\n\t"
		"	write_char_return:\n\t"
		"		BX LR\n\t"
	);
}

void VGA_clear_charbuff_ASM(){
	__asm (
		"VGA_clear_charbuff_ASM:\n\t"
		"	//No inputs or outputs\n\t"
		"	PUSH {V1-V2, LR}\n\t"
		"	MOV V1, #-1 //Column\n\t"
		"	MOV V2, #0 //Row\n\t"
		"	clear_char_outer_loop:\n\t"
		"		ADD V1, V1, #1 //Increment column\n\t"
		"		CMP V1, #79 //Check if column exceed limit, if so done\n\t"
		"		BGT clear_char_done\n\t"
		"		MOV V2, #0 //Reset row\n\t"
		"		clear_char_inner_loop:\n\t"
		"			CMP V2, #59 //Check if row exceed limit, if so loop back to inner\n\t"
		"			BGT clear_char_outer_loop\n\t"
		"			MOV A1, V1 //Move x to A1\n\t"
		"			MOV A2, V2 //Move y to A2\n\t"
		"			MOV A3, #0 //Char\n\t"
		"			BL VGA_write_char_ASM //Draw \n\t"
		"			ADD V2, V2, #1 //Increment row\n\t"
		"			B clear_char_inner_loop //Loop\n\t"
		"	clear_char_done:\n\t"
		"		POP {V1-V2, LR}\n\t"
		"		BX LR\n\t"
	);
}

int read_PS2_data_ASM(char *data){
	__asm (
		"read_PS2_data_ASM:\n\t"
		"	//A1=data\n\t"
		"	LDR A2, =0xFF200100 //PS2 data register\n\t"
		"	LDR A3, [A2] //Load data\n\t"
		"	\n\t"
		"	LSR A4, A3, #15\n\t"
		"	AND A4, A4, #1\n\t"
		"	\n\t"
		"	CMP A4, #1\n\t"
		"	BNE no_data\n\t"
		"	\n\t"
		"	AND A3, A3, #0xFF\n\t"
		"	STRB A3, [A1]\n\t"
		"	MOV A1, #1\n\t"
		"	BX LR\n\t"
		"	\n\t"
		"	\n\t"
		"	no_data:\n\t"
		"		MOV A1, #0\n\t"
		"		BX LR\n\t"
	);
}

void VGA_draw_line(int x1, int y1, int x2, int y2, short c){
	if(x1 == x2){ //If vertical line
		while(y1 <= y2){
			VGA_draw_point_ASM(x1,y1,c);
			y1 = y1 + 1;
		}
	}
	else if (y1 == y2){ //If horizontal line
		while(x1 <= x2){
			VGA_draw_point_ASM(x1,y1,c);
			x1 = x1 + 1;
		}
	}
}

void GoL_draw_grid(int c){
	for (int x = 0; x <= 320; x += 20) { //Vertical lines
        VGA_draw_line(x, 0, x, 239, c);
    }
	for (int y = 0; y <= 240; y += 20) { //Horizontal lines
        VGA_draw_line(0, y, 319, y, c);
    }
	VGA_draw_line(0,239,319,239,c); //Bottom edge
	VGA_draw_line(319,0,319,239,c); //Right edge
}

void GoL_fill_gridxy(int x, int y, short c) {
    int x_start = x * 20 + 1;      // avoid grid line
    int x_end   = x_start + 18;     
    int y_start = y * 20 + 1;
    int y_end   = y_start + 18;

	if (x == 15) x_end--; //Dont overwrite the right edge

    if (y == 11) y_end--; //Dont overwrite the bottom edge
	
    for (int y = y_start; y <= y_end; y++) {
        VGA_draw_line(x_start, y, x_end, y, c);
    }
}

void GoL_draw_board(int c){
	for(int x = 0; x < 16; x++){
		for(int y = 0; y < 12; y++){
			if(GoLBoard[y][x] == 1){
				GoL_fill_gridxy(x,y,COLOR_ALIVE);	
			}
			else{
				GoL_fill_gridxy(x,y,COLOR_BG);	
			}
		}
	}
}

void draw_cursor(int x, int y) {
    int center_x = x * 20 + 10;  //Center x
    int center_y = y * 20 + 10;  //Center y
    int length = 6;            //Length each direction from center

    //Vertical line of +
    VGA_draw_line(center_x, center_y - length, center_x, center_y + length, COLOR_CURSOR);  // white

    //Horizontal line of +
    VGA_draw_line(center_x - length, center_y, center_x + length, center_y, COLOR_CURSOR);  // white
}

void redraw_cell(int x, int y){ //Redraw 1 cell for when cursor move so no need to refresh entire board
	if(GoLBoard[y][x] == 1){
		GoL_fill_gridxy(x, y, COLOR_ALIVE);	
	}
	else{
		GoL_fill_gridxy(x, y, COLOR_BG);	
	}
}

void GoL_iterate(){
	int board_temp[12][16];
	
	for(int x = 0; x < 16; x++){
		for(int y = 0; y < 12; y++){
			int neighbor = 0;
			for(int dx = -1; dx <= 1; dx++){ //Find neighbors
				for(int dy = -1; dy <= 1; dy++){
					if(dx == 0 && dy == 0){ //Skip self
						continue;	
					}
					int nx = x + dx;
					int ny = y + dy;
					if(nx < 0 || nx >= 16 || ny < 0 || ny >= 12){ //Out of bounds
						continue;	
					}
					if(GoLBoard[ny][nx] == 1){
						neighbor++;
					}
				}
			}
			
			if(GoLBoard[y][x] == 1){
				if(neighbor <= 1 || neighbor >= 4){ //Active and 0,1,4+ neighbors -> off
					board_temp[y][x] = 0;	
				}
				else{
					board_temp[y][x] = 1;	
				}
			}
			else{
				if(neighbor == 3){ //Off and 3 neighbors -> on
					board_temp[y][x] = 1;	
				}
				else{
					board_temp[y][x] = 0;
				}
			}
		}
	}
	
	for(int x = 0; x < 16; x++){ //Copy temp board to real board
		for(int y = 0; y < 12; y++){
			GoLBoard[y][x] = board_temp[y][x];
		}
	}
	GoL_draw_board(COLOR_ALIVE); //Refresh display
	draw_cursor(cursor_x,cursor_y);
}

int main (){
	VGA_clear_pixelbuff_ASM();
	VGA_clear_charbuff_ASM();
	GoL_draw_grid(0);
	GoL_draw_board(0);
	draw_cursor(0,0);
	
	char data;
	int skip = 0;
	
	while(1){
		if(read_PS2_data_ASM(&data)){
			if(data == (char)0xF0){ //Release code
				skip = 1;
				continue;
			}
			if(skip){ //Always F0 key, so skip repeated key
				skip = 0;
				continue;
			}
			
			switch((unsigned char) data){
				case 0x1D: //W
					if(cursor_y > 0){
						redraw_cell(cursor_x, cursor_y);
						cursor_y--;
						draw_cursor(cursor_x,cursor_y);
					}
					break;
				case 0x1C: //A
					if(cursor_x > 0){
						redraw_cell(cursor_x, cursor_y);
						cursor_x--;
						draw_cursor(cursor_x,cursor_y);
					}
					break;
				case 0x1B: //S
					if(cursor_y < 11){
						redraw_cell(cursor_x, cursor_y);
						cursor_y++;
						draw_cursor(cursor_x,cursor_y);	
					}
					break;
				case 0x23: //D
					if(cursor_x < 15){
						redraw_cell(cursor_x, cursor_y);
						cursor_x++;
						draw_cursor(cursor_x,cursor_y);	
					}
					break;
				case 0x29: //Spacebar
					GoLBoard[cursor_y][cursor_x] ^= 1;
					redraw_cell(cursor_x,cursor_y);
					draw_cursor(cursor_x,cursor_y);
					break;
				case 0x31: //N 
					GoL_iterate();
					break;
				default:
					break;
			}
		}
	}
	
}