#include "head.h"

const char* ObXValueType_DebugPrint[] = {"Null","Int","Float","String","Object","Collection","Code","Event","Boolean"};

ObXValue create_ObXValue(const char* token){
    ObXValueType type = V_Null;
    int comp = composition_type(token);
    printf("Creating ObXValue\n");
    printf("Comp: %d\n",comp);
    if (comp==0){
        type = V_Str;
    }
    else if (comp==1){
        if (strchr(token,'.')){
            type = V_Flo;
        }
        else{
            type = V_Int;
        }
    }
    else{
        type = V_Bol;
    }
    printf("Val Type: %s\n",ObXValueType_DebugPrint[type]);
}