#include "head.h"
#include <stdlib.h>
#include <stdarg.h>

void return_error(const char *format, ...) {

	char error[512];
	va_list args;
	va_start(args, format);
	vsnprintf(error, sizeof(error), format, args);
	va_end(args);

	printf("\n⚠ ObX Error ⚠:\n  Line: %d | File: %s\n  %s\n",line_number,current_file,error);
	
    exit(1);
}

void return_warning(const char *format, ...) {

	char warning[512];
	va_list args;
	va_start(args, format);
	vsnprintf(warning, sizeof(warning), format, args);
	va_end(args);

	printf("\n⚠ObX Warning⚠:\n  Line:%d | File: %s\n  %s\n",line_number,current_file,warning);

	char input[16];
	printf("Would you like to continue (y/N)\nContinuing may have unexpected behavior >> ");
	scanf("%15s", input);
	printf("\n");

	if (input[0] != 'y' && input[0] != 'Y') {
		exit(1);
	}

}

void return_notice(const char *format, ...) {

	char notice[512];
	va_list args;
	va_start(args, format);
	vsnprintf(notice, sizeof(notice), format, args);
	va_end(args);

	printf("\n⚠ObX Notice⚠:\n  Line:%d | File: %s\n  %s\n",line_number,current_file,notice);
}
