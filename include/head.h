#ifndef general
#define general

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// Constants
#define MAX_FILE_DEPTH 32

#define MX_GE 128 // General purpose, like max tokens per execution
#define MX_VS 128 // Max variables
#define MX_STR 128 // Max string length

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


#ifndef ObXValues
#define ObXValues

// Forward declarations
typedef struct ObXCollection ObXCollection;
typedef struct ObXEvent ObXEvent;
typedef struct ObXObject ObXObject;
typedef struct ObXCode ObXCode;

// Value types
typedef enum {
    T_Null,
    T_Int,
    T_Flo,
    T_Str,
    T_Obj,
    T_Col,
    T_Cod,
    T_Ev,
    T_Bol
} ObXValueType;

// ObXValue
typedef struct ObXValue {
    ObXValueType Type;

    union {
        int integer;
        double floating;
        char* string;
        bool boolean;

        ObXEvent* event;
        ObXObject* object;
        ObXCollection* collection;
        ObXCode* code;

    } value;

} ObXValue;

#endif


#ifndef Tokens
#define Tokens

typedef enum {
    T_Var,
    T_Val,
    T_Del,
    T_Dict,
    T_Op,
    T_Eq,
    T_Met,
    T_Sep
} ObXTokenType;

typedef struct {
    ObXTokenType Type;
    char* Value;
    ObXValue* OBV;
} ObXToken;

void process_Rtokens(char Rtokens[][MX_STR], int token_count);

#endif


#ifndef Variables
#define Variables

#endif