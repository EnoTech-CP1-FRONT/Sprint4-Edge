# ⚽ Passa Pra Ela: Monitoramento de Atletas com IoT 🏆
Bem-vindo ao repositório do Passa Pra Ela, um sistema inteligente que conecta dispositivos IoT (wearables) para monitorar em tempo real as estatísticas de jogadoras de futebol amador, como passos e distância percorrida, trazendo mais dados e inovação para o esporte!

---

## 📝 Descrição Completa do Problema
No futebol amador, o acompanhamento do desempenho físico das jogadoras é quase inexistente. Dados como distância percorrida, picos de aceleração e contagem de passos são fundamentais para análise técnica e preparação física, mas hoje:

- Não há coleta de dados de desempenho individual.

- A análise é puramente visual e subjetiva.

- Dificuldade em acompanhar a evolução física e prevenir lesões.

Nosso sistema resolve isso com uma solução IoT (Wearable) + Cloud + API, automatizando a coleta e envio de dados de movimento em tempo real.

---

## ✨ Visão Geral do Projeto (IoT para Monitoramento de Atletas)
Este projeto usa um ESP32 com um sensor MPU6050 para funcionar como um wearable. O dispositivo detecta os passos, calcula a distância e envia os dados via MQTT para um broker. Um script Python (iot_listener.py) ouve esse broker, recebe os dados e os encaminha (via HTTP POST) para a API Backend principal (ex: Node.js), que armazena os dados no banco de dados e os disponibiliza para a aplicação React.

📌 Novo Fluxo de Dados: ESP32 (Wearable) → WiFi → Broker MQTT → Script Python (Listener) → API Backend (Node.js) → Database → React (Website)

---

## 🛠️ Componentes Utilizados (Hardware e Software Essenciais)
🔩 Hardware (IoT Wearable)

- ESP32: Microcontrolador com WiFi para processar os dados e conectar à internet.

- Adafruit MPU6050: Sensor de movimento (acelerômetro + giroscópio) para detectar os passos.

## 💻 Software e Serviços

- Arduino IDE / PlatformIO: Para programar o ESP32.

- Broker MQTT: Um servidor para receber as mensagens (ex: broker.hivemq.com).

- Script Python (iot_listener.py): Serviço "ponte" que ouve o MQTT e envia os dados para o backend.

- Bibliotecas Python: paho-mqtt (para conectar ao broker) e requests (para enviar dados à API).

- API Backend (ex: Node.js/Express): O servidor principal que centraliza os dados (ex: rodando em localhost:3001).

- React Website: Interface web para visualização dos dados.

---

## ⚙️ Funcionamento do Dispositivo (ESP32 + MPU6050)

O código no ESP32 é responsável pela detecção e envio inicial:

- Inicialização: Conecta-se ao WiFi e ao servidor MQTT.

- Detecção de Passos:

- O MPU6050 lê continuamente os dados de aceleração.

- Se a magnitude da aceleração ultrapassar um limite (ACELERACAO_THRESHOLD), registra um passo.

- Cálculo de Distância:

- A distância total é calculada multiplicando o stepCount por um valor médio de passada (COMPRIMENTO_PASSADA_METROS).

- Envio de Dados via MQTT:

- A cada 5 segundos, o dispositivo formata os dados em JSON e os publica no tópico MQTT (ex: passapraela/stats/jogadora1).

## 🧠 Como o Sistema Funciona (Fluxo de Dados Completo)

1. Coleta de Dados: O MPU6050 no uniforme da jogadora captura os movimentos.

2. Transmissão IoT: O ESP32 processa os movimentos, detecta passos, calcula a distância e envia o payload JSON para o Broker MQTT (ex: HiveMQ).

3. Listener (Ponte): O script iot_listener.py, rodando em um servidor, está inscrito no tópico MQTT. Ele recebe a mensagem JSON instantaneamente.

4. Centralização na API: O script Python imediatamente extrai os dados (passos, distância) e o ID da jogadora do JSON. Em seguida, ele faz um request HTTP POST para a API Backend (ex: http://localhost:3001/jogadoras/1/stats-fisicas).

5. Armazenamento e Visualização: A API Backend (Node.js) recebe o POST, valida os dados e atualiza o banco de dados. O site em React consome essa API para exibir os dados atualizados para o usuário.

---

## 🐍 Serviço de Listener (iot_listener.py)
Este script Python substitui o Node-RED. Sua única função é atuar como uma "ponte" (bridge) entre o protocolo leve de IoT (MQTT) e sua API principal (HTTP).

1. Instalação de Dependências
Você precisará das bibliotecas paho-mqtt e requests:

Bash
pip install paho-mqtt requests

2. Configuração

Antes de rodar, verifique as seguintes variáveis no topo do arquivo iot_listener.py:

- MQTT_BROKER: Deve ser o mesmo do seu ESP32 (ex: broker.hivemq.com).

- MQTT_TOPIC: Deve ser o mesmo tópico que o ESP32 está publicando (ex: passapraela/stats/jogadora1).

- API_URL: Deve apontar para o endpoint correto da sua API Backend (ex: http://localhost:3001/jogadoras/{}/stats-fisicas).

3. Como Rodar

Simplesmente execute o script a partir do seu terminal:

Bash
python iot_listener.py

O script se conectará ao MQTT e ficará rodando indefinidamente, aguardando novas mensagens. Cada mensagem recebida será processada e enviada para sua API.

---

## 🌐 Integração com Website React

- O banco de dados (SQL ou NoSQL) armazena os dados recebidos pela API Backend (Node.js).

- O site em React consome essa API Backend para exibir:

- Estatísticas em tempo real (via polling ou WebSockets, se o backend implementar).

- Histórico de desempenho da jogadora.

- Comparações e dashboards.

---

## ⚠️ Observações Cruciais para o Sucesso

- Serviços Rodando: Para o fluxo completo funcionar, você precisa de 3 componentes rodando simultaneamente:

1. O ESP32 (enviando dados).

2. O Script iot_listener.py (recebendo do MQTT e enviando para a API).

3. A API Backend (Node.js) (recebendo do Python e salvando no DB).

- Broker MQTT: O código usa um broker público (broker.hivemq.com). Para um projeto real, é recomendado usar um broker privado e seguro.

- Calibração: Os valores de ACELERACAO_THRESHOLD e COMPRIMENTO_PASSADA_METROS no ESP32 são críticos para a precisão dos dados.

---

## 🤝 Equipe: Passa Pra Ela
<img src="https://avatars.githubusercontent.com/u/203848085?v=4" width="80px;" alt="Foto de Perfil do GitHub de Gabriel Akira"/><br /><sub>Gabriel Akira</sub> Gabriel Akira Borges — RM: 565191

<img src="https://avatars.githubusercontent.com/u/205759608?v=4" width="80px;" alt="Foto de Perfil do GitHub de Gustavo Santos"/><br /><sub>Gustavo Santos</sub> Gustavo Francisco Santos — RM: 561820

<img src="https://avatars.githubusercontent.com/u/160090174?v=4" width="80px;" alt="Foto de Perfil do GitHub de Mauro Carlos"/><br /><sub>Mauro Carlos</sub> Mauro Carlos — RM: 556645