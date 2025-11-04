# ECU Traseira 

Este repositório contém o código-fonte (firmware) para a **Unidade de Controle Eletrônico Traseira**, responsável pela **aquisição de dados de sensores críticos** do motor/transmissão e o **controle de atuadores**, como o afogador.

O projeto é construído em torno de um **ESP32** e integra comunicação via **CAN Bus**, **Bluetooth**, e **Telemetria (XBee/LoRa)**.

---

## ⚙️ Funcionalidades Principais

### Aquisição de Dados (Sensores)

* **RPM do Motor:** Leitura via interrupção (pino `pin_motor` **27**) para cálculo da rotação por minuto.
* **Velocidade Traseira (Eixo):** Leitura via Sensor Hall (pino `pin_hall_traseiro` **33**) por interrupção, para cálculo da velocidade.
* **Temperatura da CVT:** Leitura via Sensor MLX90614 (Infravermelho, I2C/Wire), armazenada na variável `temperatura_cvt`.
* **Tensão da Bateria:** Leitura Analógica (pino `pin_bateria` **26**) com lógica para detecção de bateria crítica (`bateria_critica`).
* **Cinto de Segurança:** Leitura do estado (pino `pin_cinto` **13**).

### Comunicação CAN Bus

* **Envio de Dados:** Envia periodicamente os dados dos sensores (Velocidade, RPM, Cinto, Temperatura CVT, Status da Bateria Crítica).
* **Recebimento de Dados:** Recebe comandos/dados da ECU Frontal, como:
    * Estado do botão do afogador (`botao_afogador`).
    * Velocidade lida pelo sensor Hall frontal (`velocidade_hall`).

### Controle de Atuador

* **Afogador (Choke):** Controlado por um **Servo Motor** (pino `servoPin` **23**). O ângulo é ajustado progressivamente (de 0 a 180 graus) baseado no estado do `botao_afogador` recebido via CAN.

### Comunicação Telemetria (XBee/LoRa)

* **Envio (`xbee_serial` Serial2):** Transmite dados de telemetria (Velocidade, RPM, Temperatura CVT, Estado do Cinto, Tensão) para um sistema de monitoramento externo.
* **Recebimento:** Recebe mensagens da Box (ex: 'r' - BOX, 'g' - ACELERE, etc.) via XBee/LoRa para exibição ou ação posterior.

### Comunicação Bluetooth

* **Debug:** Utiliza `BluetoothSerial` (`SerialBT`) com o nome **"ECU\_Traseira"** para monitoramento serial e debug em tempo real.
