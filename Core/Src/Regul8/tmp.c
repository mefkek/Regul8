#include "FreeRTOS.h"
#include "cmsis_os2.h"

void StartCommsTask(void *argument) {
    for(;;) { osDelay(1); }
}
void StartUiTask(void *argument) {
    for(;;) { osDelay(1); }
}
void StartLoggerTask(void *argument) {
    for(;;) { osDelay(1); }
}