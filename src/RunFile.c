#include "head.h"
#include <ctype.h>

bool varchar(char a){
    return isalnum((unsigned char)a) || a == '_';
}

int line_number = 0;
char current_file[MX_STR];

int file_depth = 0;
//== != >= <= ** // !> ->
bool symbol_split(char *token, char current){
    int token_len = strlen(token);
    if (current == '.'){
        if (token_len > 0&&token[token_len-1]!='.'){
            return false;
        }
        else{
            return_error("A '.' was given nothing to access");
        }
    }
    if (token_len == 1){
        char prev = token[0];
        if (current == '='&&(prev == '='||prev=='!'||prev=='>'||prev=='<'||prev=='+'||prev=='-'||prev=='*'||prev=='/')){
            return false;
        }
        if (current == '>'&&(prev=='!'||prev=='-')){
            return false;
        }
        if (prev == '*'||current=='*'){
            return false;
        }
        if (prev == '/'||current=='/'){
            return false;
        }
        return true;
    }
    return true;
}

void process_file(FILE* file){
    int current;
    
    char Rtokens[MX_GE][MX_STR];
    int token_count = 0;
    
    bool in_string = false;
    bool in_block = false;
    bool in_parenthesis = false;
    bool in_comment = false;
    
    char token[MX_STR];
    strcmp(token,"");
    
    bool prev_was_varchar = false;

    while ((current = fgetc(file)) != EOF)
    {

        printf("%c", current);
        
        bool split = false;
        bool include = true;
        if (!in_string){
            if (current == ' '||current == '\n'||current == '\t'){
                split = true;
                include = false;
            }
            if (varchar(current)){
                split = !prev_was_varchar;
                prev_was_varchar = true;
            }
            else{
                split = symbol_split(token,current);
                prev_was_varchar = (current == '.');
            }
        }
        if (current == '"'){
            in_string = !in_string;
        }
        if (split){
            if (strcmp(token,"")&&strcmp(token," ")&&strcmp(token,"\t")){
                strcpy(Rtokens[token_count],token);
                token_count++;
                strcpy(token,"");
            }
        }
        if (include){
            char tmp[2];
            tmp[0] = (char)current;
            tmp[1] = '\0';
            strcat(token,tmp);
        }
        if (current == '\n')
        {
            process_Rtokens(Rtokens,token_count);
            token_count = 0;
            line_number++;
        }
    }
    if (strcmp(token,"")){
        if (strcmp(token,"")&&strcmp(token," ")&&strcmp(token,"\t")){
            strcpy(Rtokens[token_count],token);
            token_count++;
            strcpy(token,"");
        }
    }
    if (token_count>0){
        process_Rtokens(Rtokens,token_count);
        token_count = 0;
    }

    fclose(file);
}

int run_file(char* filename){
    printf("running\n");
    
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        return_error("Could not open %s",filename);
        return 1;
    }
    if (file_depth == MAX_FILE_DEPTH){
        return_error("Reached max file depth, possible loop");
    }
    file_depth++;
    strcpy(current_file,filename);
    line_number = 1;
    
    process_file(file);
    
    return 0;
}