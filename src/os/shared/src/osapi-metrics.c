/**
 * \file
 * \ingroup  shared
 *
 *         Contains the code related to system metrics (CPU load / memory usage).
 *         Implementation of these are mostly in the lower layer; however
 *         a wrapper must exist at this level which allows for unit testing.
 */

/****************************************************************************************
                                    INCLUDE FILES
 ***************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * User defined include files
 */
#include "os-shared-metrics.h"

/*----------------------------------------------------------------
 *
 *  Purpose: Implemented per public OSAL API
 *           See description in API and header file for detail
 *
 *-----------------------------------------------------------------*/
int32 OS_GetSysMetrics(OS_sys_metrics_t *metrics)
{
    /* Check parameters */
    OS_CHECK_POINTER(metrics);

    return OS_GetSysMetrics_Impl(metrics);
}
