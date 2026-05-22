# 🐟 Alimentador Automático de Peixes

> Sistema embarcado de alimentação automatizada para o laboratório de piscicultura do IFF Campus Bom Jesus do Itabapoana. Alimentado por painel solar com bateria, o dispositivo aciona o dispensador de ração em horários programados pelo usuário via interface web no próprio celular — sem necessidade de aplicativo instalado.

![Platform](https://img.shields.io/badge/Platform-ESP32-blue?logo=espressif)
![Framework](https://img.shields.io/badge/Framework-Arduino-teal?logo=arduino)
![IDE](https://img.shields.io/badge/IDE-PlatformIO-orange?logo=platformio)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=c%2B%2B)
![Cloud](https://img.shields.io/badge/Cloud-Firebase-FFCA28?logo=firebase)
![License](https://img.shields.io/badge/License-MIT-yellow)

---

## 📋 Sobre o Projeto

O **Alimentador Automático de Peixes** resolve um problema real do laboratório de piscicultura: a necessidade de alimentação regular dos peixes em horários fixos, mesmo sem a presença de um operador. O sistema opera de forma completamente autônoma, energizado por painel solar com banco de baterias, e permite que o responsável pelo laboratório configure os horários de alimentação remotamente pelo celular.

O projeto combina técnicas avançadas de sistemas embarcados — como **deep sleep para economia de energia**, **RTC de alta precisão** e **servidor web embarcado com WebSocket** — tornando-o robusto para uso em ambiente de campo sem infraestrutura de rede fixa.

---

## ✨ Funcionalidades

### ⏰ Agendamento de Alimentação

- Suporte a **até 3 programas de alimentação** independentes por dia, cada um com hora, minuto e duração configuráveis
- Os agendamentos são verificados a cada minuto via **RTC DS3231** (relógio de altíssima precisão, sem deriva)
- Ao chegar no horário programado, o motor é acionado pelo tempo configurado e o ESP32 retorna ao sleep
- Os agendamentos são salvos na **memória Flash (NVS/Preferences)** e persistem mesmo após reinicializações ou quedas de energia

### 📱 Interface Web Embarcada (Captive Portal)

O ESP32 cria sua própria rede Wi-Fi (`ESP32_Config`) e exibe automaticamente uma página de configuração — sem precisar instalar nenhum aplicativo:

- O usuário conecta o celular à rede do dispositivo e a página abre sozinha (**captive portal**)
- Interface responsiva para celular com monitoramento em tempo real via **WebSocket**
- Exibe: **nível de ração**, **temperatura da água** e **nível de carga da bateria**
- Permite configurar os 3 programas de alimentação diretamente pelo celular

### 🔋 Otimização de Energia (Deep Sleep)

Como o dispositivo é alimentado por painel solar com bateria, a economia de energia é essencial:

- Após acionar a alimentação, o ESP32 entra em **deep sleep** automaticamente
- O sistema "acorda" apenas no próximo horário de alimentação agendado, calculado dinamicamente
- No tempo de sleep, o consumo é reduzido drasticamente (µA), prolongando a vida da bateria

### 📡 Integração com Firebase (em desenvolvimento)

- Estrutura preparada para envio de dados dos sensores ao **Firebase Realtime Database**
- Permite monitoramento remoto mesmo fora da rede local do dispositivo
- Autenticação por e-mail e senha já implementada

### 🔬 Monitoramento de Sensores

| Sensor | Dado monitorado |
|---|---|
| **DS18B20** (OneWire) | Temperatura da água do tanque |
| **Sensor analógico** | Nível de ração no reservatório (%) |
| **Sensor analógico** | Nível de carga da bateria (%) |

---

## 🛠️ Hardware Utilizado

| Componente | Função |
|---|---|
| **ESP32 DevKit** | Microcontrolador principal com Wi-Fi integrado |
| **RTC DS3231** | Relógio de tempo real de alta precisão (I2C) |
| **Sensor DS18B20** | Temperatura da água (OneWire) |
| **Motor DC / Servo** | Acionamento do dispensador de ração (GPIO 2) |
| **Sensor de nível** | Nível de ração no reservatório |
| **Sensor de tensão** | Nível de carga da bateria |
| **Painel Solar** | Geração de energia |
| **Banco de Baterias** | Armazenamento de energia para operação noturna |
| **Controlador de Carga Solar** | Gerenciamento de carga das baterias |

---

## 📁 Estrutura do Projeto

```
alimentador-peixes/
├── src/
│   ├── main.cpp              # Loop principal e agendamento
│   ├── main.h                # Cabeçalhos das funções
│   ├── Acionamento.cpp       # Controle do motor do dispensador
│   ├── Agendamento.cpp       # RTC, programas e verificação de horários
│   ├── Comunicacao.cpp       # Wi-Fi, Firebase e comunicação em nuvem
│   ├── ConfigDispositivo.cpp # Captive portal, servidor HTTP e WebSocket
│   ├── Sensores.cpp          # Leitura de temperatura, ração e bateria
│   └── Sleep.cpp             # Deep sleep e cálculo do próximo wake-up
├── platformio.ini            # Configuração do projeto PlatformIO
└── README.md
```

---

## 📦 Dependências

```ini
lib_deps =
    adafruit/RTClib@^2.1.4
    milesburton/DallasTemperature@^4.0.5
    mobizt/Firebase ESP32 Client@^4.4.17
    links2004/WebSockets@^2.7.3
```

---

## 🚀 Como Usar

### Pré-requisitos

- [PlatformIO](https://platformio.org/) com suporte ao ESP32
- Conta no [Firebase](https://firebase.google.com/) (para monitoramento remoto)

### Configuração

**1. Clone o repositório:**
```bash
git clone https://github.com/DaveK20/alimentador-peixes.git
cd alimentador-peixes
```

**2. Configure as credenciais** em `src/Comunicacao.cpp`:
```cpp
#define WIFI_SSID      "SUA_REDE"
#define WIFI_PASSWORD  "SUA_SENHA"
#define API_KEY        "SUA_API_KEY_FIREBASE"
#define DATABASE_URL   "https://seu-projeto.firebaseio.com/"
#define USER_EMAIL     "seu@email.com"
#define USER_PASSWORD  "sua_senha"
```

**3. Compile e faça o upload:**
```bash
pio run --target upload
```

### Como configurar os horários de alimentação

1. Ligue o dispositivo e pressione o botão de configuração **ou** envie `a` pela serial
2. No celular, conecte-se à rede Wi-Fi **`ESP32_Config`** (senha: `12345678`)
3. A página de configuração abrirá automaticamente
4. Configure até 3 programas com hora, minuto e duração desejados
5. Os dados são salvos automaticamente na memória do dispositivo

### Comandos via Serial (para testes)

| Comando | Ação |
|---|---|
| `m` | Aciona o motor por 5 segundos |
| `d` | Busca agendamentos do Firebase |
| `r` | Sincroniza RTC com data/hora de compilação |
| `a` | Inicia o captive portal de configuração |
| `c` | Coleta e exibe dados dos sensores |

---

## 📡 Arquitetura do Sistema

```
[Painel Solar] ──► [Controlador de Carga] ──► [Bateria]
                                                  │
                                                  ▼
                                            [ESP32 DevKit]
                                           /      │      \
                              [RTC DS3231]  [DS18B20]  [Sensores Analógicos]
                                                  │
                              ┌───────────────────┤
                              │                   │
                    [Motor Dispensador]    [Wi-Fi AP / WebSocket]
                                                  │
                                          [Celular do Operador]
                                                  │
                                           (Opcional)
                                          [Firebase Cloud]
```
