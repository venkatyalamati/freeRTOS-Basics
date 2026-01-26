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
        eSetValueWithOverwrite -> overwrites the existing notification data value of target consumer task
        Note:- When multiple producer tasks are hitting notifications on a single consumer task suddenly then, in that small time frame,
        eSetValueWithOverwrite - means, finally the last hit producer value will be written to consumer's internal notification value.
        eSetValueWithoutOverwrite - means, finally the first hit producer value will be written to consumer's internal notification value.
        Hence to retain data sent from sudden multiple triggers, always use queues. Do not use task notifications for such triggers.
        */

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
        // pdTRUE - when the task unblocks, Return value = N, Internal Notification value = 0
        // pdFALSE - when the task unblocks, Return value = N, Internal Notification value = N-1
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // receives only task notification, behaves like a binary semaphore

        /*
        Each task has a 32-bit notification value internally.
        This value can be: Used as event flags (bits), Used as a numeric value, Used as a binary semaphore, Used as a counter
        // First Arg - ulBitsToClearOnEntry: '0' -> Do Not clear the task’s internal notification value BEFORE waiting
        // Second Arg - ulBitsToClearOnExit: '0xFFFFFFFF' -> Clear all the bits from the internal notification value AFTER the task unblocks
        // Third Arg - *pulNotificationValue
        Sequence of events:
        Notification arrives -> Notification value (internal) takes the data from Producer Task ->
        Consumer Task unblocks -> "receivedValue" receives current internal notification value ->
        internal notification value will be cleared if ulBitsToClearOnExit = 0xFFFFFFFF
        */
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