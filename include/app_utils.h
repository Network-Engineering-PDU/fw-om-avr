/**
 * @file app_utils.h
 *
 * @brief App utils header
 *
 * @version v0.0.0
 *
 */

#ifndef APP_UTILS_H__
#define APP_UTILS_H__

#include <stdint.h>

typedef enum {
	SUCCESS = 0,
	ERR_NULL,
	ERR_INVALID_PARAM,
	ERR_NO_MEM,
	ERR_INVALID_STATE,
	ERR_ASSERT_FAIL,
	ERR_INVALD_DATA,
	ERR_NOT_IMPLEMENTED,
	ERR_NOT_SUPPORTED,
	ERR_INTERNAL,
	ERR_TIMEOUT,
} err_t;

extern void error_fault_handler(err_t err, uint32_t line, const char* file);

#define UNUSED_VARIABLE(X)  ((void)(X))

#define ERROR_CHECK(__error_code)                        \
	do                                                   \
	{                                                    \
		const err_t __local_code = (__error_code);       \
		if (__local_code != SUCCESS)                     \
		{                                                \
			error_fault_handler(__local_code, __LINE__,  \
					(const char *) __FILE__);         \
		}                                                \
	} while (0)

#define RETURN_ON_ERROR(status)    \
	do {                           \
		uint32_t result = status;  \
		if (result != SUCCESS)     \
		{                          \
			return result;         \
		}                          \
	} while (0);

#ifdef DEBUG
#define ASSERT(cond)                                                  \
	do {                                                              \
		int __local = (cond);                                 \
		if (!__local) {                                               \
			error_fault_handler(ERR_ASSERT_FAIL, __LINE__, __FILE__); \
		}                                                             \
	} while (0)
#else
#define ASSERT(cond)
#endif

#endif // APP_UTILS_H__
