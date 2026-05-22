#include "main.h"

#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

#include <Preferences.h> // Adicione este include

// ADICIONE ESTAS DUAS LINHAS ABAIXO:
extern Preferences preferences; 
void agendarAlimentacao(uint8_t programa, uint8_t hora, uint8_t minuto, uint8_t duracaoS);

#define LED_PIN 2 // LED onboard (ajuste se necessário)

const char *ssid = "ESP32_Config";
const char *password = "12345678"; // mínimo 8 caracteres

DNSServer dnsServer;
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

const byte DNS_PORT = 53;
bool ledState = false;

// IP fixo do AP
IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

struct Programa
{
  uint8_t hora;
  uint8_t minuto;
  uint16_t tempo;
};

Programa programas[3] = {
    {8, 0, 5},
    {12, 0, 6},
    {18, 0, 7}};

void enviarProgramas(uint8_t clientID)
{
  String json = "{ \"tipo\":\"programas\", \"dados\":[";

  for (int i = 0; i < 3; i++)
  {
    json += "{";
    json += "\"hora\":" + String(programas[i].hora) + ",";
    json += "\"minuto\":" + String(programas[i].minuto) + ",";
    json += "\"tempo\":" + String(programas[i].tempo);
    json += "}";

    if (i < 2)
      json += ",";
  }

  json += "]}";

  webSocket.sendTXT(clientID, json);
}

void handleRoot()
{
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Monitoramento ESP32</title>

<style>
body {
  font-family: Arial, sans-serif;
  background: #f2f2f2;
  margin: 0;
  padding: 15px;
}

h2 {
  text-align: center;
}

.card {
  background: #ffffff;
  border-radius: 10px;
  padding: 15px;
  margin-bottom: 15px;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
}

.label {
  font-size: 16px;
  margin-bottom: 5px;
}

.value {
  font-size: 28px;
  font-weight: bold;
}

.unit {
  font-size: 16px;
}

.bar {
  width: 100%;
  height: 20px;
  background: #ddd;
  border-radius: 10px;
  overflow: hidden;
  margin-top: 8px;
}

.fill {
  height: 100%;
  width: 0%;
  background: #4CAF50;
  transition: width 0.5s;
}

.battery {
  background: #2196F3;
}

.temp {
  color: #E53935;
}

input, select {
  width: 100%;
  padding: 8px;
  font-size: 16px;
  margin-top: 5px;
}
.row {
  display: flex;
  gap: 10px;
}
.row div {
  flex: 1;
}
</style>
</head>

<body>

<h2>📡 Monitoramento</h2>

<div class="card">
  <div class="label">📦 Nível de Ração</div>
  <div class="value"><span id="racao">--</span><span class="unit">%</span></div>
  <div class="bar"><div id="racaoBar" class="fill"></div></div>
</div>

<div class="card">
  <div class="label">🌡 Temperatura</div>
  <div class="value temp"><span id="temp">--</span><span class="unit"> °C</span></div>
</div>

<div class="card">
  <div class="label">🔋 Bateria</div>
  <div class="value"><span id="bat">--</span><span class="unit">%</span></div>
  <div class="bar"><div id="batBar" class="fill battery"></div></div>
</div>

<h2>⏱ Programação</h2>

<div class="card">
  <label>Programa</label>
  <select id="programa" onchange="trocarPrograma()">
    <option value="0">Programa 1</option>
    <option value="1">Programa 2</option>
    <option value="2">Programa 3</option>
  </select>

  <div class="row">
    <div>
      <label>Hora</label>
      <input type="number" id="hora" min="0" max="23" onchange="salvarPrograma()">
    </div>
    <div>
      <label>Minuto</label>
      <input type="number" id="minuto" min="0" max="59" onchange="salvarPrograma()">
    </div>
  </div>

  <label>Tempo (segundos)</label>
  <input type="number" id="tempo" min="1" onchange="salvarPrograma()">
</div>

<script>
var ws = new WebSocket("ws://" + location.hostname + ":81/");
let programaAtual = 0;

ws.onmessage = function(event) {
  let data = JSON.parse(event.data);

  if (data.tipo === "programa") {
    hora.value   = data.hora;
    minuto.value = data.minuto;
    tempo.value  = data.tempo;
  }

  if (data.racao !== undefined) {
    document.getElementById("racao").innerText = data.racao;
    document.getElementById("temp").innerText = data.temperatura.toFixed(1);
    document.getElementById("bat").innerText = data.bateria;
    document.getElementById("racaoBar").style.width = data.racao + "%";
    document.getElementById("batBar").style.width = data.bateria + "%";
  }
};

function trocarPrograma() {
  programaAtual = Number(document.getElementById("programa").value);

  ws.send(JSON.stringify({
    tipo: "get_programa",
    id: programaAtual
  }));
}

function salvarPrograma() {
  ws.send(JSON.stringify({
    tipo: "set_programa",
    id: programaAtual,
    hora: Number(hora.value),
    minuto: Number(minuto.value),
    tempo: Number(tempo.value)
  }));
}
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

void enviarPrograma(uint8_t clientID, uint8_t id)
{
  if (id > 2)
    return;

  String json = "{";
  json += "\"tipo\":\"programa\",";
  json += "\"id\":" + String(id) + ",";
  json += "\"hora\":" + String(programas[id].hora) + ",";
  json += "\"minuto\":" + String(programas[id].minuto) + ",";
  json += "\"tempo\":" + String(programas[id].tempo);
  json += "}";

  webSocket.sendTXT(clientID, json);
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length)
{
  if (type == WStype_CONNECTED)
  {
    Serial.println("Cliente conectado");
    enviarPrograma(num, 0); // envia programa 1 por padrão
  }

  else if (type == WStype_TEXT)
  {
    String msg = (char *)payload;
    Serial.println("WS RX: " + msg);

    // Pedido de visualização de um programa específico
    if (msg.indexOf("\"tipo\":\"get_programa\"") >= 0)
    {
      int id = msg.substring(msg.indexOf("\"id\":") + 5).toInt();
      enviarPrograma(num, id);
    }
    // Atualização de dados (Salvar)
    else if (msg.indexOf("\"tipo\":\"set_programa\"") >= 0)
    {
      int id = msg.substring(msg.indexOf("\"id\":") + 5).toInt();
      uint8_t h = msg.substring(msg.indexOf("\"hora\":") + 7).toInt();
      uint8_t m = msg.substring(msg.indexOf("\"minuto\":") + 9).toInt();
      uint8_t t = msg.substring(msg.indexOf("\"tempo\":") + 8).toInt();

      if (id >= 0 && id < 3) {
          programas[id].hora = h;
          programas[id].minuto = m;
          programas[id].tempo = t;

          // Salva na memória Flash
          agendarAlimentacao(id + 1, h, m, t);

          enviarPrograma(num, id); // Confirma a atualização para o app
      }
    }
  }
}

void handleSave()
{
  String ssid = server.arg("ssid");
  String pass = server.arg("pass");

  Serial.println("Credenciais recebidas:");
  Serial.println(ssid);
  Serial.println(pass);

  server.send(200, "text/html",
              "<html><body><h3>Configuração salva!</h3>"
              "<p>Reinicie o dispositivo.</p></body></html>");
}

void setupConfigDispositivo()
{

for (int i = 0; i < 3; i++) {
        String keyBase = "prog" + String(i + 1) + "_";
        programas[i].hora = preferences.getUChar((keyBase + "hora").c_str(), 8);   // Padrão 8h
        programas[i].minuto = preferences.getUChar((keyBase + "minuto").c_str(), 0); 
        programas[i].tempo = preferences.getUChar((keyBase + "duracao").c_str(), 5); // Padrão 5s
    }

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(local_IP, gateway, subnet);
  WiFi.softAP(ssid, password);

  Serial.println("Access Point ativo");
  Serial.println(WiFi.softAPIP());

  dnsServer.start(DNS_PORT, "*", local_IP);

  server.on("/", handleRoot);
  server.onNotFound([]()
                    {
        server.sendHeader("Location", "http://192.168.4.1/", true);
        server.send(302, "text/plain", ""); });

  server.begin();

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);

  Serial.println("Servidor HTTP + WebSocket iniciado");
}

unsigned long millisAnterior = 0;

void loopRequest()
{
  dnsServer.processNextRequest();
  server.handleClient();
  webSocket.loop(); // WebSocket é assíncrono por eventos

  if (millis() - millisAnterior > 2000)
  {

    String json =
        "{\"racao\":65,\"temperatura\":27.4,\"bateria\":82}";

    Serial.println("Enviando dados via WebSocket: " + json);

    webSocket.broadcastTXT(json);
    millisAnterior = millis();
  }
}