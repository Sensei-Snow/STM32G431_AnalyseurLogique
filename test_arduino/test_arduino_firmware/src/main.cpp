/**
 *******************************************************************************
 * @file 				      main.cpp
 * @author 				    Arthur Retaillaud
 * @creation_date 		01/12/2026
 * @update_date			  01/12/2026
 * @brief				      Implémentation des fonctionnalités liées à l'Arduino pour la transmission de trames UART.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <Arduino.h>

/* **************************************************** Private macros *************************************************** */
#define UART_TX_PIN 2
#define UART_BAUDRATE 9600
#define TRANSMIT_PERIOD 5000

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */
const uint8_t testFrame[] = {
    0x55,
    0xAA,
    0x12,
    0x34,
    0x56,
    0x78,
    0x00,
    0xFF
};

const size_t FRAME_SIZE = sizeof(testFrame);

unsigned long lastTransmission = 0;

/* ********************************************** Private functions definitions ****************************************** */
void setup()
{
    Serial.begin(UART_BAUDRATE);

    pinMode(UART_TX_PIN, OUTPUT);
    digitalWrite(UART_TX_PIN, HIGH);
}

void loop()
{
    unsigned long currentTime = millis();

    if (currentTime - lastTransmission >= TRANSMIT_PERIOD)
    {
        lastTransmission = currentTime;

        // Transmission de la trame
        Serial.write(testFrame, FRAME_SIZE);
    }
}

/* ********************************************** Public functions definitions ******************************************* */