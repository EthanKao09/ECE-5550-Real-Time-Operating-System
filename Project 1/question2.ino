#include <Arduino_FreeRTOS.h>

// define two tasks
void TaskBlink(void *pvParameters);
void TaskAnalogRead(void *pvParameters);

void setup() {
  Serial.begin(9600);

  while (!Serial) { ; }

  // Create TaskBlink (higher priority)
  xTaskCreate(
    TaskBlink,
    "Blink",
    128,
    NULL,
    2,
    NULL );

  // Create TaskAnalogRead (lower priority)
  xTaskCreate(
    TaskAnalogRead,
    "AnalogRead",
    128,
    NULL,
    1,
    NULL );
}

void loop() {
  // empty
}

/*---------------------- Tasks ---------------------*/

// TaskBlink
void TaskBlink(void *pvParameters)
{
  (void) pvParameters;

  pinMode(LED_BUILTIN, OUTPUT);

  for (;;)
  {
    Serial.println("TaskBlink: LED ON");
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    Serial.println("TaskBlink: LED OFF");
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// TaskAnalogRead
void TaskAnalogRead(void *pvParameters)
{
  (void) pvParameters;

  for (;;)
  {
    int sensorValue = analogRead(A0);

    Serial.print("TaskAnalogRead: ");
    Serial.println(sensorValue);

    // slow down for readability (allowed by assignment)
    vTaskDelay(200 / portTICK_PERIOD_MS);
  }
}