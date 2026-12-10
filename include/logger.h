#ifndef LOGGER_H
#define LOGGER_H
#include "common.h"

typedef enum { LOG_INFO, LOG_WARN, LOG_ERROR } log_level_t;

status_t logger_init(const char *path);
void     logger_log(log_level_t lvl, const char *modulo, status_t code, const char *msg);
void     logger_close(void);

#endif
