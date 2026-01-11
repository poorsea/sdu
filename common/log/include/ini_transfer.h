#ifndef __INI_TRANSFER_H__
#define __INI_TRANSFER_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef enum INI_DATA_TYPE_E_ {
    SECTION_NAME = 0,
    INI_STRING,    
    INI_INT,
    INI_DOUBLE,
    INI_BOOLEAN,
}INI_DATA_TYPE_E;


typedef struct ini_data_elem_s {
    const char* key;
    INI_DATA_TYPE_E type;
    void* val;
} ini_data_elem_t;


int LoadIniFileData(const char* filePath, ini_data_elem_t* data);
int SaveIniFileData(const char* filePath, ini_data_elem_t* data);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */


#endif /* End of #ifndef __JSON_TRANSFER_H__ */


