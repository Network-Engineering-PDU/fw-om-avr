#include "log.h"
#include "main.h"
#include "app_utils.h"

void error_fault_handler(err_t err, uint32_t line, const char* file)
{
	LOG_ERROR("Fatal error %d at %s:%u", err, file, (unsigned int)line);

#ifndef DEBUG
		LOG_WARN("System reset");
		// TODO: System reset
		for(;;);
#else
		for(;;);
#endif // DEBUG

}
