#include <Arduino.h>

#define TX_PIN 17
#define RX_PIN 16
#define LED 2

HardwareSerial MyUART(2);

void UART_TX_Task(void *pvParameters)
{
    int count = 0;

    while (1)
    {
        String message = "Hello ESP32 " + String(count++);

        MyUART.println(message);

        Serial.print("Transmitted: ");
        Serial.println(message);

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void UART_RX_Task(void *pvParameters)
{
    String receivedData = "";

    while (1)
    {
        while (MyUART.available())
        {
            char data = MyUART.read();

            if (data == '\n')
            {
                receivedData.trim();

                Serial.print("Received: ");
                Serial.println(receivedData);

                receivedData = "";
            }
            else
            {
                receivedData += data;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void setup()
{
    Serial.begin(115200);

    MyUART.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);

    xTaskCreatePinnedToCore(
        UART_TX_Task,
        "UART TX",
        4096,
        NULL,
        1,
        NULL,
        0
    );

    xTaskCreatePinnedToCore(
        UART_RX_Task,
        "UART RX",
        4096,
        NULL,
        1,
        NULL,
        1
    );
}

void loop()
{
}