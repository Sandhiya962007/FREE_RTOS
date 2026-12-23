#define LED 2
#define LED_1 4
TaskHandle_t task1Handle;
TaskHandle_t task2Handle;

void ledTask(void *pvParameter)
{
  pinMode(LED,OUTPUT);
  for(;;)
  {
    Serial.print("Led is running at core : ");
    Serial.println(xPortGetCoreID());
    digitalWrite(LED,HIGH);
    Serial.println("LED is ON");
    Serial.print("Led is running at core : ");
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(LED,LOW);
    Serial.println("LED is OFF");
    xTaskNotifyGive(task2Handle);
    ulTaskNotifyTake(pdTRUE , portMAX_DELAY)
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void RedTask(void *pvParameter)
{
  pinMode(LED_1,OUTPUT);
  for(;;)
  {
    xTaskNotifyTake(task1Handle);
    Serial.print("Led is running at core : ");
    Serial.println(xPortGetCoreID());
    digitalWrite(LED_1,HIGH);
    Serial.println("LED is ON");
    Serial.print("Led is running at core : ");
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(LED_1,LOW);
    Serial.println("LED is OFF");
    xTaskNotifyGive(task1Handle);
  }
}

void setup() {
  Serial.begin(115200);
  xTaskCreatePinnedToCore(ledTask,"LED BLINKING",2048,NULL,&task1Handle,NULL,0);
  xTaskCreatePinnedToCore(RedTask,"LED BLINKING",2048,NULL,&task2Handle,NULL,1);

}

void loop() {
  
}