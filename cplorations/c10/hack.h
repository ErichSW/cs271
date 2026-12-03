#ifndef HACK_H		// prevents redefinition later
#define HACK_H

#define NUM_PREDEFINED_SYMBOLS 23

typedef enum symbol_id {
	SYM_R0 = 0,
	SYM_R1 = 1,
	SYM_R2 = 2,
	SYM_R3 = 3,
	SYM_R4 = 4,
	SYM_R5 = 5,
	SYM_R6 = 6,
	SYM_R7 = 7,
	SYM_R8 = 8,
	SYM_R9 = 9,
	SYM_R10 = 10,
	SYM_R11 = 11,
	SYM_R12 = 12,
	SYM_R13 = 13,
	SYM_R14 = 14,
	SYM_R15 = 15,
	SYM_SCREEN = 16384,
	SYM_KBD = 24576,
	SYM_SP = 0,
	SYM_LCL = 1,
	SYM_ARG = 2,
	SYM_THIS = 3,
	SYM_THAT = 4,
} symbol_id_t;

typedef struct predefined_symbol {
	char *name;
	int16_t address;
} predefined_symbol_t;

static const predefined_symbol_t predefined_symbols[NUM_PREDEFINED_SYMBOLS] = {
    {"R0", SYM_R0}, 
    {"R1", SYM_R1},
    {"R2", SYM_R2}, 
    {"R3", SYM_R3}, 
    {"R4", SYM_R4}, 
    {"R5", SYM_R5}, 
    {"R6", SYM_R6}, 
    {"R7", SYM_R7}, 
    {"R8", SYM_R8}, 
    {"R9", SYM_R9}, 
    {"R10", SYM_R10}, 
    {"R11", SYM_R11}, 
    {"R12", SYM_R12}, 
    {"R13", SYM_R13}, 
    {"R14", SYM_R14}, 
    {"R15", SYM_R15}, 
    {"SCREEN", SYM_SCREEN}, 
    {"KBD", SYM_KBD}, 
    {"SP", SYM_SP}, 
    {"LCL", SYM_LCL}, 
    {"ARG", SYM_ARG}, 
    {"THIS", SYM_THIS}, 
    {"THAT", SYM_THAT},
};

typedef enum jump_id {
	JMP_INVALID = -1,
	JMP_NULL,
	JMP_0,				// JGT
	JMP_1,				// JEQ
	JMP_2,				// JGE
	JMP_3,				// JLT
	JMP_4,				// JNE
	JMP_5,				// JLE
	JMP_6,				// JMP
} jump_id_t;

typedef enum dest_id {
	DEST_INVALID = -1,
	DEST_NULL,
	DEST_0,				// M
	DEST_1,				// D
	DEST_2,				// MD
	DEST_3,				// A
	DEST_4,				// AM
	DEST_5,				// AD
	DEST_6,				// AMD
} dest_id_t;

typedef enum comp_id {
	COMP_INVALID = -1,
	// a-bit 0 values
	COMP_00 = 42,		// 0
	COMP_01 = 63,		// 1
	COMP_02 = 58,		// -1
	COMP_03 = 12,		// D
	COMP_04 = 48,		// A
	COMP_05 = 13,		// !D
	COMP_06 = 49,		// !A
	COMP_07 = 15,		// -D
	COMP_08 = 51,		// -A
	COMP_09 = 31,		// D+1
	COMP_10 = 55,		// A+1
	COMP_11 = 14,		// D-1
	COMP_12 = 50,		// A-1
	COMP_13 = 2,		// D+A
	COMP_14 = 19,		// D-A
	COMP_15 = 7,		// A-D
	COMP_16 = 0,		// D&A
	COMP_17 = 21,		// D|A
	// a-bit 1 values
	COMP_18 = 48,		// M
	COMP_19 = 49,		// !M
	COMP_20 = 51,		// -M
	COMP_21 = 55,		// M+1
	COMP_22 = 50,		// M-1
	COMP_23 = 2,		// D+M
	COMP_24 = 19,		// D-M
	COMP_25 = 7,		// M-D
	COMP_26 = 0,		// D&M
	COMP_27 = 21,		// D|M
} comp_id_t;

static inline jump_id_t str_to_jumpid(const char *s) {
	jump_id_t id = JMP_INVALID;
	
	if (s == NULL) {
		id = JMP_NULL;
	} else if (!strcmp(s,"JGT")) {
		id = JMP_0;
	} else if (!strcmp(s,"JEQ")) {
		id = JMP_1;
	} else if (!strcmp(s,"JGE")) {
		id = JMP_2;
	} else if (!strcmp(s,"JLT")) {
		id = JMP_3;
	} else if (!strcmp(s,"JNE")) {
		id = JMP_4;
	} else if (!strcmp(s,"JLE")) {
		id = JMP_5;
	} else if (!strcmp(s,"JMP")) {
		id = JMP_6;
	}
	return id;
}

static inline dest_id_t str_to_destid(const char *s) {
	dest_id_t id = DEST_INVALID;
	
	if (s == NULL) {
		id = DEST_NULL;
	} else if (!strcmp(s,"M")) {
		id = DEST_0;
	} else if (!strcmp(s,"D")) {
		id = DEST_1;
	} else if (!strcmp(s,"MD")) {
		id = DEST_2;
	} else if (!strcmp(s,"A")) {
		id = DEST_3;
	} else if (!strcmp(s,"AM")) {
		id = DEST_4;
	} else if (!strcmp(s,"AD")) {
		id = DEST_5;
	} else if (!strcmp(s,"AMD")) {
		id = DEST_6;
	}
	return id;
}

static inline comp_id_t str_to_compid(const char *s, int *a) {
	comp_id_t id = COMP_INVALID;
	
	*a = 0;
	if (!strcmp(s,"0")) {
		id = COMP_00;
	} else if (!strcmp(s,"1")) {
		id = COMP_01;
	} else if (!strcmp(s,"-1")) {
		id = COMP_02;
	} else if (!strcmp(s,"D")) {
		id = COMP_03;
	} else if (!strcmp(s,"A")) {
		id = COMP_04;
	} else if (!strcmp(s,"!D")) {
		id = COMP_05;
	} else if (!strcmp(s,"!A")) {
		id = COMP_06;
	} else if (!strcmp(s,"-D")) {
		id = COMP_07;
	} else if (!strcmp(s,"-A")) {
		id = COMP_08;
	} else if (!strcmp(s,"D+1")) {
		id = COMP_09;
	} else if (!strcmp(s,"A+1")) {
		id = COMP_10;
	} else if (!strcmp(s,"D-1")) {
		id = COMP_11;
	} else if (!strcmp(s,"A-1")) {
		id = COMP_12;
	} else if (!strcmp(s,"D+A")) {
		id = COMP_13;
	} else if (!strcmp(s,"D-A")) {
		id = COMP_14;
	} else if (!strcmp(s,"A-D")) {
		id = COMP_15;
	} else if (!strcmp(s,"D&A")) {
		id = COMP_16;
	} else if (!strcmp(s,"D|A")) {
		id = COMP_17;
	} else if (!strcmp(s,"M")) {
		id = COMP_18;
		*a = 1;
	} else if (!strcmp(s,"!M")) {
		id = COMP_19;
		*a = 1;
	} else if (!strcmp(s,"-M")) {
		id = COMP_20;
		*a = 1;
	} else if (!strcmp(s,"M+1")) {
		id = COMP_21;
		*a = 1;
	} else if (!strcmp(s,"M-1")) {
		id = COMP_22;
		*a = 1;
	} else if (!strcmp(s,"D+M")) {
		id = COMP_23;
		*a = 1;
	} else if (!strcmp(s,"D-M")) {
		id = COMP_24;
		*a = 1;
	} else if (!strcmp(s,"M-D")) {
		id = COMP_25;
		*a = 1;
	} else if (!strcmp(s,"D&M")) {
		id = COMP_26;
		*a = 1;
	} else if (!strcmp(s,"D|M")) {
		id = COMP_27;
		*a = 1;
	}
	
	return id;
}


#endif