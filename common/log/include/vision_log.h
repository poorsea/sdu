#ifndef _SDU_VISION_LOG
#define _SDU_VISION_LOG

#include "common_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* Begin of #ifdef __cplusplus */

#define SDU_LOG_FILE_COUNT		(10)

#define VISION_LOG_FLAG_TIMESTAMP 1
#define VISION_LOG_FLAG_FILE (1<<1)
#define VISION_LOG_FLAG_FUNC (1<<2)
#define VISION_LOG_FLAG_LINE (1<<3)

typedef enum au_vision_loglevel_
{
	VISION_LOG_LEVEL_EMERGENCY =0,
	VISION_LOG_LEVEL_ERROR,
	VISION_LOG_LEVEL_WARN,
	VISION_LOG_LEVEL_INFO,
	VISION_LOG_LEVEL_DBG,
	VISION_LOG_LEVEL_COUNT,
}au_vision_loglevel;

#define LOG_LEVEL_EMERGENCY     VISION_LOG_LEVEL_EMERGENCY
#define LOG_LEVEL_ERROR         VISION_LOG_LEVEL_ERROR
#define LOG_LEVEL_WARN          VISION_LOG_LEVEL_WARN
#define LOG_LEVEL_INFO          VISION_LOG_LEVEL_INFO
#define LOG_LEVEL_DBG           VISION_LOG_LEVEL_DBG
#define LOG_LEVEL_COUNT         VISION_LOG_LEVEL_COUNT

typedef enum au_vision_logtype_
{
	VISION_LOG_TYPE_NONE =0,
	VISION_LOG_TYPE_FILE,
	VISION_LOG_TYPE_PRINT,
	VISION_LOG_TYPE_ALL,
	VISION_LOG_TYPE_COUNT,
}au_vision_logtype;

typedef enum log_module_id_
{
    MODULE_LOG   = 0,
    MODULE_SDU_VISION   ,
    MODULE_MSG_ROUTE  ,
    MODULE_COUNT   ,

}log_module_id;

#define VISION_CONTROL_LOG_FILE "/data/log/"

typedef struct au_vision_log_setting_
{
	au_vision_loglevel LogLevel;
	au_vision_logtype LogType;
    char           LogFile[128];
	uint32_t       LogFlag;

}au_vision_log_setting;

int LogServiceControlLog(log_module_id log_module, au_vision_loglevel dwLogLevel, const char *sFileName, const char * sFunName, int dwLine, const char *fmt, ...);

int LogServiceControlLogInit(const char* log_filename);

int LogServiceControlLogGetLatestLogFileName(char* log_file_name);

//int ControlLogDeinit(void);

//#define VISION_CONTROL_LOG(module, level, fmt, args...) ControlLog(module, level, __FILE__, __FUNCTION__, __LINE__, fmt, ##args)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
