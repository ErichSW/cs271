#include "parser.h"
#include "symtable.h"
#include "error.h"
#include "hack.h"

/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */
char *strip(char *s){	
	
	int i = 0;
	for (char *s2 = s; *s2 != '\0'; s2++) {
		if (*s2 == '/' && *(s2+1) == '/') { // ignore comments
			break;
		} else if (!isspace((unsigned char) *s2)) {	// if current char is not whitespace
			s[i++] = *s2;
		} 
	}
	s[i] = '\0';							// set ith index of s to be \0
	
    return s;
}

/* Function: is_Atype
 * ------------
 * determine if line is an Assembly A-type instruction
 *
 * return: 1 or 0
 */
bool is_Atype(const char *line) {
	
	if (line[0] == '@') {
		return true;
	}
	return false;
}

/* Function: is_Ctype
 * ------------
 * determine if line is an Assembly C-type instruction
 *
 * return: 1 or 0
 */
bool is_Ctype(const char *line) {
	
	char Ctype[] = "ADM0";					// make list array of all possible starting values
	int i = 0;								// cycle through list until match is found
	while (i < strlen(Ctype)) {
		if (line[0] == Ctype[i]) {
			return true;
		}
		i++;
	}
	return false;
}

/* Function: is_label
 * ------------
 * determine if line is an Assembly label
 * 
 * return: 1 or 0
 */
bool is_label(const char *line) {
	
	if (line[0] == '(' 						// check if first char '(' and last char ')'
	&& line[strlen(line)-1] == ')') {		// use strlen() -1 to find last position in line
		return true;
	}
	return false;
}

/* Function: extract_label
 * -------------
 * extract label name from parentheses
 *
 */
char *extract_label(const char *line, char *label) {

	// label is line without front and back parentheses
	int label_pos = 0;
	int line_pos = 1;
	int len = strlen(line);
	
	while (len-1 > line_pos) {
		label[label_pos] = line[line_pos];
		label_pos++;
		line_pos++;
	}
	label[label_pos] = '\0';
	
	return label;
}

/* Function: add_predefined_symbols
 * -------------
 * add special hack symbols into hash table
 *
 * return nothing (pass by reference)
 */
void add_predefined_symbols() {
	for (int i =0; i < NUM_PREDEFINED_SYMBOLS; i++) {	// 23 loops
		struct predefined_symbol sym = predefined_symbols[i];
		symtable_insert (sym.name, sym.address);
	}
	
}

/* Function: parse_A_instruction
 * -------------
 * fill up an "a_instruction" with the contents of "line"
 *
 * return boolean pass or fail
 */
bool parse_A_instruction (const char *line, a_instruction_type *instr) {
	
	char *s = malloc(strlen(line));
		
	strcpy(s, line +1);			// skip @ character
	char *s_end = NULL;
	long result = strtol(s, &s_end, 10);	// string-to-long base 10
	
	if (*s == *s_end) {			// case 1: string (valid label)
		instr->addr.label = malloc(strlen(line));
		instr->addr.label = s;
		instr->is_addr = false;		// is a label
	} else if (*s_end != 0) {	// case 2: letters and numbers (invalid)
		return false;
	} else {						// if number
		instr->addr.address = result;
		instr->is_addr = true;	// case 3: number (valid address)
	}
	return true;
}

/* Function: parse_C_instruction
 * -------------
 * fill up a "c_instruction" with the contents of "line"
 *
 * return nothing (pass by reference)
 */
void parse_C_instruction(char *line, c_instruction_type *instr) {
	
	// split line by semicolon: e.g. "D=M+1;JGE" -> "D=M+1" and "JGE"
	// split subline by equals: e.g. "D=M+1" -> "D" and "M+1"
	
	char *temp = strtok(line, ";");			// temp = everything before ';' (or the whole line if there's no ';')
	char *jump_string = strtok(NULL, ";");
	char *dest_string = strtok(temp, "=");	// split temp on '='
	char *comp_string = strtok(NULL, "=");

	if (comp_string == NULL) {				// If no '=', whole temp is computation
		comp_string = dest_string;
		dest_string = NULL;
	}
	
	int a_bit = 0;	// default
	
	instr->dest = str_to_destid(dest_string);
	instr->comp = str_to_compid(comp_string, &a_bit);
	instr->jump = str_to_jumpid(jump_string);
	instr->a = a_bit;
}

/****************************/

/** Primary Function: parser
 * -------------
 * iterate each line in the file and strip whitespace and comments. 
 *
 * file: pointer to FILE to parse
 *
 * returns: int stating number of instructions
 **/
int parse(FILE *file, complete_instruction_type *instructions) {
	
	char line[MAX_LINE_LENGTH];
	char label[MAX_LINE_LENGTH];
	unsigned int line_num = 0;
	unsigned int instr_num = 0;
	complete_instruction_type instr;
	
	add_predefined_symbols();
	
	while (fgets(line, sizeof(line), file)) {
		line_num++;

		if (instr_num > MAX_INSTRUCTIONS) {
			exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1);
		}

		strip(line);

		// Label handling
		if (is_label(line)) {
			extract_label(line, label);
			strcpy(line, label);                       // for error messages

			if (!isalpha((unsigned char)label[0])) {
				exit_program(EXIT_INVALID_LABEL, line_num, line);
			}
			if (symtable_find(label) != NULL) {
				exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, line);
			}

			symtable_insert(label, instr_num);         // address of NEXT instruction

		} else if (*line != '\0') {
			//char inst_type;
			
			// A-Type instruction handling
			if (is_Atype(line)) {
				//inst_type = 'A';
				if (!parse_A_instruction(line, &instr.instruct.a)) {
					exit_program(EXIT_INVALID_A_INSTR, line_num, line);
				}
				instr.type = A_Type;
				
				if (instr.instruct.a.is_addr == true) {
					printf("A: %d\n", instr.instruct.a.addr.address);
				} else {
					printf("A: %s\n", instr.instruct.a.addr.label);
				}
			
			// C-Type instruction handling
			} else if (is_Ctype(line)) {
				//inst_type = 'C';
				
				char tmp_line[MAX_LINE_LENGTH];
				strcpy(tmp_line, line);
				parse_C_instruction(tmp_line, &instr.instruct.c);
				
				if (instr.instruct.c.dest == -1) {
					exit_program(EXIT_INVALID_C_DEST, line_num, line);
				}
				if (instr.instruct.c.comp == -1) {
					exit_program(EXIT_INVALID_C_COMP, line_num, line);
				}
				if (instr.instruct.c.jump == -1) {
					exit_program(EXIT_INVALID_C_JUMP, line_num, line);
				}
				instr.type = C_Type;
				
				printf("C: d=%d, c=%d, j=%d\n", 
					instr.instruct.c.dest,
					instr.instruct.c.comp,
					instr.instruct.c.jump);
			} else {
				//inst_type = '\0';
			}
			
			instructions[instr_num++] = instr;
		}
	}
	
	return instr_num;
}
