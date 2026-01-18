#ifdef UNDEFINED_MACRO
void producerTask(void *pvParameters) // Task Notification Producer
{
    SensorData data; data.pressure = 1; data.temp = 25;
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));

        Serial.println("Producer: notifying consumer");
        
        // Notify the consumer task, only signal but NO data - behaves like a binary semaphore
        xTaskNotifyGive(consumerTask_Handle);
        /* Notify the consumer task, also send data '1234' (32bit value)
        eSetValueWithOverwrite -> overwrites the existing notification data value of target consumer task */
        xTaskNotify(consumerTask_Handle, 1234, eSetValueWithOverwrite);
        /* Notify the consumer task & pass flags / multiple events using bits
        eSetBits -> will do bitwise OR action on the existing notification data value of target consumer task*/
        xTaskNotify(consumerTask_Handle, BUT1_EVENT, eSetBits);
        // Pass pointer to object like structre or array etc. Ex: SensorData data;
        xTaskNotify(consumerTask_Handle, (uint32_t)&data, eSetValueWithOverwrite);
        /*
        Not to use task notifications for passing data when:
        1. Multiple producers on single consumer, 2. FIFO ordering required, 3. Notifications faster than consumer
        */

    }
}
void consumerTask(void *pvParameters) // Task Notification Consumer
{
    SensorData *pointerToData;
    uint32_t receivedValue;
    while (1)
    {
        // Wait indefinitely for a notification
        // pdTRUE - when the task unblocks, Return value = N, Notification value = 0
        // pdFALSE - when the task unblocks, Return value = N, Notification value = N-1
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // receives only task notification, behaves like a binary semaphore
        // First Arg: '0' -> Do Not clear the task’s notification value BEFORE waiting
        // Second Arg: '0xFFFFFFFF' -> Clear all the bits from the notification value AFTER the task unblocks
        xTaskNotifyWait(0, 0xFFFFFFFF, &receivedValue, portMAX_DELAY); // receives task notification + data (Only one 32-bit value)
        
        // incase the received value is treated as simple 32bit value
        Serial.print("Received value: "); Serial.println(receivedValue);

        // incase the received value is treated as bit field of 32bits
        if (receivedValue & BUT1_EVENT) {
            Serial.println("Button1 Press Event from Task Notification with data passed!");
        }
        if (receivedValue & BUT2_EVENT) {
            Serial.println("Button2 Press Event from Task Notification with data passed!");
        }
        // incase the received value is treated as pointer to a strcture data object
        pointerToData = (SensorData *)receivedValue;
        Serial.print(pointerToData->temp); Serial.print(", "); Serial.println(pointerToData->pressure);

        /*
        Not to use task notifications for passing data when:
        1. Multiple producers on single consumer, 2. FIFO ordering required, 3. Notifications faster than consumer
        */
    }
}
#endif