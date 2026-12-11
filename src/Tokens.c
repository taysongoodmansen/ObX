#include "head.h"

#include <ctype.h>

const char* ObXTokenType_DebugPrint[] = {"Variable","Value","Delimitier","Dictator","Operator","Equals","Metadata","Seperator"};

int composition_type(const char *token) {
    int len = strlen(token);
    int pc = 0 ;
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)token[i];
        if (c=='.'){
            pc++;
            if (pc>1){
                return 2;
            }
            continue;
        }
        if (isalpha(c)) {
            return 2;
        } else if (!isdigit(c)) {
            return 0;
        }
    }
    return 1;
}

void process_Rtokens(char Rtokens[][MX_STR],int token_count){
    if (token_count == 0){
        return;
    }
    printf("\ntokens:\n");
    int dict_count = 0;
    char dict_full[MX_STR];
    strcpy(dict_full,"");
    for (int i = 0;i<token_count;i++){
        printf("%d: %s\n",i,Rtokens[i]);
        char token[MX_STR];
        strcpy(token,Rtokens[i]);
        ObXTokenType type = T_Var;
        bool include = true;
        if (dict_count > 0){
            if (dict_count == 1){
                type = T_Dict;
                strcpy(Rtokens[i],dict_full);
                strcpy(dict_full,"");
            }
            else{
                include = false;
            }
            dict_count--;
        }
        else if (i>0&&Rtokens[i-1][0]=='@'){
            type = T_Met;
        }
        else if (token[1] == '\0' && strchr("(){}[]", token[0]) != NULL) {
            type = T_Del;
        }
        else if (token[0]=='"'){
            type = T_Val;
        }
        else{
            int comp = composition_type(token);
            if (comp == 0){
                if (token[0]=='='||token[1]=='='){
                    type = T_Eq;
                }
                else if (token[0]==','||token[0]==':'){
                    type = T_Sep;
                }
                else if (token[0]=='<'&&token[1]=='\0'){
                    for(int tmp = i + 1;tmp < token_count;tmp++){
                        if (Rtokens[tmp][0]=='>'&&Rtokens[tmp][1]=='\0'&&Rtokens[tmp+1][0]=='{'){
                            include = false;
                            dict_count = tmp-i;
                            break;
                        }
                    }
                }
                else if (token[0]=='@'){
                    include = false;
                }
                else{type = T_Op;}
            }
            else if (comp == 1){
                type = T_Val;
            }
            else if (comp == 2){
                if (strcmp(token,"True")==0||strcmp(token,"False")==0){
                    type = T_Val;
                }
                else {type = T_Var;}
            }
        }
        if (include){
            printf("type: %s\n",ObXTokenType_DebugPrint[type]);
            if (type == T_Val){
                create_ObXValue(token);
            }
        }
        else{printf("Ignore\n");}
    }
    printf("\n-- ");
}