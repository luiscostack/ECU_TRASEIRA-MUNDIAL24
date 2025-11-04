#include <Arduino.h>

//------------------------declaracao das funcoes--------------------------------//

void Envio_velocidade();
void funcao_cinto();
void funcao_temperaturacvt();
void funcao_bateria();
void funcao_recebimento_xbee();
void Envio_CAN(int variavel, double codigo);
void mensagem(char variavel, double codigo);

//------------------------------------------------------------------------------//


// //-----------------------definicoes para o bluetooth-----------------------:
#include "BluetoothSerial.h"
BluetoothSerial SerialBT;
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

void monitorar_bluetooth(){
  if (Serial.available()) {
    SerialBT.write(Serial.read());
  }
  if (SerialBT.available()) {
    Serial.write(SerialBT.read());
  }
  delay(20);
}
//--------------------------------------------------------//

//-----------------------funcao Hall-----------------------//
 const byte pin_hall_traseiro =33; 
 unsigned long tempo_traseiro = 0;
 int vel_traseira=0;

void funcao_velocidade_hall() {

     if(millis()-tempo_traseiro > 6.5){
      tempo_traseiro = millis() - tempo_traseiro;
      vel_traseira=395/tempo_traseiro;
      tempo_traseiro = millis();
    }
}
//-----------------------------------------------------------//
unsigned long tempo_velocidade_Xbee=0;
void Envio_velocidade(){
  if(millis()-tempo_velocidade_Xbee > 100){
    Envio_CAN(vel_traseira,0x1);
    tempo_velocidade_Xbee=millis();
  }
  }

//---------------------------------------------------------------------//

#include "HardwareSerial.h"

//-----------------------definicoes sinal motor/RPM-----------------------:
int rpm = 0;
#define pin_motor 27
int ultimo_envio_rpm = 0;
long rotationPeriod = 0;
int contador = 0;

void funcao_rpm(){  
 
  if (millis() - ultimo_envio_rpm > 15){
  contador++;
    rotationPeriod = millis() - rotationPeriod;
    rotationPeriod > 10 ? rpm = 60000/rotationPeriod : rpm = 0 ;
    if (rpm>4200){rpm = 4200;}
    rotationPeriod = millis();
    ultimo_envio_rpm = millis();
  }
}

 
//-----------------------definicoes Cinto de seguranca-----------------------:
int pin_cinto = 13;
int estado_cinto=0;

//---------------------------------------------------------------------//x

//-----------------------funcoes para o Cinto-----------------------//

void funcao_cinto(){
  estado_cinto = digitalRead(pin_cinto);
  Envio_CAN(estado_cinto,0x4);
  SerialBT.print(estado_cinto);
}


//-----------------------Definicoes  Temperatura da CVT / MLX/ sensor de temperatura da cvt-----------------------:
#include <Wire.h>
#include <Adafruit_MLX90614.h>

Adafruit_MLX90614 mlx = Adafruit_MLX90614();

int temperatura_cvt;

//-----------------------Função Temperatura da CVT-----------------------:

void funcao_temperaturacvt(){
  temperatura_cvt = int(mlx.readObjectTempC());
  Envio_CAN(temperatura_cvt,0x5);
}


//-----------------------definicoes para a bateria-----------------------:
int   pin_bateria = 26;
int   tensao_bateria;
int   bateria_critica;

//-----------------------funcao bateria-----------------------//
void funcao_bateria() {
  
  //tensao_bateria = 1;//random(1,100);//analogRead(pin_bateria); //Leitura da tensão da bateria
  tensao_bateria =  tensao_bateria/100;
  
  if (tensao_bateria <= 3376){
    bateria_critica = 1;
  } else {
    bateria_critica = 0;
  }
  Envio_CAN(bateria_critica,0x2);
 
}
//---------------------------------------------------------------------//


//-----------------------definicoes servo/afogador-----------------------:
#include <ESP32Servo.h>
static const int servoPin = 23;
Servo servo1;
int angulo = 0;
int passo_angulo = 1;
int angulo_min =0;
int angulo_max = 180;
int ultimo_tempo_afogador = 0;
int ultimo_tempo_afogador_2 = 0;
int botao_afogador=0;

//---------------------------------------------------------------------//

//-----------------------funcao servo/afogador-----------------------//

 //-----------//Zerando afogador//-----------
void zerar_afogador(){
    servo1.write(angulo);
    //delay(5);
  
}
void funcao_afogador(){
  if(botao_afogador == 1 and angulo < 5){
    for(angulo = 0; angulo <= angulo_max; angulo = angulo + passo_angulo) {
      if(millis()-ultimo_tempo_afogador > 200){
       servo1.write(angulo);
       ultimo_tempo_afogador = millis();
      }
    }
  }
  if(botao_afogador == 0 and angulo>175){
    for( angulo = 86; angulo >= angulo_min; angulo = angulo - passo_angulo) { //angulo -=passo_angulo
      if(millis()-ultimo_tempo_afogador_2 > 200){
        servo1.write(angulo);
        ultimo_tempo_afogador_2 = millis();
    }
  }
}
}


//-----------------------velocidade-----------
 int velocidade_hall=0;

int hall1, hall2;
//------------------------------------------


//-----------------------definicoes Xbee-----------------------:

#include "HardwareSerial.h"//Responsavel por configurar as portas RX1,TX1 e RX2,TX2 do ESP32(Semelhante a SoftwareSerial do Arduino UNO)
#define RXD2 17//Configura o GPIO17(TX) para receber o RX do Xbee ou LoRa 1W
#define TXD2 16 //Configura o GPIO16(RX) para receber o TX do Xbee ou LoRa 1W
HardwareSerial xbee_serial(2);//Define a função das portas Seriais 2

int velocidade_media=velocidade_hall;

//velocidade_3_hall2
//RPM
//tensao_bateria
//nivel_combustivel
//estado_cinto

int mint = 0;//para recebimento da mensagem da telemetria
int Cnt_Pos = 0;
int posicao = 0;
char m = '0';
char mensagem_box = '0';

long int ultimo_envio_xbee = 0;
//Funções de transmissão
void printXbee();
void debug_Serial(); 
//FIM das funções de transmissões
//---------------------------------------------------------------------//

//-----------------------Funcoes do XBEE-----------------------:

void printXbee() {
  
    if (millis() - ultimo_envio_xbee >= 100) {
      xbee_serial.print(10); xbee_serial.print(","); xbee_serial.println(velocidade_media);// por equanto n tem nenhuma funcao calculando isso
     xbee_serial.print(11); xbee_serial.print(","); xbee_serial.println(velocidade_hall);//vai ser a velocidade do eixo traseiro
      xbee_serial.print(12); xbee_serial.print(","); xbee_serial.println(rpm);
//      xbee_serial.print(13); xbee_serial.print(","); xbee_serial.println((String)nivel_combustivel);
      xbee_serial.print(14); xbee_serial.print(","); xbee_serial.println((String)temperatura_cvt);
      xbee_serial.print(15); xbee_serial.print(","); xbee_serial.println(estado_cinto);
      xbee_serial.print(21); xbee_serial.print(","); xbee_serial.println(hall1);
      xbee_serial.print(22); xbee_serial.print(","); xbee_serial.println(tensao_bateria);
      ultimo_envio_xbee = millis();
    }
}
//-------------------------------------------------------------------------------------------------------------------------------------------------// 
void funcao_recebimento_xbee(){
  /*Transmissão para o pc */
  printXbee();
  /*FIM da transmissão*/
   //Serial.println(mensagem_box);
  if (xbee_serial.available() > 0) {
    //Serial.println(XbeeSerial.read());
    //if(XbeeSerial.read()== 'r' || XbeeSerial.read()== 'g'|| XbeeSerial.read()== 'p'|| XbeeSerial.read()== 'b'||XbeeSerial.read()== 'y'){
    mint = xbee_serial.read();
    m = char(mint);
    Serial.println(mint);
    Serial.println(m);
    Serial.println("-------------------------");
    
    switch (m) {
      case 'r':
        Serial.println("VA PARA O BOX"); 
        mensagem_box = 'r'; 
        break;
      case 'p':
        Serial.println("DEVAGAR");
        mensagem_box = 'p';
        break;
      case 'b':
        Serial.println("ABASTEÇA");
        mensagem_box = 'b';
        break;
      case 'y':
        Serial.println("ATENCAO");
        mensagem_box = 'y';
        break;
      case 'g':
        Serial.println("ACELERE");
        mensagem_box = 'g';
        break;
      default:
        posicao = mint;
        Serial.print("Posicao: "); Serial.println(posicao);
        break;
    }
        
  }
     if(Cnt_Pos < 10 && (mensagem_box == m)){
      Cnt_Pos++;
      }
     else{
        mensagem_box = 'w';
        Cnt_Pos = 0;
        }

//        mensagem(mensagem_box,0x8);
          mensagem('g',0x8);
}



#include <CAN.h>


 void Envio_CAN(int variavel, double codigo){
 
    CAN.beginExtendedPacket(codigo);
    CAN.write(variavel);
    CAN.endPacket();
    delay(10);
  
  }
void mensagem(char variavel, double codigo){
  
    CAN.beginExtendedPacket(codigo);
    CAN.write(variavel);
    CAN.endPacket();
    delay(10);
  
  
  }

//--------------------------------------------------------//
int buffer_rpm[2];


void funcao_envio_rpm(){
 
  buffer_rpm[0]=rpm%100;
  buffer_rpm[1]=(rpm-buffer_rpm[0])/100;
  
  byte can_rpm[5] = {buffer_rpm[0], buffer_rpm[1]};
      
    CAN.beginPacket(0x6);
    CAN.write(buffer_rpm[0]);
    CAN.write(buffer_rpm[1]);
    CAN.endPacket();   
    delay(10);
  }



  
 void Ler_CAN(){
 int packetSize = CAN.parsePacket();
 int x;
  if (packetSize) {
   
    
      //Imprime os dados somente se o pacote recebido não foi de requisição
      while (CAN.available()) {
        x=(int)CAN.read();
        
        switch(CAN.packetId()){
          case 7:
           botao_afogador=x;
          case 8:
          velocidade_hall=x;  

          default:
            break;
        }  
       
     }   
    }
}



void setup() {
  Serial.begin(115200);
//----------------------------------tudo ok aqui--------------------------
  mlx.begin();
  servo1.attach(servoPin);
  xbee_serial.begin(9600, SERIAL_8N1, RXD2 , TXD2); //Inicializa a leitura dos dados do Xbee=
  xbee_serial.println();

  pinMode(pin_hall_traseiro, INPUT_PULLUP);
  pinMode(pin_bateria, INPUT);
  pinMode(pin_cinto, INPUT);
  pinMode(pin_motor, INPUT_PULLUP);
  pinMode(servoPin, INPUT_PULLUP);  
  
  attachInterrupt(pin_motor, funcao_rpm,FALLING);
  attachInterrupt(digitalPinToInterrupt(pin_hall_traseiro), funcao_velocidade_hall, FALLING);

  
  zerar_afogador();

//---------------------------------------------------------------------------------
  
  //inicializacao can
  CAN.setPins(5,4);
  
  while (!Serial);

  

  // start the CAN bus at 500 kbps
  if (!CAN.begin(500E3)) {
    Serial.println("Starting CAN failed!");
    while (1);
  }
  //-----------------------------------------------------------------------//
 
  //-----------------------------Blutooth----------------------------------//
  SerialBT.begin("ECU_Traseira"); //Bluetooth device name
 //-----------------------------------------------------------------------//

  //--------------------------Temperatura CVT-------------------------------//
  Serial.println("Adafruit MLX90614 test");

  if (!mlx.begin()) {
    Serial.println("Error connecting to MLX sensor. Check wiring.");
    //while (1);
  };

  Serial.print("Emissivity = "); Serial.println(mlx.readEmissivity());
  //-----------------------------------------------------------------------//
  
}

void loop() {

  Envio_velocidade();
  funcao_bateria();
  funcao_cinto();
  //funcao_temperaturacvt();   
  funcao_envio_rpm();
  funcao_recebimento_xbee();
  printXbee();   
  funcao_afogador();
  Ler_CAN();
  if(millis() - rotationPeriod>6000){
    rpm=0;
    }
  if(millis()-tempo_traseiro>580){
    vel_traseira=0;
    }
}