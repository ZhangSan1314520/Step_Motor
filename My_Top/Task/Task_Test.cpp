
#include "FreeRTOS.h"
#include "task.h"
#include "MC_Serial.hpp"

#include "My_Vofa.hpp"


void Task_Test(void *argument)
{
    
    while (1)
    {
        // printf("hellow\r\n");
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}



