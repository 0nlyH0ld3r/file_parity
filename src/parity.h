#include <stdio.h>

// TODO: Make the error message inside the error_catch() for each new error codes.
enum {
	INVALID_ARGC = -100,

	FILE_OPENING_ISSUE,
	NO_FILE_FOUND,


	MULTIPLE_FLAG_ARGV,
	NO_FLAG_FOUND,
	INVALID_FLAG,
	
};

// A struct intended to hold the names of all all files that shall be open thoughout
// the program execution and the number of these files.
typedef struct files {
	char 	*files[10];
	int 	file_count;
}FileNames;

// MISC FUNCTION

void error_catch(int error_code, char *file);

// CALCULATING AND WRITING THE PARITY TO A FILE

int 	make_parity(FileNames f);
void 	write_header(FILE *file);

// RESTORING THE SELECTED FILE

void 	read_header(FILE *file);
int 	select_file(FileNames f);
int 	restore_file(FileNames f, int restoring);
