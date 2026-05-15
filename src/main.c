
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include "../include/system_config.h"

/*
    Smart Traffic Controller using RTOS

    Features:
    - Multiple tasks
    - Queues
    - Semaphores
    - Mutexes
    - Prioritized execution
*/

QueueHandle_t g_eventQueue;
SemaphoreHandle_t g_logMutex;
SemaphoreHandle_t g_emergencySemaphore;

/* =========================================================
   Utility Logging
   ========================================================= */

void SafeLog(const char* message)
{
    if (xSemaphoreTake(g_logMutex, portMAX_DELAY))
    {
        printf("[LOG]: %s\n", message);
        xSemaphoreGive(g_logMutex);
    }
}

/* =========================================================
   Vehicle Sensor Task
   ========================================================= */

void VehicleSensorTask(void* params)
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(500));

        SystemEvent event = EVENT_VEHICLE_DETECTED;

        xQueueSend(g_eventQueue, &event, 0);

        SafeLog("Vehicle detected.");
    }
}

/* =========================================================
   Pedestrian Button Task
   ========================================================= */

void PedestrianButtonTask(void* params)
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));

        int pedestrianPressed = rand() % 5 == 0;

        if (pedestrianPressed)
        {
            SystemEvent event = EVENT_PEDESTRIAN_WAITING;

            xQueueSend(g_eventQueue, &event, 0);

            SafeLog("Pedestrian crossing requested.");
        }
    }
}

/* =========================================================
   Emergency Vehicle Detection Task
   ========================================================= */

void EmergencyVehicleTask(void* params)
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(3000));

        int emergencyDetected = rand() % 10 == 0;

        if (emergencyDetected)
        {
            SafeLog("Emergency vehicle detected.");

            xSemaphoreGive(g_emergencySemaphore);

            SystemEvent event = EVENT_EMERGENCY_VEHICLE;

            xQueueSend(g_eventQueue, &event, 0);
        }
    }
}

/* =========================================================
   Traffic Light Control Task
   ========================================================= */

void TrafficControlTask(void* params)
{
    SystemEvent event;

    while (1)
    {
        if (xQueueReceive(g_eventQueue, &event, portMAX_DELAY))
        {
            switch (event)
            {
                case EVENT_VEHICLE_DETECTED:
                    SafeLog("Traffic GREEN for vehicles.");
                    vTaskDelay(pdMS_TO_TICKS(TRAFFIC_GREEN_TIME_MS));

                    SafeLog("Traffic YELLOW.");
                    vTaskDelay(pdMS_TO_TICKS(TRAFFIC_YELLOW_TIME_MS));
                    break;

                case EVENT_PEDESTRIAN_WAITING:
                    SafeLog("Pedestrian WALK signal ON.");
                    vTaskDelay(pdMS_TO_TICKS(PEDESTRIAN_CROSS_TIME_MS));

                    SafeLog("Pedestrian WALK signal OFF.");
                    break;

                case EVENT_EMERGENCY_VEHICLE:
                    SafeLog("Emergency override ACTIVE.");
                    SafeLog("All traffic halted.");

                    vTaskDelay(pdMS_TO_TICKS(6000));

                    SafeLog("Emergency override CLEARED.");
                    break;

                default:
                    break;
            }
        }
    }
}

/* =========================================================
   Logger Task
   ========================================================= */

void LoggerTask(void* params)
{
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));

        SafeLog("System heartbeat OK.");
    }
}

/* =========================================================
   Main
   ========================================================= */

int main(void)
{
    printf("RTOS Smart Traffic Controller Starting...\n");

    g_eventQueue = xQueueCreate(10, sizeof(SystemEvent));

    g_logMutex = xSemaphoreCreateMutex();

    g_emergencySemaphore = xSemaphoreCreateBinary();

    if (g_eventQueue == NULL ||
        g_logMutex == NULL ||
        g_emergencySemaphore == NULL)
    {
        printf("RTOS resource initialization failed.\n");
        return -1;
    }

    xTaskCreate(
        VehicleSensorTask,
        "VehicleSensorTask",
        1024,
        NULL,
        2,
        NULL);

    xTaskCreate(
        PedestrianButtonTask,
        "PedestrianButtonTask",
        1024,
        NULL,
        2,
        NULL);

    xTaskCreate(
        EmergencyVehicleTask,
        "EmergencyVehicleTask",
        1024,
        NULL,
        4,
        NULL);

    xTaskCreate(
        TrafficControlTask,
        "TrafficControlTask",
        2048,
        NULL,
        3,
        NULL);

    xTaskCreate(
        LoggerTask,
        "LoggerTask",
        1024,
        NULL,
        1,
        NULL);

    vTaskStartScheduler();

    while (1)
    {
    }

    return 0;
}
