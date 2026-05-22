#include "main.h"

uint8_t PINO_MOTOR = 2; // Define o pino do motor

void setupAcionamento()
{
    pinMode(PINO_MOTOR, OUTPUT); // Configura o pino do motor como saída
}

void acionarMotor(uint8_t duracaoS)
{
    digitalWrite(PINO_MOTOR, HIGH); // Liga o motor
    delay(duracaoS * 1000);         // Aguarda pelo tempo especificado em segundos
    digitalWrite(PINO_MOTOR, LOW);  // Desliga o motor
}
