/**
 * \file
 *
 * Declarations and prototypes for system metrics (CPU load / memory usage)
 */

#ifndef OSAPI_METRICS_H
#define OSAPI_METRICS_H

#include "osconfig.h"
#include "common_types.h"

/**
 * @brief OSAL system resource metrics
 *
 * System-wide CPU load and memory utilization, as reported by the
 * underlying OS. Implementations that cannot supply this information
 * return #OS_ERR_NOT_IMPLEMENTED and leave the structure untouched.
 *
 * @sa OS_GetSysMetrics()
 */
typedef struct
{
    uint64 total_ram;      /**< Total usable main memory, bytes */
    uint64 free_ram;       /**< Currently free memory, bytes */
    uint64 shared_ram;     /**< Memory used by shared pages, bytes */
    uint64 buffered_ram;   /**< Memory used by buffers, bytes */
    uint64 total_swap;     /**< Total swap space, bytes */
    uint64 free_swap;      /**< Free swap space, bytes */
    uint32 load_avg_1min;  /**< 1-minute load average, hundredths (150 = 1.50) */
    uint32 load_avg_5min;  /**< 5-minute load average, hundredths */
    uint32 load_avg_15min; /**< 15-minute load average, hundredths */
    uint32 num_procs;      /**< Number of current processes */
    uint32 uptime_sec;     /**< Seconds since boot */
} OS_sys_metrics_t;

/** @defgroup OSAPIMetrics OSAL System Metrics APIs
 * @{
 */

/*-------------------------------------------------------------------------------------*/
/**
 * @brief Return current system CPU load and memory utilization
 *
 * @param[out] metrics Storage buffer for system metrics
 *
 * @return Execution status, see @ref OSReturnCodes
 * @retval #OS_SUCCESS @copybrief OS_SUCCESS
 * @retval #OS_INVALID_POINTER if the metrics argument is NULL
 * @retval #OS_ERR_NOT_IMPLEMENTED if the platform cannot supply this info
 */
int32 OS_GetSysMetrics(OS_sys_metrics_t *metrics);
/**@}*/

#endif /* OSAPI_METRICS_H */
