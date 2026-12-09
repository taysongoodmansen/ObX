#include "head.h"
#include <ctype.h>

bool varchar(char a){
    return isalnum((unsigned char)a) || a == '_';
}

int line_number = 0;
char current_file[MX_STR];

int file_depth = 0;

void process_file(FILE* file){
    int current;
    
    char tokens[MX_GE][MX_STR];
    int token_count = 0;
    
    bool in_string = false;
    bool in_block = false;
    
    char token[MX_STR];
    strcmp(token,"");
    
    bool prev_was_varchar = false;

    while ((current = fgetc(file)) != EOF)
    {
        if (current == '\n')
        {
            line_number++;
        }

        printf("%c", current);
        
        bool split = false;
        bool include = true;
        if (current == ' '||current == '\n'||current == '\t'){
            split = true;
            include = false;
        }
        if (varchar(current)){
            split = !prev_was_varchar;
            prev_was_varchar = true;
        }
        else{
            split = true;
            prev_was_varchar = false;
        }
        
        if (split){
            if (strcmp(token,"")&&strcmp(token," ")&&strcmp(token,"\t")){
                strcpy(tokens[token_count],token);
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
    }
    if (strcmp(token,"")){
        if (strcmp(token,"")&&strcmp(token," ")&&strcmp(token,"\t")){
            strcpy(tokens[token_count],token);
            token_count++;
            strcpy(token,"");
        }
    }
    for (int i = 0;i<token_count;i++){
        printf("\n%d: %s",i,tokens[i]);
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