#include <string.h>
#include "ini_transfer.h"
#include "iniparser.h"
//#include "common.h"


#define DEFINT   (-9653)
#define DBG(fmt, args...) printf("[%s-%s()-%d]" fmt, __FILE__, __FUNCTION__, __LINE__, ##args)


int LoadIniFileData(const char* filePath, ini_data_elem_t* data)
{
    dictionary * dict = iniparser_load(filePath);
    if (NULL == dict) {
        DBG("iniparser_load: %s failed\n", filePath);
        return -1;
    }
    int ret = 0;
    int i = 0;
    for (i = 0; data[i].key != NULL; ++i) {
        switch(data[i].type) {
            case SECTION_NAME:
                break;
            case INI_STRING: {
                const char* strTmp = NULL;
                strTmp = iniparser_getstring(dict, data[i].key, NULL);
                if (NULL == strTmp) {
                    ++ret;
                } else {
                    memcpy(data[i].val, strTmp, strlen(strTmp) + 1);
                }
                break;
            }
            case INI_INT: {
                int tmep = 0;
                tmep = iniparser_getint(dict, data[i].key, DEFINT);
                if (tmep == DEFINT) {
                    //DBG("iniparser_getint : %s failed\n", data[i].key);
                    ++ret;
                } else {
                    *((int*)data[i].val) = tmep;
                }
                break;
            }
            case INI_DOUBLE: {
                double tmep = 0.0;
                tmep = iniparser_getdouble(dict, data[i].key, DEFINT);
                if (tmep - DEFINT > -0.001 && tmep - DEFINT < 0.001) {
                    ++ret;
                } else {
                    *((double*)data[i].val) = tmep;
                }
                break;
            }
            case INI_BOOLEAN: {
                int tmep = 0;
                tmep = iniparser_getboolean(dict, data[i].key, DEFINT);
                if (tmep == DEFINT) {
                    ++ret;
                } else {
                    *((int*)data[i].val) = tmep;
                }
                break;
            }
            default:
                DBG("not support data type: %d\n", data[i].type);
                break;
        }
    }
    iniparser_freedict(dict);

    return ret;
}

int SaveIniFileData(const char* filePath, ini_data_elem_t* data)
{
    dictionary *ini = iniparser_load(filePath);
    if (!ini) {
        DBG("iniparser_load fail.\n");
        return -1;
    }
    char strbuf[32];
    FILE * fd = NULL;
    int i = 0;
    for (i = 0; data[i].key != NULL; ++i) {
        switch(data[i].type) {
            case SECTION_NAME: {
                if (iniparser_set(ini, data[i].key, NULL) != 0) {
                    DBG("iniparser_set section name %s fail.\n", data[i].key);
                    goto FAILED_EXIT;
                }
                break;
            }
            case INI_STRING: {
                if (iniparser_set(ini, data[i].key, data[i].val) != 0) {
                    DBG("iniparser_set %s fail.\n", data[i].key);
                    goto FAILED_EXIT;
                }
                break;
            }
            case INI_INT:
            case INI_BOOLEAN: {
                sprintf(strbuf, "%d", *(int*)(data[i].val));
                if (iniparser_set(ini, data[i].key, strbuf) != 0) {
                    DBG("iniparser_set %s fail.\n", data[i].key);
                    goto FAILED_EXIT;
                }
                break;
            }
            case INI_DOUBLE: {
                sprintf(strbuf, "%f", *(double*)(data[i].val));
                if (iniparser_set(ini, data[i].key, strbuf) != 0) {
                    DBG("iniparser_set %s fail.\n", data[i].key);
                    goto FAILED_EXIT;
                }
                break;
            }
            default:
                DBG("not support data type: %d\n", data[i].type);
                break;
        }
    }

    fd = fopen(filePath, "w");
    if (fd == NULL) {
        DBG("fopen : %s fail.\n", filePath);
        goto FAILED_EXIT;
    }
    iniparser_dump_ini(ini, fd);

    fflush(fd);
    fclose(fd);
    iniparser_freedict(ini);
    return 0;

FAILED_EXIT:
    iniparser_freedict(ini);
    return -1;

}

