/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#ifndef  __MAP_LOGGER_H__
#define  __MAP_LOGGER_H__

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR
} log_level;

void LOG(log_level lvl, const char *module, const char *fmt, ...);

#define EXTSVC_LOGD(fmt, ...)  LOG(LOG_LEVEL_DEBUG, "EXT_SVC", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define EXTSVC_LOGI(fmt, ...)  LOG(LOG_LEVEL_INFO, "EXT_SVC", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define EXTSVC_LOGW(fmt, ...)  LOG(LOG_LEVEL_WARN, "EXT_SVC", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define EXTSVC_LOGE(fmt, ...)  LOG(LOG_LEVEL_ERROR, "EXT_SVC", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)

#define CCSP_LOGD(fmt, ...)   LOG(LOG_LEVEL_DEBUG, "CCSP", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define CCSP_LOGI(fmt, ...)   LOG(LOG_LEVEL_INFO, "CCSP", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define CCSP_LOGW(fmt, ...)   LOG(LOG_LEVEL_WARN, "CCSP", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define CCSP_LOGE(fmt, ...)   LOG(LOG_LEVEL_ERROR, "CCSP", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)

#define PLT_LOGD(fmt, ...)    LOG(LOG_LEVEL_DEBUG, "PLT", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define PLT_LOGI(fmt, ...)    LOG(LOG_LEVEL_INFO, "PLT", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define PLT_LOGW(fmt, ...)    LOG(LOG_LEVEL_WARN, "PLT", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)
#define PLT_LOGE(fmt, ...)    LOG(LOG_LEVEL_ERROR, "PLT", "%s:%d: "fmt"\n", __func__, __LINE__, ##__VA_ARGS__)

#endif /* __MAP_LOGGER_H__ */
