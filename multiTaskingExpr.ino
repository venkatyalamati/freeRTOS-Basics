/*
1. taskYIELD(); -> it will NOT yield to a low priority task.
2. Either vTaskDelay() or delay() - actually yields to other low priority tasks.
3. With freeRTOS, delay() internally calls vTaskDelay() only
4. Inorder to allow all the other four low priority tasks to take chance, above vTaskDelay time must be atleast 10 ms
*/
void taskWithLength_10000(void *pvParameters)
{
    while (1)
    {   
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) // Take mutex
        {
            Serial.println("Action of taskWithLength_tenThousand_10000!");       
            xSemaphoreGive(serialMutex); // Release mutex
        }
        trueCPU_ConsumingDelay(9990);
        
        vTaskDelay(pdMS_TO_TICKS(10));
        
    }
}
void taskWithLength_5000(void *pvParameters)
{
    while (1)
    {   
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) // Take mutex
        {
            Serial.println("Action of taskWithLength_fiveThousand_5000!");        
            xSemaphoreGive(serialMutex); // Release mutex
        }
        vTaskDelay(pdMS_TO_TICKS(5000)); // -> it yields to a low priority task
    }
}
void taskWithLength_2500(void *pvParameters)
{
    while (1)
    {   
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) // Take mutex
        {
            Serial.println("Action of taskWithLength_2p5Thousand_2500!");           
            xSemaphoreGive(serialMutex); // Release mutex
        }
        vTaskDelay(pdMS_TO_TICKS(2500)); // -> it yields to a low priority task
    }
}
void taskWithLength_2000(void *pvParameters)
{
    while (1)
    {   
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) // Take mutex
        {
            Serial.println("Action of taskWithLength_twoThousand_2000!");           
            xSemaphoreGive(serialMutex); // Release mutex
        }
        vTaskDelay(pdMS_TO_TICKS(2000)); // -> it yields to a low priority task
    }
}
void taskWithLength_1000(void *pvParameters)
{
    while (1)
    {   
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) // Take mutex
        {
            Serial.println("Action of taskWithLength_oneThousand_1000!");         
            xSemaphoreGive(serialMutex); // Release mutex
        }
        vTaskDelay(pdMS_TO_TICKS(1000)); // -> it yields to a low priority task
    }
}

void trueCPU_ConsumingDelay(unsigned long dly){
    unsigned long startTime = millis();
    unsigned int i=0;

    // Hog CPU for 5 seconds
    while (millis() - startTime < dly)
    {
        if(i < 50000)
            i++;
        else
            i=0;
    }
}