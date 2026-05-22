#include <Arduino.h>
#include "main.h"

unsigned long agendamentoMillis = 0;

bool captivoIniciado = false;

void setup()
{
  Serial.begin(115200);
  Serial.println("Iniciando o Alimentador de Peixes...");
  setupAcionamento();
  setupAgendamento();
  // setupComunicacao();
}

void loop()
{
  // firebaseLoop();

  if(captivoIniciado){
    loopRequest();
  }


  if ((millis() - agendamentoMillis) > 60000)
  { // Verifica a cada minuto
    agendamentoMillis = millis();
    if (verificarAgendamentos() != 255)
    {
      // Se um agendamento foi executado, aciona o motor
      uint8_t duracaoS = verificarAgendamentos();
      acionarMotor(duracaoS);
      entrarEmSleep();
    }
  }

  if (Serial.available())
  {
    char comando = Serial.read(); // lê até Enter

    switch (comando)
    {
    case 'm':
      Serial.println("Motor acionado por 5 segundos.");
      acionarMotor(5); // Aciona o motor por 5 segundos
      break;
    case 'p':
      Serial.println("Publicando dados nos serviços online...");
      // if (enviarDadoFirebase("/sensores/temperatura", "25.6"))
      // Serial.println("Dados publicados com sucesso no Firebase.");
      // else Serial.println("Falha ao publicar dados no Firebase.");
      break;
    case 'd':
      Serial.println("Obtendo dados dos serviços online...");
      buscarDadosFirebase();
      break;
    case 'r':
      Serial.println("Atualizando rtc com a data/hora de compilação.");
      atualizarRTC();
      break;
    case 'a':
      setupConfigDispositivo();
      captivoIniciado = true;
      break;
    case 'c':
      Serial.println("Coletando dados dos sensores");
      coletarDadosSensores();
      break;
    default:
      Serial.println("Comando não reconhecido.");
      break;
    }
  }
}
