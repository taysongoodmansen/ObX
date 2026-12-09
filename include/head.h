#ifndef general
#define general

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

//constants
#define MAX_FILE_DEPTH 32

#define MX_GE 128 // general purpose, like max tokens per execution
#define MX_VS 128 //max variables
#define MX_STR 128 //max string length
//

#endif
#ifndef RunFile
#define RunFile
int run_file(char* filename);
extern int line_number;
extern char current_file[MX_STR];
#endif
#ifndef Errors
#define Errors
void return_error(const char *format, ...);
void return_warning(const char *format, ...);
void return_notice(const char *format, ...);
#endif