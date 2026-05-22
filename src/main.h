#include<Arduino.h>


uint8_t verificarAgendamentos();
uint64_t buscarProximoHorario();
void setupAgendamento();
void atualizarRTC();


void coletarDadosSensores();


void acionarMotor(uint8_t duracaoS);
void setupAcionamento();

void setupComunicacao();
void firebaseLoop();
void buscarDadosFirebase();

void entrarEmSleep();


void setupConfigDispositivo();
void loopRequest();