#include <Arduino_FreeRTOS.h>
#include <semphr.h>

// Define three tasks
void Task1(void *pvParameters);
void Task2(void *pvParameters);
void Task3(void *pvParameters);

// Mutex to protect Serial output
SemaphoreHandle_t serialMutex;

void setup() {
  Serial.begin(9600);
  while (!Serial) { ; }

  // Create mutex
  serialMutex = xSemaphoreCreateMutex();

  // Create tasks with given periods and priorities
  // τ1: T = 2 sec, priority = 2
  xTaskCreate(Task1, "Task1", 128, NULL, 2, NULL);

  // τ2: T = 3 sec, priority = 3 (highest)
  xTaskCreate(Task2, "Task2", 128, NULL, 3, NULL);

  // τ3: T = 5 sec, priority = 1 (lowest)
  xTaskCreate(Task3, "Task3", 128, NULL, 1, NULL);
}

void loop() {
  // Empty when using FreeRTOS
}

/*---------------------- Tasks ---------------------*/

// Task1 → runs every 2 seconds
void Task1(void *pvParameters)
{
  (void) pvParameters;

  for (;;)
  {
    if (xSemaphoreTake(serialMutex, portMAX_DELAY))
    {
      Serial.println("Task1 (T=2s, P=2) is running");
      xSemaphoreGive(serialMutex);
    }

    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}

// Task2 → runs every 3 seconds (highest priority)
void Task2(void *pvParameters)
{
  (void) pvParameters;

  for (;;)
  {
    if (xSemaphoreTake(serialMutex, portMAX_DELAY))
    {
      Serial.println("Task2 (T=3s, P=3) is running");
      xSemaphoreGive(serialMutex);
    }

    vTaskDelay(3000 / portTICK_PERIOD_MS);
  }
}

// Task3 → runs every 5 seconds (lowest priority)
void Task3(void *pvParameters)
{
  (void) pvParameters;

  for (;;)
  {
    if (xSemaphoreTake(serialMutex, portMAX_DELAY))
    {
      Serial.println("Task3 (T=5s, P=1) is running");
      xSemaphoreGive(serialMutex);
    }

    vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
}