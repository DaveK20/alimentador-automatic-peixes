#include "main.h"
#include "DallasTemperature.h"
#include "OneWire.h"

const uint8_t NIVEL_RACAO_PIN = 2;   // Pino do sensor de nível de ração
const uint8_t PH_PIN = 3;            // Pino do sensor de pH
const uint8_t TEMP_PIN = 4;          // Pino do sensor de temperatura
const uint8_t NIVEL_BATERIA_PIN = 5; // Pino do sensor de nível de bateria

OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

int lerNivelRacao()
{
    return analogRead(NIVEL_RACAO_PIN) * (100.0 / 4095.0); // Assuming 12-bit ADC
}

int lerTemperatura()
{
    sensors.requestTemperatures();          // Request temperature measurement
    return int(sensors.getTempCByIndex(0)); // Temperature range 0-50°C
}

int LernivelBateria()
{
    return analogRead(NIVEL_BATERIA_PIN) * (100.0 / 4095.0); // Assuming 12-bit ADC
}

void coletarDadosSensores()
{
    int nivelRacao = lerNivelRacao();
    int temperatura = lerTemperatura();
    int nivelBateria = LernivelBateria();

    Serial.printf("Nível de Ração: %d%%\n", nivelRacao);
    Serial.printf("Temperatura da Água: %d°C\n", temperatura);
    Serial.printf("Nível da Bateria: %d%%\n", nivelBateria);
}