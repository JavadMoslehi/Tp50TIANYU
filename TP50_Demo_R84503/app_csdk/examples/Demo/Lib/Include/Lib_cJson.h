#ifndef _LIB_CJSON_H
#define _LIB_CJSON_H

typedef int cJSON_bool;

/* The cJSON structure: */
typedef struct cJSON
{
    /* next/prev allow you to walk array/object chains. Alternatively, use GetArraySize/GetArrayItem/GetObjectItem */
    struct cJSON *next;
    struct cJSON *prev;
    /* An array or object item will have a child pointer pointing to a chain of the items in the array/object. */
    struct cJSON *child;

    /* The type of the item, as above. */
    int type;

    /* The item's string, if type==cJSON_String  and type == cJSON_Raw */
    char *valuestring;
    /* writing to valueint is DEPRECATED, use cJSON_SetNumberValue instead */
    int valueint;
    /* The item's number, if type==cJSON_Number */
    double valuedouble;

    /* The item's name string, if this item is the child of, or is in the list of subitems of an object. */
    char *string;
} cJSON;

extern cJSON * Lib_cJSON_CreateRaw(const char *raw);
extern cJSON * Lib_cJSON_CreateArray(void);
extern cJSON * Lib_cJSON_CreateObject(void);
extern cJSON * Lib_cJSON_AddNullToObject(cJSON * const object, const char * const name);
extern cJSON * Lib_cJSON_AddTrueToObject(cJSON * const object, const char * const name);
extern cJSON * Lib_cJSON_AddFalseToObject(cJSON * const object, const char * const name);
extern cJSON * Lib_cJSON_AddBoolToObject(cJSON * const object, const char * const name, const cJSON_bool boolean);
extern cJSON * Lib_cJSON_AddNumberToObject(cJSON * const object, const char * const name, const double number);
extern cJSON * Lib_cJSON_AddStringToObject(cJSON * const object, const char * const name, const char * const string);
extern cJSON * Lib_cJSON_AddRawToObject(cJSON * const object, const char * const name, const char * const raw);
extern cJSON * Lib_cJSON_AddObjectToObject(cJSON * const object, const char * const name);
extern cJSON * Lib_cJSON_AddArrayToObject(cJSON * const object, const char * const name);
extern cJSON_bool Lib_cJSON_AddItemToArray(cJSON *array, cJSON *item);
extern cJSON_bool Lib_cJSON_AddItemToObject(cJSON *object, const char *string, cJSON *item);
extern char * Lib_cJSON_Print(const cJSON *item);
extern cJSON_bool Lib_cJSON_ReplaceItemInObject(cJSON *object,const char *string,cJSON *newitem);
extern cJSON * Lib_cJSON_CreateNull(void);
extern cJSON * Lib_cJSON_CreateTrue(void);
extern cJSON * Lib_cJSON_CreateFalse(void);
extern cJSON * Lib_cJSON_CreateBool(cJSON_bool boolean);
extern cJSON * Lib_cJSON_CreateNumber(double num);
extern cJSON * Lib_cJSON_CreateString(const char *string);
extern void Lib_cJSON_Delete(cJSON *item);
extern void Lib_cJSON_free(void *object);
extern cJSON * Lib_cJSON_Parse(const char *value);
extern cJSON * Lib_cJSON_GetObjectItem(const cJSON * const object, const char * const string);
extern int Lib_cJSON_GetArraySize(const cJSON *array);
extern cJSON * Lib_cJSON_GetArrayItem(const cJSON *array, int index);
extern char * Lib_cJSON_PrintUnformatted(const cJSON *item);
extern void Lib_cJSON_DeleteItemFromArray(cJSON *array, int which);


#endif

