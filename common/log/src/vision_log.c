#define _GNU_SOURCE         /* See feature_test_macros(7) */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <stdarg.h>
#include <dirent.h>
#include <sys/time.h>
#include <time.h>
#include <sys/types.h>
#include "time_utils.h"
#include "ini_transfer.h"
//#include "vision_service.h"
#include "vision_log.h"
#include "ringbuf.h"
#include <errno.h>
#include <pthread.h>

typedef struct{
	int logFd;
	int running;
	pthread_t logThread;
	pthread_mutex_t logMutex;
	unsigned long long timeBase;
	au_vision_log_setting logSetting;
	ringbuf_hd ringBuf;
}vision_log_context;

static vision_log_context logContext;

static vision_log_context* get_vision_log_context()
{
	return &logContext;
}

static char gs_latest_log_file_name[256]  = {0};

#define MICROFTP_CONFIG_FILE  "./etc/ChannelManager.cfg"

int LogServiceControlLog(log_module_id log_module, au_vision_loglevel dwLogLevel, const char *sFileName, const char * sFunName, int dwLine, const char *fmt, ...)
{
	va_list tArgs;
	char prefix[256] = {0};
	char content[1024] = {0};
	char textBuffer[2048] = {0};
	int dwRet = 0, pos = 0;
	//unsigned long long qwCurrentTime;
	vision_log_context* pContext = get_vision_log_context();
    struct tm*      tp={0};
    char            ls_date[30]={0};
    time_t          lst_time;

    //log_module is for future add

	if(dwLogLevel > pContext->logSetting.LogLevel)
	{
		return dwRet;
	}

    /*
	if(VISION_LOG_FLAG_TIMESTAMP & pContext->logSetting.LogFlag)
	{
		//qwCurrentTime = get_time() - qwTimeBase;
		qwCurrentTime = get_time();
	}
	*/

    //get time
    //gettimeofday(&tv, NULL);
    time(&lst_time);

    tp = localtime(&lst_time);

	va_start(tArgs, fmt);

    //only get the file name
    if(strrchr(sFileName,'/') != NULL)
    {
        sFileName=strrchr(sFileName,'/')+1;
    }

	if((VISION_LOG_TYPE_PRINT == pContext->logSetting.LogType) || (VISION_LOG_TYPE_ALL == pContext->logSetting.LogType) || (VISION_LOG_LEVEL_EMERGENCY == dwLogLevel))
	{
		if(VISION_LOG_FLAG_TIMESTAMP & pContext->logSetting.LogFlag)
		{
			//printf("[%d.%03d]", qwCurrentTime / 1000, qwCurrentTime % 1000);
            strftime(ls_date, sizeof(ls_date), "%Y-%M-%D %H:%M:%S ", tp);
			printf("[%s]", ls_date);
		}

		if((VISION_LOG_FLAG_FILE & pContext->logSetting.LogFlag) && (NULL != sFileName))
		{
			printf("[%s]", sFileName);
		}

		if(VISION_LOG_FLAG_LINE & pContext->logSetting.LogFlag)
		{
			printf("[%d]", dwLine);
		}

		if((VISION_LOG_FLAG_FUNC& pContext->logSetting.LogFlag) && (NULL != sFileName))
		{
			printf("[%s]", sFunName);
		}

		if(0 != pContext->logSetting.LogFlag)
		{
			printf(":\n");
		}

		dwRet = vprintf(fmt, tArgs);

	}

	if(((VISION_LOG_TYPE_FILE== pContext->logSetting.LogType) || (VISION_LOG_TYPE_ALL == pContext->logSetting.LogType)))
	{

		if(VISION_LOG_FLAG_TIMESTAMP & pContext->logSetting.LogFlag)
		{
			//sprintf(prefix, "[%d.%03d]", qwCurrentTime / 1000, qwCurrentTime % 1000);
            strftime(prefix, sizeof(prefix), "%Y-%m-%d %H:%M:%S ", tp);
		}

		if((VISION_LOG_FLAG_FILE & pContext->logSetting.LogFlag) && (NULL != sFileName))
		{
			sprintf(prefix+strlen(prefix), "[%s]", sFileName);
		}

		if(VISION_LOG_FLAG_LINE & pContext->logSetting.LogFlag)
		{
			sprintf(prefix+strlen(prefix), "[%d]", dwLine);
		}

		if((VISION_LOG_FLAG_FUNC& pContext->logSetting.LogFlag) && (NULL != sFileName))
		{
			sprintf(prefix+strlen(prefix), "[%s]", sFunName);
		}

		if(0 != pContext->logSetting.LogFlag && (VISION_LOG_FLAG_TIMESTAMP & pContext->logSetting.LogFlag) == 0)
		{
			sprintf(prefix, ":\n");
		}

		vsprintf(content, fmt, tArgs);

		pos = snprintf(textBuffer, 2048, "%s%s\n", prefix, content);
		pthread_mutex_lock(&pContext->logMutex);
		dwRet = control_log_send_data_to_ring_buf(pContext->ringBuf, textBuffer, pos + 1);
		pthread_mutex_unlock(&pContext->logMutex);
	}

	va_end(tArgs);
	return dwRet;
}

static int DirScanPatternFile(const char* directory, const char* pattern)
{
	int ret = 0;
	DIR* dir = opendir(directory);
    if (NULL == dir) {
        return ret;
    }
    struct dirent * file;
    while ((file = readdir(dir)) != NULL) {
        if(strcmp(file->d_name, ".") == 0
           || strcmp(file->d_name, "..") == 0
           || DT_DIR == file->d_type) {
            continue;
        }

        if(strncmp(file->d_name, pattern, strlen(pattern)) == 0){
			ret = 1;
        }
    }

    closedir(dir);
    return ret;
}

static int DelPatternFile(const char* directory, const char* pattern)
{
	int ret = 0;
	char filename[256] = {0};
	DIR* dir = opendir(directory);
    if (NULL == dir) {
        return ret;
    }
    struct dirent * file;
    while ((file = readdir(dir)) != NULL) {
        if(strcmp(file->d_name, ".") == 0
           || strcmp(file->d_name, "..") == 0
           || DT_DIR == file->d_type) {
            continue;
        }

        if(strncmp(file->d_name, pattern, strlen(pattern)) == 0){
			sprintf(filename, "%s%s", directory, file->d_name);
			ret = 1;
			break;
        }
    }

    closedir(dir);
	if(ret){
		remove(filename);
	}
    return ret;
}

static int LoadControlLogSetting(const char *pConfigFile, au_vision_log_setting *pSetting)
{
	//uint8_t filename_enable = 0 ,funcname_enable = 0,line_enable = 0,timestamp_enable = 0;
	char filePattern[256]   = {0};
	char sLogFileName[256]  = {0};
	char sLogPath[128]      = {0};
	char sShellPathCmd[128] = {0};
	int status;

	//int fdLog = -1;
	int i = 0;
	vision_log_context* pContext = get_vision_log_context();

	if (NULL == pConfigFile || NULL == pSetting)
	{
		return -1;
	}

    //init log type to VISION_LOG_TYPE_COUNT
    pSetting->LogType = VISION_LOG_TYPE_COUNT;

    // get the log path, current refer below folder:
	if(0 == access("/data/log/", F_OK))
    {
        strcpy(sLogPath,"/data/log/ChannelManager/");
    }
    else
    {
        //return -1 if "/mnt/log/" or "/data/log/" not exist, means new platform, return -1 will not lead to running error
        return -1;
    }

    if(access(sLogPath, F_OK) != 0)
    {
        //create the log folder if needed
        sprintf(sShellPathCmd, "mkdir -p %s", sLogPath);
        status = system(sShellPathCmd);
		if (status != 0) {
			return -1;
		}
    }

    pSetting->LogLevel = VISION_LOG_LEVEL_DBG;
    pSetting->LogType = VISION_LOG_TYPE_FILE;

	if (pSetting->LogLevel <= VISION_LOG_LEVEL_EMERGENCY || pSetting->LogLevel > VISION_LOG_LEVEL_DBG)
	{
		pSetting->LogLevel = VISION_LOG_LEVEL_EMERGENCY;

		return -1;
	}

	if (pSetting->LogType <= VISION_LOG_TYPE_NONE || pSetting->LogType > VISION_LOG_TYPE_ALL)
	{
		pSetting->LogType = VISION_LOG_TYPE_NONE;
		return -1;
	}

    pSetting->LogFlag = VISION_LOG_FLAG_TIMESTAMP
                        + VISION_LOG_FLAG_FILE
                        + VISION_LOG_FLAG_FUNC
                        + VISION_LOG_FLAG_LINE ;

    for(i = 0; i < SDU_LOG_FILE_COUNT; i++)
    {
        memset(filePattern, 0, 256);
        sprintf(filePattern, "%s%d.log", pSetting->LogFile, i);
        if(DirScanPatternFile(sLogPath, filePattern) == 0 || i == SDU_LOG_FILE_COUNT - 1)
        {
            sprintf(sLogFileName, "%s%s%d.log",sLogPath, pSetting->LogFile, i);

            //set the latest log file name
            sprintf(gs_latest_log_file_name, "%s%d.log", pSetting->LogFile, i);

            break;
        }
    }

    //open the log file
    pContext->logFd = open(sLogFileName, O_CREAT | O_RDWR, 0666);

    memset(filePattern, 0, 256);
    sprintf(filePattern, "%s%d.log", pSetting->LogFile, i == SDU_LOG_FILE_COUNT - 1 ? 0 : i + 1);
    DelPatternFile(sLogPath, filePattern);

	return 0;
}

static int ringbuf_data_restore_cb(struct buf_data_s* obj, void* ctx)
{
    vision_log_context* pContext = (vision_log_context*)ctx;

	dprintf(pContext->logFd, "%s", obj->data);
    return obj->total_len - sizeof(struct buf_data_s);
}

static void * VisionLogProc(void *arg)
{
	vision_log_context* pContext = (vision_log_context*)arg;
	while(pContext->running)
	{
		pthread_mutex_lock(&pContext->logMutex);
		control_log_get_ring_buf_data(pContext->ringBuf, ringbuf_data_restore_cb, pContext);
		pthread_mutex_unlock(&pContext->logMutex);
		usleep(5*1000);
	}
	return NULL;
}

int LogServiceControlLogInit(const char* log_filename)
{
	vision_log_context* pContext = get_vision_log_context();

    if((log_filename == NULL) || (strlen(log_filename) == 0))
    {
        return -1;
    }

	/* 128KB 内存 */
	struct ring_buf_info_s bufInfo = {128 * 1024, 0};
	memset(pContext, 0, sizeof(vision_log_context));
	pContext->ringBuf = control_log_create_ringbuf(&bufInfo);
	if(!pContext->ringBuf){
		return -1;
	}
	pthread_mutex_init(&pContext->logMutex, NULL);
	pContext->running = 1;
	pContext->logFd = -1;
	pContext->timeBase = get_time();

    memcpy(&pContext->logSetting.LogFile, log_filename, strlen(log_filename));

	LoadControlLogSetting(MICROFTP_CONFIG_FILE, &pContext->logSetting);

	//VisionThreadCreate(&pContext->logThread, 40, 0, "VisionLog", VisionLogProc, pContext);
    pthread_create(&pContext->logThread, NULL, VisionLogProc, (void*)pContext);

	return 0;
}

int LogServiceControlLogGetLatestLogFileName(char* log_file_name)
{
    if(strlen(gs_latest_log_file_name) == 0)
    {
        return -1;
    }

    strcpy(log_file_name, gs_latest_log_file_name);

    return 0;
}

/*
static int ControlLogDeinit(void)
{
	vision_log_context* pContext = get_vision_log_context();
	if(pContext->running){
		pContext->running = 0;
		pthread_join(pContext->logThread, NULL);
		if(pContext->logFd > 0){
			close(pContext->logFd);
		}
		control_log_destroy_ringbuf(pContext->ringBuf);
		pthread_mutex_destroy(&pContext->logMutex);
	}

    return 0;
}
*/
