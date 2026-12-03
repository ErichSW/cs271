#ifndef PARSER_H		// prevents redefinition later
#define PARSER_H
 
#include <stdio.h>		// input/output, file reading
#include <string.h>		// strings
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>	// booleans
#include <stdint.h>		// more integer types

#include "hack.h"

#define MAX_LINE_LENGTH  200
#define ALT_LINE_LENGTH  (MAX_LINE_LENGTH - 2)
#define MAX_HACK_ADDRESS  INT16_MAX
#define MAX_INSTRUCTIONS  MAX_HACK_ADDRESS

/* define new types */
typedef int16_t hack_addr;
typedef	int16_t opcode;

/* build data structure */
typedef enum instruction{
	Invalid = -1,
	A_Type, // = 0
	C_Type, // = 1
} instruction_type;

typedef struct c_instruction{
	opcode a:1;		// a-bit is effectively type int16_t
	opcode comp:7;
	opcode dest:4;
	opcode jump:4;
} c_instruction_type;

typedef struct a_instruction{
	union {
		hack_addr address;
		char *label;
	} addr;
	bool is_addr;
} a_instruction_type;

typedef struct complete_instruction{
	union {
		a_instruction_type a;
		c_instruction_type c;
	} instruct;
	instruction_type type;
} complete_instruction_type;

/** function prototypes **/
char *strip(char *s);
bool is_Atype(const char *line);	// const means read-only
bool is_Ctype(const char *line);
bool is_label(const char *line);
char *extract_label(const char *line, char *label);
void add_predefined_symbols();
bool parse_A_instruction (const char *line, a_instruction_type *instr);
void parse_C_instruction(char *line, c_instruction_type *instr);
int parse(FILE *file, complete_instruction_type *instructions);

#endif