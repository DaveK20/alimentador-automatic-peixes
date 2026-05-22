#include "main.h"
#include "RTClib.h"
#include <Preferences.h>

Preferences preferences;
RTC_DS3231 rtc;

void setupAgendamento()
{
    preferences.begin("agendamentos", false);
    rtc.begin();

    // Verifica se o RTC perdeu a energia e ajusta a hora se necessário
    /*if (rtc.lostPower())
    {
        Serial.println("RTC perdeu a energia, ajustando para a data/hora de compilação");
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }*/
}

void agendarAlimentacao(uint8_t programa, uint8_t hora, uint8_t minuto, uint8_t duracaoS)
{
    String keyBase = "prog" + String(programa) + "_";
    
    // 1. Lê os valores que já estão na memória
    uint8_t horaAtual = preferences.getUChar((keyBase + "hora").c_str(), 255);
    uint8_t minutoAtual = preferences.getUChar((keyBase + "minuto").c_str(), 255);
    uint8_t duracaoAtual = preferences.getUChar((keyBase + "duracao").c_str(), 255);

    bool houveMudanca = false;

    // 2. Compara e grava apenas se for diferente
    if (hora != horaAtual) {
        preferences.putUChar((keyBase + "hora").c_str(), hora);
        Serial.printf("Programa %d: Hora atualizada para %d\n", programa, hora);
        houveMudanca = true;
    }

    if (minuto != minutoAtual) {
        preferences.putUChar((keyBase + "minuto").c_str(), minuto);
        Serial.printf("Programa %d: Minuto atualizado para %d\n", programa, minuto);
        houveMudanca = true;
    }

    if (duracaoS != duracaoAtual) {
        preferences.putUChar((keyBase + "duracao").c_str(), duracaoS);
        Serial.printf("Programa %d: Duração atualizada para %d\n", programa, duracaoS);
        houveMudanca = true;
    }

    if (!houveMudanca) {
        Serial.printf("Programa %d: Nenhuma alteração detectada. Memória Flash preservada.\n", programa);
    }
}
uint8_t verificarAgendamentos()
{
    DateTime now = rtc.now();
    uint8_t horaAtual = now.hour();
    uint8_t minutoAtual = now.minute();

    // Verifica os agendamentos salvos
    for (uint8_t programa = 1; programa <= 3; programa++)
    {
        String keyBase = "prog" + String(programa) + "_";
        uint8_t horaAgendada = preferences.getUChar((keyBase + "hora").c_str(), 255);
        uint8_t minutoAgendado = preferences.getUChar((keyBase + "minuto").c_str(), 255);
        uint8_t duracaoMs = preferences.getUChar((keyBase + "duracao").c_str(), 0);

        // Se o agendamento existir e coincidir com a hora atual, aciona o motor
        if (horaAgendada != 255 && minutoAgendado != 255)
        {
            if (horaAtual == horaAgendada && minutoAtual == minutoAgendado)
            {
                Serial.println("Executando agendamento: Programa " + String(programa));
                return preferences.getUChar((keyBase + "duracao").c_str(), 255); // Retorna a duração para acionar o motor
            }
        }
    }
    return 255; // Nenhum agendamento executado
}

uint64_t buscarProximoHorario()
{
    DateTime now = rtc.now();
    uint64_t proximoHorario = UINT64_MAX;

    // Verifica os agendamentos salvos
    for (uint8_t programa = 1; programa <= 3; programa++)
    {
        String keyBase = "prog" + String(programa) + "_";
        uint8_t horaAgendada = preferences.getUChar((keyBase + "hora").c_str(), 255);
        uint8_t minutoAgendado = preferences.getUChar((keyBase + "minuto").c_str(), 255);

        // Se o agendamento existir, calcula o próximo horário
        if (horaAgendada != 255 && minutoAgendado != 255)
        {
            DateTime agendamentoHoje(now.year(), now.month(), now.day(), horaAgendada, minutoAgendado, 0);
            DateTime agendamentoAmanha = agendamentoHoje + TimeSpan(1, 0, 0, 0); // Adiciona um dia

            DateTime proximoAgendamento;
            if (agendamentoHoje.unixtime() > now.unixtime())
            {
                proximoAgendamento = agendamentoHoje;
            }
            else
            {
                proximoAgendamento = agendamentoAmanha;
            }

            uint64_t proximoUnix = proximoAgendamento.unixtime();
            if (proximoUnix < proximoHorario)
            {
                proximoHorario = proximoUnix;
            }
        }
    }
    return 600000000; // Retorna um valor alto se não houver agendamentos
}

void limparAgendamentos()
{
    // Remove todos os agendamentos salvos
    for (uint8_t programa = 1; programa <= 3; programa++)
    {
        String keyBase = "prog" + String(programa) + "_";
        preferences.remove((keyBase + "hora").c_str());
        preferences.remove((keyBase + "minuto").c_str());
        preferences.remove((keyBase + "duracao").c_str());
    }
    Serial.println("Todos os agendamentos foram removidos.");
}

uint8_t obterDuracaoAgendamento(uint8_t programa)
{
    String keyBase = "prog" + String(programa) + "_";
    return preferences.getUChar((keyBase + "duracao").c_str(), 255);
}

uint8_t obterHoraAgendamento(uint8_t programa)
{
    String keyBase = "prog" + String(programa) + "_";
    return preferences.getUChar((keyBase + "hora").c_str(), 255);
}

uint8_t obterMinutoAgendamento(uint8_t programa)
{
    String keyBase = "prog" + String(programa) + "_";
    return preferences.getUChar((keyBase + "minuto").c_str(), 255);
}

void horarioAtual()
{
    DateTime now = rtc.now();
    Serial.print("Data/Hora Atual: ");
    Serial.print(now.day(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.year(), DEC);
    Serial.print(' ');
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.print(now.second(), DEC);
    Serial.println();
}

void atualizarRTC()
{
    Serial.println("RTC perdeu a energia, ajustando para a data/hora de compilação");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    horarioAtual();
}