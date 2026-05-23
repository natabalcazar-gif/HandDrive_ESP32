#include <Arduino.h>
#include <WiFi.h> // Para comunuicacion por WIFI entre python y la esp32


// ========================
// WIFI
// ========================
const char* ssid = "rpi5_masterD"; // La ESP32 no puede conectarse a una red 5G
const char* password = "Qwe12345";
WiFiServer server(1234); // Servidor TCP en el puerto 1234  

WiFiClient client; //Cliente Global

// IP: 192.168.1.8
// IP:172.20.10.5


// ========================
// MOTORES
// ========================


//---- Motor 1 ---- --> El mas rapido
#define PWMB 26 //antes era el 32
#define BIN2 25
#define BIN1 32


//---- Motor 2 ---- 
#define PWMA 13 
#define AIN2 14
#define AIN1 27

//---- Motor 3 ---- mas rapido
#define PWMC 5  
#define CIN2 17
#define CIN1 18

//---- Motor 4 ----
#define PWMD 15 
#define DIN2 2
#define DIN1 4

//PIN de habilitacion de Driver--> lo conectamos a 5v


//Variables para el PWM de los motores 
int ciclo_util= 255; //Lo asignamos por serial
int ciclo_util_m2= 255; 


// COMPENSACIÓN DE MOTORES
float k1 = 0.7;  // Motor 1 reducido porque gira más rápido
float k2 = 1.00;
float k3 = 0.2;
float k4 = 0.6;  // Motor 4 reducido porque gira más rápido en la traslacion lateral

int compensarPWM(int pwmBase, float factor) {
    int pwm = pwmBase * factor;
    if (pwm > 255) pwm = 255;
    if (pwm < 0)   pwm = 0;
    return pwm;
}

//Motores
void Avanzar(int ciclo_util){
  
  // Dirección de los motores
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  digitalWrite(CIN1, HIGH);
  digitalWrite(CIN2, LOW);
  digitalWrite(DIN1, HIGH);
  digitalWrite(DIN2, LOW);
  

  //Lo asignamos por Serial
  ledcWrite(0,compensarPWM(ciclo_util, k1)); // Motor 1 con compensación
  ledcWrite(1,ciclo_util);
  ledcWrite(2,compensarPWM(ciclo_util, k3));
  ledcWrite(3,ciclo_util);
}

void Retroceder(int ciclo_util){

  // Dirección del motor
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);

  digitalWrite(CIN1, LOW);
  digitalWrite(CIN2, HIGH);   
  digitalWrite(DIN1, LOW);
  digitalWrite(DIN2, HIGH);
 
  ledcWrite(0,compensarPWM(ciclo_util, k1)); // Motor 1
  ledcWrite(1,ciclo_util); // Motor 2
  ledcWrite(2,compensarPWM(ciclo_util, k3)); // Motor 3
  ledcWrite(3,ciclo_util); // Motor 4
  
}

void Detenerse(){
  // 2️⃣ Apagar motor
  ledcWrite(0, 0);  // Apaga PWM sin cambiar el valor guardado
  ledcWrite(1, 0);  // Apaga PWM sin cambiar el valor guardado
  ledcWrite(2, 0);  // Apaga PWM sin cambiar el valor guardado
  ledcWrite(3, 0);  // Apaga PWM sin cambiar el valor guardado
}

void GirarDerecha(int ciclo_util) {
  // Strafing derecha (movimiento holonómico lateral)
  // Motor 1 y 4 adelante, Motor 2 y 3 atrás
  digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH);  // Motor 1 atrás
  digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);   // Motor 2 adelante
  
  digitalWrite(CIN1, LOW);  digitalWrite(CIN2, HIGH);  // Motor 3 atrás
  digitalWrite(DIN1, HIGH); digitalWrite(DIN2, LOW);   // Motor 4 adelante

  ledcWrite(0,  ciclo_util); // Motor 1 con compensación
  ledcWrite(1, compensarPWM(ciclo_util, 0.6));
  ledcWrite(2, compensarPWM(ciclo_util, k3));
  ledcWrite(3, compensarPWM(ciclo_util, k4));
}

void GirarIzquierda(int ciclo_util) {
  // Strafing izquierda
  // Motor 1 y 4 atrás, Motor 2 y 3 adelante
  digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);   // Motor 1 adelante
  digitalWrite(AIN1, LOW);  digitalWrite(AIN2, HIGH);  // Motor 2 atrás
  
  digitalWrite(CIN1, HIGH); digitalWrite(CIN2, LOW);   // Motor 3 adelante
  digitalWrite(DIN1, LOW);  digitalWrite(DIN2, HIGH);  // Motor 4 atrás

  ledcWrite(0, ciclo_util); // Motor 1 con compensación
  ledcWrite(1, compensarPWM(ciclo_util, 0.6));
  ledcWrite(2, compensarPWM(ciclo_util, k3));
  ledcWrite(3, compensarPWM(ciclo_util, k4));
}

void RotarDerecha(int ciclo_util) {
  // Rotación en su propio eje hacia la derecha
  digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH);  // Motor 1 atrás
  digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);   // Motor 2 adelante
  
  digitalWrite(CIN1, HIGH); digitalWrite(CIN2, LOW);   // Motor 3 adelante
  digitalWrite(DIN1, LOW);  digitalWrite(DIN2, HIGH);  // Motor 4 atrás

  ledcWrite(0, compensarPWM(ciclo_util, k1)); // Motor 1 con compensación
  ledcWrite(1, ciclo_util);
  ledcWrite(2, compensarPWM(ciclo_util, k3));
  ledcWrite(3, ciclo_util);
}

void RotarIzquierda(int ciclo_util) {
  // Rotación en su propio eje hacia la izquierda
  digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);   // Motor 1 adelante
  digitalWrite(AIN1, LOW);  digitalWrite(AIN2, HIGH);  // Motor 2 atrás
  
  digitalWrite(CIN1, LOW);  digitalWrite(CIN2, HIGH);  // Motor 3 atrás
  digitalWrite(DIN1, HIGH); digitalWrite(DIN2, LOW);   // Motor 4 adelante

  ledcWrite(0, compensarPWM(ciclo_util, k1)); // Motor 1 con compensación
  ledcWrite(1, ciclo_util);
  ledcWrite(2, compensarPWM(ciclo_util, k3));
  ledcWrite(3, ciclo_util);
}





void setup() {
  Serial.begin(115200);  //Comunicacion Serial
  delay(2000);

  //Motor 1
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  // Dirección del motor
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  //--> ledcSetup configura el canal PWM 
  // Configurar PWM en canal 0
  ledcSetup(0, 5000, 8);       // canal, frecuencia 5kHz, resolución 8 bits (0-255)
  ledcAttachPin(PWMA, 1);      // conecta PWMA al canal 1 

  //Motor 2
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  // Dirección del motor
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);

  //--> ledcSetup configura el canal PWM 
  // Configurar PWM en canal 1 --> Canales diferentes para cada motor para controlar independientemente
  ledcSetup(1, 5000, 8);       // canal, frecuencia 5kHz, resolución 8 bits (0-255)
  ledcAttachPin(PWMB, 0);      // conecta PWMB al canal 0 --> El que tiene la compensacion 

  //Motor 3
  pinMode(CIN1, OUTPUT);
  pinMode(CIN2, OUTPUT);

  // Dirección del motor
  digitalWrite(CIN1, HIGH);
  digitalWrite(CIN2, LOW);

  //--> ledcSetup configura el canal PWM 
  // Configurar PWM en canal 2 --> Canales diferentes para cada motor para controlar independientemente
  ledcSetup(2, 5000, 8);       // canal, frecuencia 5kHz, resolución 8 bits (0-255)
  ledcAttachPin(PWMC, 2);      // conecta PWMC al canal 2 

  //Motor 4
  pinMode(DIN1, OUTPUT);
  pinMode(DIN2, OUTPUT);

  // Dirección del motor
  digitalWrite(DIN1, HIGH);
  digitalWrite(DIN2, LOW);

  //--> ledcSetup configura el canal PWM 
  // Configurar PWM en canal 3 --> Canales diferentes para cada motor para controlar independientemente
  ledcSetup(3, 5000, 8);       // canal, frecuencia 5kHz, resolución 8 bits (0-255)
  ledcAttachPin(PWMD, 3);      // conecta PWMD al canal 3 



  // ========================
  // CONECTAR WIFI
  // ========================

  WiFi.begin(ssid,password);

  Serial.print("Conectando");

  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");

}



  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());

  server.begin();

}


void loop() {

  // Esperar cliente
  if (!client || !client.connected()) {

    client = server.available();
  }

  // Si hay datos
  if (client && client.available()) {

    char comando = client.read();

    Serial.print("Comando recibido: ");
    Serial.println(comando);

    //Funciones con motores
    if (comando== 'w') Avanzar(ciclo_util); 
    else if (comando== 's') Retroceder(ciclo_util);
    else if (comando== 'p') Detenerse();
    else if (comando== 'd') GirarDerecha(ciclo_util);
    else if (comando== 'a') GirarIzquierda(ciclo_util);
    else if (comando== 'e') RotarDerecha(ciclo_util);
    else if (comando== 'q') RotarIzquierda(ciclo_util);
    
  }
}//Loop 