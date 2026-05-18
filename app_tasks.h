#ifndef APP_TASKS_H
#define APP_TASKS_H

#include "cmsis_os2.h"

void StartCameraTask(void *argument);
void StartAudioTask(void *argument);
void StartUSBTask(void *argument);
void StartIMUTask(void *argument);

#endif
