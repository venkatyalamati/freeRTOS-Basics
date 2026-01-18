#include "definedClasses.h"

//#define EVT_USER_23 (1 << 23)  is OK and it should be the last
#define BUT1_EVENT (1 << 0)
#define BUT2_EVENT (1 << 1)

QueueHandle_t buttonQueue = NULL;
/*
Example of task handle usage:
TaskHandle_t buttonTaskHandle; // Global declaration
xTaskCreate(ButtonTask, "ButtonTask", 2000, NULL, 2, &buttonTaskHandle); // inside setup
vTaskSuspend(buttonTaskHandle); vTaskResume(buttonTaskHandle);
-> we can keep these two functions in Setup(after creation of tasks) (or) in Another Task, but not in ISR
*/

TaskHandle_t ButtonScanTask_Handle = NULL;
TaskHandle_t ButtPressActionTask_OnQueue_Handle = NULL;
TaskHandle_t ButtPressActionTask_OnSemaphore1_Handle = NULL;
TaskHandle_t ButtPressActionTask_OnSemaphore2_Handle = NULL;
TaskHandle_t ActionTask_OnEventGroup_Handle = NULL;
TaskHandle_t consumerTask1_Handle = NULL;
TaskHandle_t consumerTask2_Handle = NULL;

//SemaphoreHandle_t countingSem = xSemaphoreCreateCounting(100, 0);
SemaphoreHandle_t btn1Sem = NULL;
SemaphoreHandle_t btn2Sem = NULL;

SemaphoreHandle_t serialMutex = NULL;

//In FreeRTOS, an Event Group is typically 32 bits wide, but User-usable bits are 24 bits (0–23), Reserved bits are 8 bits (24–31)
//Only the lower 24 bits are meant for application use. Upper 8 bits are reserved by FreeRTOS and must not be used.
EventGroupHandle_t myEventGrp = NULL;
Button btn1(12);
Button btn2(13);
/*
✔ Use Semaphore when:
A button ISR wakes a task
A sensor interrupt triggers processing
One task signals another

✔ Use Mutex when:
Multiple tasks use Serial
Multiple tasks share I2C / SPI
Multiple tasks modify the same variable
*/

/* Semaphores - Queues - Mutex - Event groups - Task notifications */

// Always use the below method for defining a structure in C/C++
typedef struct {
    int temp;
    int pressure;
} SensorData;


void setup() {
    Serial.begin(115200);

    buttonQueue = xQueueCreate(10, sizeof(uint8_t));
    btn1Sem = xSemaphoreCreateBinary();
    btn2Sem = xSemaphoreCreateBinary();
    serialMutex = xSemaphoreCreateMutex();
    myEventGrp = xEventGroupCreate();

    // There is difference between xTaskCreate() and xTaskCreatePinnedToCore() on ESP32
    // 2000  ≈ 2 KB of stack
    // NULL--> Task Parameter for ex: int myValue = 10; xTaskCreate(MyTask, "MyTask", 2000, &myValue, 1, NULL);
    // 2--> Task Priority(Ex: 0  → idle priority, 1  → low, 2  → medium, 3+ → high)
    // NULL--> Task Handle (Optional) - Suspend / Resume task, Delete Task, Change priority later, Send notifications
    
    xTaskCreate(ButtonScanTask, "Scanning Button Press", 2048, NULL, 5, &ButtonScanTask_Handle);
    xTaskCreate(ButtPressActionTask_OnQueue, "Action on Button Press", 2048, NULL, 2, &ButtPressActionTask_OnQueue_Handle);
    xTaskCreate(ButtPressActionTask_OnSemaphore1, "Action on Button Press", 2048, NULL, 2, &ButtPressActionTask_OnSemaphore1_Handle);
    xTaskCreate(ButtPressActionTask_OnSemaphore2, "Action on Button Press", 2048, NULL, 2, &ButtPressActionTask_OnSemaphore2_Handle);
    xTaskCreate(ActionTask_OnEventGroup, "Action on Event Group Bits", 2048, NULL, 2, &ActionTask_OnEventGroup_Handle);

    xTaskCreate(consumerTask1, "Task Notification Consumer", 2048, NULL, 1, &consumerTask1_Handle);
    xTaskCreate(consumerTask2, "Task Notification Consumer", 2048, NULL, 1, &consumerTask2_Handle);

    // vTaskSuspend(ButtonScanTask_Handle);
    // vTaskSuspend(ButtPressActionTask_OnQueue_Handle);
    // vTaskSuspend(ButtPressActionTask_OnSemaphore1_Handle);
    // vTaskSuspend(ButtPressActionTask_OnSemaphore2_Handle);
    // vTaskSuspend(ActionTask_OnEventGroup_Handle);
 
}

void loop() {
}

void ButtonScanTask(void *p) { // Means --> Run this function in its own thread
uint32_t currentMillis;
    while (1) {
        if(btn1.scanButton()){
            xQueueSend(buttonQueue, &btn1.pin, 0);  // Send only pin
            xSemaphoreGive(btn1Sem);
            xEventGroupSetBits(myEventGrp, BUT1_EVENT);
            // Notify the consumer task, only signal but NO data - behaves like a binary semaphore
            xTaskNotifyGive(consumerTask1_Handle);
        }
        if(btn2.scanButton()){
            xQueueSend(buttonQueue, &btn2.pin, 0);  // Send only pin
            xSemaphoreGive(btn2Sem);
            xEventGroupSetBits(myEventGrp, BUT2_EVENT);
            /* Notify the consumer task, also send data '1234' (32bit value)
            eSetValueWithOverwrite -> overwrites the existing notification data value of target consumer task */
            currentMillis = millis();
            xTaskNotify(consumerTask2_Handle, currentMillis, eSetValueWithOverwrite);
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}


void ButtPressActionTask_OnQueue(void *p) { // Event-driven tasks → block on queues, not delay in loops.
    uint8_t receivedPin;

    while (1) {
        // portMAX_DELAY --> Go to sleep until something arrives
        if (xQueueReceive(buttonQueue, &receivedPin, portMAX_DELAY)) {
        // If data is available → read immediately. If data is NOT available → task is suspended
        // CPU is freed for other tasks. Task wakes up automatically when data arrives
        // if we put 0 instead of portMAX_DELAY, then it is Polling Style (Not Recommended)-CPU wastage (busy looping)
        // The oldest item is copied into receivedPin & that item is removed from the queue

            // Take mutex
            if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE)
            {
                Serial.print("Button on pin "); Serial.print(receivedPin); Serial.println(" Press Event from Queue!");
                // Release mutex
                xSemaphoreGive(serialMutex);
            }
             
        }
    }
}

void ButtPressActionTask_OnSemaphore1(void *p) {
    while (1) {
        xSemaphoreTake(btn1Sem, portMAX_DELAY);
        // Take mutex
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("Button1 Press Event from Semaphore!");
            // Release mutex
            xSemaphoreGive(serialMutex);
        }
        
    }
}

void ButtPressActionTask_OnSemaphore2(void *p) {
    while (1) {
        xSemaphoreTake(btn2Sem, portMAX_DELAY);
        // Take mutex
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("Button2 Press Event from Semaphore!");
            // Release mutex
            xSemaphoreGive(serialMutex);
        }
    
    }
}

void ActionTask_ClearEventGroup(void *p) {
    while (1) {
        // xEventGroupWaitBits(eventGroup, bitsToWaitFor, clearOnExit, waitForAllBits, timeout);
        // clearOnExit -> pdTRUE ; Clear bits on exit
        // waitForAllBits -> pdTRUE ; wait for ALL bits i.e logical AND
        // waitForAllBits -> pdFALSE ; wait for ANY bit i.e logical OR
        xEventGroupWaitBits(myEventGrp, BUT1_EVENT | BUT2_EVENT, pdFALSE, pdFALSE, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(2000));
        xEventGroupClearBits(myEventGrp, 0xFFFFFFFF);
    }
}

void ActionTask_OnEventGroup(void *p) {
    while (1) {
        // xEventGroupWaitBits(eventGroup, bitsToWaitFor, clearOnExit, waitForAllBits, timeout);
        // clearOnExit -> pdTRUE ; Clear bits on exit
        // waitForAllBits -> pdTRUE ; wait for ALL bits i.e logical AND
        // waitForAllBits -> pdFALSE ; wait for ANY bit i.e logical OR
        xEventGroupWaitBits(myEventGrp, BUT1_EVENT | BUT2_EVENT, pdTRUE, pdTRUE, portMAX_DELAY);
        
        // Take mutex
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("Action triggered on event group with all of the button events occurs!");
            // Release mutex
            xSemaphoreGive(serialMutex);
        }
        
    }
}

void consumerTask1(void *pvParameters)
{
    while (1)
    {
        // Wait indefinitely for a notification
        // pdTRUE - when the task unblocks, Return value = N, Notification value = 0
        // pdFALSE - when the task unblocks, Return value = N, Notification value = N-1
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // receives only task notification, behaves like a binary semaphore
        
        Serial.println("Notification consumed by consumerTask1!");

    }
}
void consumerTask2(void *pvParameters)
{
    uint32_t receivedValue;
    while (1)
    {
        /// First Arg: '0' -> Do Not clear the task’s notification value BEFORE waiting
        // Second Arg: '0xFFFFFFFF' -> Clear all the bits from the notification value AFTER the task unblocks
        xTaskNotifyWait(0, 0xFFFFFFFF, &receivedValue, portMAX_DELAY); // receives task notification + data (Only one 32-bit value)
        
        Serial.print("Notification consumed by consumerTask2!"); Serial.print("Received: "); Serial.println(receivedValue);

    }
}
