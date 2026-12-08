#include <stdlib.h>
#include <stdio.h>


// TODO: Make the error message inside the error_catch()
// for each new error codes.
enum {
	INVALID_ARGC = -100,

	FILE_OPENING_ISSUE,
	NO_FILE_FOUND,


	MULTIPLE_FLAG_ARGV,
	NO_FLAG_FOUND,
	INVALID_FLAG,
	
};

// A struct intended to hold the names of all all files that shall be open
// thoughout the program execution
typedef struct files {
	char 	*files[10];
	int 	file_count;
}FileNames;

typedef struct error {
	int 	error_code;
	char 	*file;
} Error;

// TODO: Create 2 more functions:
//
// write_header:
// 	- This one is supossed to create the header listing all files used on write_parity.
//
// read_header:
// - This one is supossed to read the header created by the function above, so the user
// may know wich files where used.

void 	error_catch(Error e);
int 	make_parity(FileNames f);
int 	select_file(FileNames f);
int 	restore_file(FileNames f, int restoring);

// TODO: Finish the main so it 
int main(int argc, char *argv[])
{
	if (argc < 2 || argc > 10)
		error_catch((Error){INVALID_ARGC, NULL});

	FileNames files = {0};
	int restoring = 0;
	char flag = 0;

	for (int i = 1; i < argc; ++i) {
		if (argv[i][0] == '-' && !flag) {
			flag = argv[i][1];
			continue;
		}
		else if (argv[i][0] == '-' && flag) {
			error_catch((Error){MULTIPLE_FLAG_ARGV, NULL});
		}

		files.files[files.file_count] = &argv[i][0];
		++files.file_count;
	}

	switch (flag) {
		case 's':
			if (!files.files[0])
				error_catch((Error){NO_FILE_FOUND, NULL});

			make_parity(files);

			break;

		case 'r':
			restore_file(files, select_file(files));

		case 0:
			error_catch((Error){NO_FLAG_FOUND, NULL});
			break;

		default:
			error_catch((Error){INVALID_FLAG, NULL});
			break;
	}

	return 0;
}

int make_parity(struct files f)
{
	FILE *backup = fopen("backup.txt", "w");
	FILE *files[10] = {0};

	if (!backup)
		error_catch((Error){FILE_OPENING_ISSUE, "backup.txt"});

	for (int i = 0; i < f.file_count; ++i) {
		files[i] = fopen(f.files[i], "r");

		if (!files[i])
			error_catch((Error){FILE_OPENING_ISSUE, f.files[i]});
	}

	while (1) {
		int is_all_EOF = 1;
		int parity = 0;

		for (int i = 0; i < f.file_count; ++i) {
			int c = fgetc(files[i]);
			parity ^= c;


			if (c != EOF)
				is_all_EOF = 0;
		}

		if (is_all_EOF)
			break;

		fputc(parity, backup);
	}

	for (int i = 0; i < f.file_count; ++i)
		fclose(files[i]);

	fclose(backup);

	return 1;
}

int restore_file(struct files f, int restoring)
{
	FILE *restored = fopen("restored.txt", "w");
	FILE *backup = fopen("backup.txt", "r");
	FILE *files[10] = {0};

	if (!restored)
		error_catch((Error){FILE_OPENING_ISSUE, "restored.txt"});
	if (!backup)
		error_catch((Error){FILE_OPENING_ISSUE, "backup.txt"});

	for (int i = 0; i < f.file_count; ++i) {
		files[i] = fopen(f.files[i], "r");

		if (!files[i])
			error_catch((Error){FILE_OPENING_ISSUE, f.files[i]});
	}

	while (1) {
		int parity = fgetc(backup);
		int is_all_EOF = 1;

		for (int i = 0; i < f.file_count; ++i) {
			int c = fgetc(files[i]);
			parity ^= c;

			if (c != EOF)
				is_all_EOF = 0;
		}

		if (parity == EOF)
			break;

		fputc(parity, restored);

		if (is_all_EOF == 1)
			break;

	}

	for (int i = 0; i < f.file_count; ++i)
		 fclose(files[i]);

	fclose(restored);
	fclose(backup);

	return 1;
}

void error_catch(Error e)
{
	if (e.error_code == 0)
		return;

	puts(":|__--__ ERROR __--__|:");
	puts("||\n");
	puts("||\n");

	switch (e.error_code) {
		case FILE_OPENING_ISSUE:
			printf("|| %d: An error occurred when opening %s", e.error_code, e.file);
			exit(1);

		case INVALID_ARGC:
			printf("|| %d: Program received a invalid number of arguments", e.error_code);
			exit(1);
			break;
	}

	puts("||\n");
	puts("||\n");
	puts(":|__--__ ERROR __--__|:");
}

int	select_file(FileNames f)
{
	return 0;
}
