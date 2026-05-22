
#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include "main.h"
#include <WiFi.h>
#include <FirebaseESP32.h>
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>

/* 1. Define the WiFi credentials */
#define WIFI_SSID "REDE-WIFI"
#define WIFI_PASSWORD "SENHA-WIFI"

// For the following credentials, see examples/Authentications/SignInAsUser/EmailPassword/EmailPassword.ino
/* 2. Define the API Key */
#define API_KEY "API-FIREBASE"
/* 3. Define the RTDB URL */
#define DATABASE_URL "URL-FIREBASE" //<databaseName>.firebaseio.com or <databaseName>.<region>.firebasedatabase.app
/* 4. Define the user Email and password that alreadey registerd or added in your project */
#define USER_EMAIL "CREDENCIAL-FIREBASE"
#define USER_PASSWORD "CEDENCIAL-FIREBASE"

// Define Firebase Data object
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void conectarWiFi()
{
    Serial.print("Conectando-se à rede WiFi: ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    for (uint8_t i = 0; i < 20 && WiFi.status() != WL_CONNECTED; i++)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi conectado com sucesso!");
    Serial.print("Endereço IP: ");
    Serial.println(WiFi.localIP());
}

void setupComunicacao()
{
    conectarWiFi();
    Serial.printf("Firebase Client v%s\n\n", FIREBASE_CLIENT_VERSION);

    /* Assign the api key (required) */
    config.api_key = API_KEY;

    /* Assign the user sign in credentials */
    auth.user.email = USER_EMAIL;
    auth.user.password = USER_PASSWORD;

    /* Assign the RTDB URL (required) */
    config.database_url = DATABASE_URL;

    /* Assign the callback function for the long running token generation task */
    config.token_status_callback = tokenStatusCallback; // see addons/TokenHelper.h

    // Comment or pass false value when WiFi reconnection will control by your code or third party library e.g. WiFiManager
    Firebase.reconnectNetwork(true);

    // Since v4.4.x, BearSSL engine was used, the SSL buffer need to be set.
    // Large data transmission may require larger RX buffer, otherwise connection issue or data read time out can be occurred.
    fbdo.setBSSLBufferSize(4096 /* Rx buffer size in bytes from 512 - 16384 */, 1024 /* Tx buffer size in bytes from 512 - 16384 */);

    // Or use legacy authenticate method
    // config.database_url = DATABASE_URL;
    // config.signer.tokens.legacy_token = "<database secret>";

    // To connect without auth in Test Mode, see Authentications/TestMode/TestMode.ino

    //////////////////////////////////////////////////////////////////////////////////////////////
    // Please make sure the device free Heap is not lower than 80 k for ESP32 and 10 k for ESP8266,
    // otherwise the SSL connection will fail.
    //////////////////////////////////////////////////////////////////////////////////////////////

    Firebase.begin(&config, &auth);

    Firebase.setDoubleDigits(5);

    // Network reconnect timeout (interval) in ms (10 sec - 5 min) when network or WiFi disconnected.
    config.timeout.networkReconnect = 10 * 1000;

    // Socket connection and SSL handshake timeout in ms (1 sec - 1 min).
    config.timeout.socketConnection = 10 * 1000;

    // Server response read timeout in ms (1 sec - 1 min).
    config.timeout.serverResponse = 10 * 1000;

    // RTDB Stream keep-alive timeout in ms (20 sec - 2 min) when no server's keep-alive event data received.
    config.timeout.rtdbKeepAlive = 45 * 1000;

    // RTDB Stream reconnect timeout (interval) in ms (1 sec - 1 min) when RTDB Stream closed and want to resume.
    config.timeout.rtdbStreamReconnect = 1 * 1000;

    // RTDB Stream error notification timeout (interval) in ms (3 sec - 30 sec). It determines how often the readStream
    // will return false (error) when it called repeatedly in loop.
    config.timeout.rtdbStreamError = 3 * 1000;

    // You can use TCP KeepAlive in FirebaseData object and tracking the server connection status, please read this for detail.
    // https://github.com/mobizt/Firebase-ESP32#about-firebasedata-object
    // fbdo.keepAlive(5, 5, 1);

    /** Timeout options.



    Note:
    The function that starting the new TCP session i.e. first time server connection or previous session was closed, the function won't exit until the
    time of config.timeout.socketConnection.

    You can also set the TCP data sending retry with
    config.tcp_data_sending_retry = 1;

    */
}

void firebaseLoop()
{
    Firebase.ready();
}

bool pubDadoSensorFirebase(const String &path, const String &valor)
{
    if (Firebase.ready())
    {
        Firebase.getBool(fbdo, path.c_str());
        if (fbdo.boolData())
        {
            Serial.printf("Dado enviado com sucesso: %s => %s\n", path.c_str(), valor.c_str());
            return true;
        }
        else
        {
            Serial.printf("Falha ao enviar dado: %s\n", fbdo.errorReason().c_str());
            return false;
        }
    }
}

void buscarDadosFirebase()
{
    if (Firebase.ready())
    {
        char prog[] = {'h', 'm', 'r'};

        for (uint8_t c = 1; c <= 3; c++)
        {
            for (uint8_t i = 1; i <= 3; i++)
            {
                String path = "/prog/prog";
                path += String(c);
                path += prog[i];
                Firebase.getInt(fbdo, path.c_str());

                Serial.println("Caminho: " + path + " => Valor: " + String(fbdo.intData()));
            }
        }
    }
}
