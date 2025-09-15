/* src/osal_stub.c
 * Minimal OSAL / task-table stub to satisfy linker for simple apps.
 * NOTE: this is a placeholder. Replace with real OSAL task files for BLE apps.
 */

#include <stdint.h>

/* OSAL task event handler function type expected by the SDK:
 * uint16_t taskName_ProcessEvent( uint8 taskID, uint16 events );
 */
typedef uint16_t (*pTaskEventHandlerFn)(uint8_t, uint16_t);

/* Minimal tasks array: no tasks, single NULL entry to be safe */
const pTaskEventHandlerFn tasksArr[] = { (pTaskEventHandlerFn)0 };

/* Number of entries in tasksArr */
const uint8_t tasksCnt = sizeof(tasksArr) / sizeof(tasksArr[0]);

/* Per-task event storage: allocate minimal non-zero storage */
static uint16_t tasksEventsBuf[1] = { 0 };
uint16_t *tasksEvents = tasksEventsBuf;

/* osalInitTasks: application-supplied initialization called by OSAL start.
 * Minimal implementation: leave tasksEvents buffer zeroed and do nothing.
 * Real applications must populate tasksArr and call each task Init()
 */
void osalInitTasks(void)
{
    /* No tasks to initialize in this stub.
     * Real OSAL implementation calls each task init function and assigns task IDs.
     */
    (void)tasksEvents; /* silence unused warning if needed */
}
