#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>

// --- CONFIGURAÇÕES DO SENSOR ---
Adafruit_MPU6050 mpu;
const float ACELERACAO_THRESHOLD = 20.0; 
const float COMPRIMENTO_PASSADA_METROS = 1.2; 

// --- CONFIGURAÇÕES DE REDE E MQTT ---
const char* ssid = "Wokwi-GUEST"; // Rede padrão do Wokwi
const char* password = "";        // Senha em branco para a rede do Wokwi

const char* mqtt_server = "broker.hivemq.com"; // Broker MQTT público
const int mqtt_port = 1883;
const char* mqtt_topic = "passapraela/stats/jogadora1"; // Tópico para publicar os dados
const char* id_jogadora = "1"; // ID da jogadora que está usando o sensor

// --- CLIENTES DE REDE ---
WiFiClient espClient;
PubSubClient client(espClient);

// --- VARIÁVEIS DE CÁLCULO E CONTROLE ---
long stepCount = 0;
float totalDistance = 0.0;
bool highPoint = false;

// Variáveis para controlar o tempo de envio
unsigned long lastMsgTime = 0;
const long MSG_SEND_INTERVAL = 5000; // Enviar dados a cada 5 segundos

// --- FUNÇÕES ---

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());
}

// ===== FUNÇÃO ATUALIZADA =====
void reconnect_mqtt() {
  // Loop até reconectar
  while (!client.connected()) {
    Serial.print("Tentando conectar ao MQTT...");
    
    // Cria um ClientID único usando o endereço MAC do ESP32
    String clientId = "PassaPraElaClient-";
    clientId += String(WiFi.macAddress());

    // Tenta conectar usando o novo ID único
    if (client.connect(clientId.c_str())) {
      Serial.println("conectado!");
    } else {
      Serial.print("falhou, rc=");
      Serial.print(client.state());
      Serial.println(" tentando novamente em 5 segundos");
      // Espera 5 segundos antes de tentar novamente
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  // Inicializa o sensor MPU6050
  if (!mpu.begin()) {
    Serial.println("Falha ao encontrar o sensor MPU6050. Verifique a conexão!");
    while (1) { delay(10); }
  }
  Serial.println("MPU6050 Encontrado!");
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Conecta ao WiFi e configura o servidor MQTT
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  
  delay(100);
}

void loop() {
  // Garante que o cliente MQTT esteja sempre conectado
  if (!client.connected()) {
    reconnect_mqtt();
  }
  client.loop();

  // --- LÓGICA DE CONTAGEM DE PASSOS ---
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float magnitude = sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2));

  if (magnitude > ACELERACAO_THRESHOLD && !highPoint) {
    stepCount++;
    highPoint = true;
  }

  if (magnitude < (ACELERACAO_THRESHOLD * 0.8) && highPoint) {
     highPoint = false;
  }
  
  totalDistance = stepCount * COMPRIMENTO_PASSADA_METROS;

  // --- LÓGICA DE ENVIO DE DADOS VIA MQTT ---
  unsigned long now = millis();
  if (now - lastMsgTime > MSG_SEND_INTERVAL) {
    lastMsgTime = now;

    // Cria a mensagem JSON
    String payload = "{";
    payload += "\"idJogadora\":\"" + String(id_jogadora) + "\",";
    payload += "\"passos\":" + String(stepCount) + ",";
    payload += "\"distanciaMetros\":" + String(totalDistance);
    payload += "}";

    // Converte para um array de char para publicar
    char payload_char[payload.length() + 1];
    payload.toCharArray(payload_char, payload.length() + 1);

    // Publica a mensagem no tópico MQTT
    client.publish(mqtt_topic, payload_char);

    // Imprime no Serial Monitor para debug
    Serial.println("--------------------");
    Serial.println("Mensagem MQTT enviada!");
    Serial.print("Tópico: ");
    Serial.println(mqtt_topic);
    Serial.print("Payload: ");
    Serial.println(payload);
    Serial.println("--------------------");
  }
  
  delay(10);
}