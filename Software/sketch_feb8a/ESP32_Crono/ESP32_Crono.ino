#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

/* =====================================================
   PINES
===================================================== */
#define PIN_LED_IR     4
#define PIN_IR_RX      2
#define PIN_BOTON      1

#define PIN_I2C_SDA    9
#define PIN_I2C_SCL    8

/* =====================================================
   WIFI AP
===================================================== */
#define WIFI_SSID "Crono Tapete 02"
#define WIFI_PASS "Tapete_02"

/* =====================================================
   PWM IR
===================================================== */
#define IR_PWM_FREQ    38000
#define IR_PWM_RES     8
#define IR_PWM_DUTY    128

/* =====================================================
   ANTIRREBOTE IR
===================================================== */
#define IR_DEBOUNCE_MS 5000

/* =====================================================
   OLED
===================================================== */
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* =====================================================
   SERVIDORES
===================================================== */
WebServer server(80);
WebSocketsServer webSocket(81);

/* =====================================================
   ESTADOS
===================================================== */
enum CronoState {
  CRONO_LISTO,
  CRONO_RUNNING,
  CRONO_STOPPED
};

CronoState estado = CRONO_LISTO;

/* =====================================================
   CRONÓMETRO
===================================================== */
unsigned long tStart = 0;
unsigned long tStop  = 0;

/* =====================================================
   FLAGS ISR
===================================================== */
volatile bool botonFlag = false;
volatile bool irFlag    = false;

/* =====================================================
   CONTROL ARMADO INICIAL
===================================================== */
bool armadoInicial = false;

/* =====================================================
   IR
===================================================== */
unsigned long lastIrTime = 0;

/* =====================================================
   HTML
===================================================== */
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Cronómetro ESP32</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{
  font-family:Arial,sans-serif;
  background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);
  min-height:100vh;
  display:flex;
  align-items:center;
  justify-content:center;
}
.container{
  background:white;
  border-radius:20px;
  padding:40px;
  box-shadow:0 20px 60px rgba(0,0,0,0.3);
  text-align:center;
  min-width:350px;
}
h1{
  color:#333;
  margin-bottom:30px;
  font-size:1.8rem;
}
.time{
  font-size:4rem;
  font-weight:bold;
  color:#667eea;
  font-family:'Courier New',monospace;
  letter-spacing:3px;
  padding:20px;
  background:#f5f5f5;
  border-radius:15px;
  margin-bottom:20px;
}
.estado{
  font-size:1.2rem;
  padding:15px;
  border-radius:10px;
  margin-bottom:20px;
  font-weight:bold;
}
.estado-inicial{
  background:#ffc107;
  color:#333;
}
.estado-listo{
  background:#4caf50;
  color:white;
}
.estado-running{
  background:#2196f3;
  color:white;
}
.estado-stopped{
  background:#f44336;
  color:white;
}
.btn-control{
  background:#667eea;
  color:white;
  border:none;
  padding:15px 40px;
  font-size:1.1rem;
  border-radius:10px;
  cursor:pointer;
  font-weight:bold;
  transition:all 0.3s;
  box-shadow:0 4px 10px rgba(0,0,0,0.2);
}
.btn-control:hover{
  background:#5568d3;
  transform:translateY(-2px);
  box-shadow:0 6px 15px rgba(0,0,0,0.3);
}
.btn-control:active{
  transform:translateY(0);
}
.btn-control:disabled{
  background:#ccc;
  cursor:not-allowed;
  transform:none;
}
</style>
</head>
<body>

<div class="container">
  <h1>Cronómetro Tapete XX</h1>
  
  <div id="estado" class="estado estado-inicial">
    Sistema sin armar
  </div>
  
  <div id="time" class="time">00:00.000</div>
  
  <button id="btnArmar" class="btn-control" onclick="armar()">
    ARMAR
  </button>
</div>

<script>
let ws;
let armado=false;
let estadoActual="";

function conectarWS(){
  ws=new WebSocket("ws://"+location.hostname+":81");
  
  ws.onopen=()=>{
    console.log("WebSocket conectado");
  };
  
  ws.onclose=()=>{
    console.log("Reconectando...");
    setTimeout(conectarWS,2000);
  };

  ws.onmessage=e=>{
    const msg=e.data;
    
    if(msg.startsWith("time:")){
      document.getElementById("time").innerText=msg.substring(5);
    }
    
    if(msg.startsWith("estado:")){
      const partes=msg.substring(7).split(",");
      armado=(partes[0]==="1");
      estadoActual=partes[1];
      
      const estadoDiv=document.getElementById("estado");
      const btnArmar=document.getElementById("btnArmar");
      
      if(!armado){
        estadoDiv.className="estado estado-inicial";
        estadoDiv.innerText="Sistema sin armar - Pulsa el botón";
        btnArmar.innerText="ARMAR";
        btnArmar.disabled=false;
      }else{
        if(estadoActual==="LISTO"){
          estadoDiv.className="estado estado-listo";
          estadoDiv.innerText="✓ LISTO - Rompe el haz para iniciar";
          btnArmar.disabled=true;
        }else if(estadoActual==="RUNNING"){
          estadoDiv.className="estado estado-running";
          estadoDiv.innerText="▶ EN MARCHA";
          btnArmar.disabled=true;
        }else if(estadoActual==="STOPPED"){
          estadoDiv.className="estado estado-stopped";
          estadoDiv.innerText="■ DETENIDO - Pulsa botón para reiniciar";
          btnArmar.innerText="REINICIAR";
          btnArmar.disabled=false;
        }
      }
    }
  };
}

function armar(){
  if(ws && ws.readyState===WebSocket.OPEN){
    ws.send("boton");
  }
}

conectarWS();
</script>

</body>
</html>
)rawliteral";

/* =====================================================
   ISR
===================================================== */
void IRAM_ATTR botonISR(){ botonFlag=true; }
void IRAM_ATTR irISR(){ irFlag=true; }

/* =====================================================
   TIEMPO
===================================================== */
unsigned long getTiempo(){
  if(estado==CRONO_RUNNING) return millis()-tStart;
  if(estado==CRONO_STOPPED) return tStop-tStart;
  return 0;
}

/* =====================================================
   DECLARACIONES FORWARD
===================================================== */
void sendEstado();

/* =====================================================
   ACCIONES
===================================================== */
void actionStart(){
  if(estado==CRONO_LISTO){
    tStart=millis();
    estado=CRONO_RUNNING;
    sendEstado();
  }
}

void actionStop(){
  if(estado==CRONO_RUNNING){
    tStop=millis();
    estado=CRONO_STOPPED;
    sendEstado();
  }
}

void actionReset(){
  armadoInicial = true;
  estado=CRONO_LISTO;
  tStart=tStop=0;
  sendEstado();
}

void actionBoton(){
  if(!armadoInicial){
    // Estado inicial -> ARMAR
    armadoInicial=true;
    estado=CRONO_LISTO;
    Serial.println("ARMADO");
    sendEstado();
  }
  else if(estado==CRONO_STOPPED){
    // Después de stop -> VOLVER A ARMAR
    Serial.println("RESET -> ARMADO");
    actionReset();
  }
}

/* =====================================================
   WEBSOCKET TIME
===================================================== */
void sendTimeWS(){
  unsigned long t=getTiempo();
  char buf[20];
  sprintf(buf,"time:%02lu:%02lu.%03lu",
    t/60000,(t/1000)%60,t%1000);
  webSocket.broadcastTXT(buf);
}

void sendEstado(){
  static bool lastArmado = false;
  static CronoState lastEstado = CRONO_LISTO;
  
  char buf[30];
  const char* est = 
    (estado==CRONO_RUNNING)?"RUNNING":
    (estado==CRONO_STOPPED)?"STOPPED":"LISTO";
  sprintf(buf,"estado:%d,%s",armadoInicial?1:0,est);
  webSocket.broadcastTXT(buf);
  
  if(lastArmado != armadoInicial || lastEstado != estado){
    Serial.printf("Estado: %s\n",buf);
    lastArmado = armadoInicial;
    lastEstado = estado;
  }
}

/* =====================================================
   OLED
===================================================== */
void updateOLED(){
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  if(!armadoInicial){
    display.setTextSize(2);
    display.setCursor(0,20);
    display.println("PULSA");
    display.println("BOTON");
  }else{
    display.setTextSize(1);
    display.setCursor(0,0);
    display.println(
      estado==CRONO_RUNNING?"EN MARCHA":
      estado==CRONO_STOPPED?"FINAL":"LISTO");

    unsigned long t=getTiempo();
    display.setTextSize(2);
    display.setCursor(0,20);
    display.printf("%02lu:%02lu.%03lu",
      t/60000,(t/1000)%60,t%1000);
  }

  display.display();
}

/* =====================================================
   INPUTS
===================================================== */
void handleInputs(){

  if(botonFlag){
    botonFlag=false;
    Serial.println("*** BOTON FISICO ***");
    actionBoton();
    return;
  }

  if(irFlag){
    irFlag=false;

    if(!armadoInicial){
      Serial.println("IR ignorado - no armado");
      return;
    }

    unsigned long now=millis();
    if(now-lastIrTime<IR_DEBOUNCE_MS){
      Serial.println("IR debounce");
      return;
    }
    lastIrTime=now;

    Serial.println("*** IR ***");
    
    if(estado==CRONO_LISTO){
      // Primera ruptura -> START
      Serial.println("START");
      actionStart();
    }
    else if(estado==CRONO_RUNNING){
      // Segunda ruptura -> STOP
      Serial.println("STOP");
      actionStop();
    }
    // Si está STOPPED, el IR no hace nada
  }
}

/* =====================================================
   SETUP
===================================================== */
void setup(){
  Serial.begin(115200);
  delay(100);
  Serial.println("\n=== CRONO ESP32 ===");
  
  pinMode(PIN_BOTON,INPUT_PULLUP);
  pinMode(PIN_IR_RX,INPUT_PULLUP);

  attachInterrupt(PIN_BOTON,botonISR,FALLING);
  attachInterrupt(PIN_IR_RX,irISR,FALLING);

  ledcAttach(PIN_LED_IR,IR_PWM_FREQ,IR_PWM_RES);
  ledcWrite(PIN_LED_IR,IR_PWM_DUTY);

  Wire.begin(PIN_I2C_SDA,PIN_I2C_SCL);
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);

  WiFi.softAP(WIFI_SSID,WIFI_PASS);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/",[](){
    server.send_P(200,"text/html",INDEX_HTML);
  });
  server.begin();

  webSocket.begin();
  
  webSocket.onEvent([](uint8_t num,WStype_t t,uint8_t*p,size_t len){
    if(t==WStype_CONNECTED){
      Serial.printf("Cliente #%u conectado\n",num);
      sendEstado();
      sendTimeWS();
    }
    if(t==WStype_DISCONNECTED){
      Serial.printf("Cliente #%u desconectado\n",num);
    }
    if(t==WStype_TEXT){
      String msg=(char*)p;
      Serial.printf("Mensaje WS: %s\n",msg.c_str());
      
      if(msg=="boton"){
        Serial.println("*** BOTON WEB ***");
        actionBoton();
      }
    }
  });

  updateOLED();
  Serial.println("Sistema listo");
}

/* =====================================================
   LOOP
===================================================== */
void loop(){
  server.handleClient();
  webSocket.loop();
  handleInputs();

  static unsigned long last=0;
  if(millis()-last>100){
    last=millis();
    sendTimeWS();
    sendEstado();
    updateOLED();
  }
}