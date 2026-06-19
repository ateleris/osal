/**
 * \file
 *
 * \ingroup  shared
 *
 */

#ifndef OS_SHARED_METRICS_H
#define OS_SHARED_METRICS_H

#include "osapi-metrics.h"
#include "os-shared-globaldefs.h"

/****************************************************************************************
                 SYSTEM METRICS API LOW-LEVEL IMPLEMENTATION FUNCTIONS
 ****************************************************************************************/

/*
 * This may not be implementable on all platforms; such implementations
 * should return OS_ERR_NOT_IMPLEMENTED.
 */

/*----------------------------------------------------------------

    Purpose: Return current system CPU load and memory utilization

    Returns: OS_SUCCESS on success, or relevant error code
 ------------------------------------------------------------------*/
int32 OS_GetSysMetrics_Impl(OS_sys_metrics_t *metrics);

#endif /* OS_SHARED_METRICS_H */
