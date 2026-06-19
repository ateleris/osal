/**
 * \file
 * \ingroup  posix
 *
 * Provides system metrics (CPU load / memory usage) for the POSIX layer.
 *
 * NOTE: This uses sysinfo(2), which is a Linux-specific extension and NOT
 * part of POSIX. On a non-Linux POSIX host the call degrades to
 * OS_ERR_NOT_IMPLEMENTED (same convention as the heap implementation),
 * so the OSAL "posix" layer still builds everywhere.
 */

/****************************************************************************************
                                    INCLUDE FILES
 ***************************************************************************************/

#include "os-posix.h"
#include "os-shared-metrics.h"

#ifdef __linux__
#include <sys/sysinfo.h>
#endif

/*----------------------------------------------------------------
 *
 *  Purpose: Implemented per internal OSAL API
 *           See prototype for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 OS_GetSysMetrics_Impl(OS_sys_metrics_t *metrics)
{
#ifdef __linux__
    struct sysinfo si;

    memset(metrics, 0, sizeof(*metrics));

    if (sysinfo(&si) != 0)
    {
        return OS_ERROR;
    }

    /*
     * Memory fields are scaled by si.mem_unit to yield bytes. Promote to
     * 64-bit before multiplying so the result does not overflow on 32-bit
     * builds (e.g. the i686 target) where unsigned long is 32 bits.
     */
    metrics->total_ram    = (uint64)si.totalram * si.mem_unit;
    metrics->free_ram     = (uint64)si.freeram * si.mem_unit;
    metrics->shared_ram   = (uint64)si.sharedram * si.mem_unit;
    metrics->buffered_ram = (uint64)si.bufferram * si.mem_unit;
    metrics->total_swap   = (uint64)si.totalswap * si.mem_unit;
    metrics->free_swap    = (uint64)si.freeswap * si.mem_unit;

    /*
     * Load averages are fixed-point scaled by (1 << SI_LOAD_SHIFT). Convert
     * to hundredths of a load unit (e.g. 150 == 1.50) keeping integer math.
     */
    metrics->load_avg_1min  = (uint32)((si.loads[0] * 100) >> SI_LOAD_SHIFT);
    metrics->load_avg_5min  = (uint32)((si.loads[1] * 100) >> SI_LOAD_SHIFT);
    metrics->load_avg_15min = (uint32)((si.loads[2] * 100) >> SI_LOAD_SHIFT);

    metrics->num_procs  = (uint32)si.procs;
    metrics->uptime_sec = (uint32)si.uptime;

    return OS_SUCCESS;
#else
    (void)metrics;
    return OS_ERR_NOT_IMPLEMENTED;
#endif
}
