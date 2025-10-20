#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "CESJT";
const char* password = "itisjtsmg";
int est;
const int motorPin = 25;
const int freqMotor = 5000;
const int resolucionMotor = 8;  

//DELAY

// Configuro sv asincrono
AsyncWebServer server(80);



// No cambia la página
const char pagina_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
    <meta charset = "UTF-8">
    <head>
    <title>CONTROL DE VENTILADOR</title>
    <style>
        body{
            background-color: #ecf0f1;
            text-align: center;
        }
        .titulo{
            font-family: Arial,Black;
            color: #2c3e50;
        }
        .boton{
            height: 60px;
            width: 180px;
            border: 1px solid black;
            border-radius: 15px;
        }
        .off{
            background-color: #c0392b;
        }
        .low{
            background-color: #2980b9;
        }
        .medium{
            background-color: #27ae60;

        }
        .high{
            background-color: #f39c12;
        }
    </style>
    <body>
        <h1 class="titulo">CONTROL DE VENTILADOR</h1>
        <span>Velocidad Actual:<b> XXXX</b></span>
        <div><a href="/off"><button class="boton off">Apagado</button></a></div>
        <div><a href="/low"><button class="boton low">Baja</button></a></div>
        <div><a href="/medium"><button class="boton medium">Media</button></a></div>
        <div><a href="/high"><button class="boton high">Alta</button></a></div> 
    </body>
    </head>
</html>
)rawliteral";


// Funciones dedicadas para cada ruta (/...)

// Función para manejar la petición a la página principal (/)
void handleRootRequest(AsyncWebServerRequest *request) {
    String pagina = pagina_template; //hago una variable para no modificar a la original
    //parte para cambiar lo que dice el boton una vez que se prende o apaga
    String textoBoton;
    switch(est){
      case 1:
        textoBoton = "Apagado";
        analogWrite(motorPin, 0);
        break;
        case 2:
        textoBoton = "Baja";
        analogWrite(motorPin, 85);
        break;
        case 3:
        textoBoton = "Media";
        analogWrite(motorPin, 170);
        break;
        case 4:
        textoBoton = "Alta";
        analogWrite(motorPin, 170);
        break;
    }  
    
    //pagina.replace busca el texto y lo reemplaza con lo que pongas. 
    pagina.replace("XXXX", textoBoton);
    
    request->send(200, "text/html", pagina);
}
/*
// Función para manejar la petición de toggle (/toggle)
void handleToggleRequest(AsyncWebServerRequest *request) {
    digitalWrite(ledPin,ledEncendido);
    ledEncendido = !ledEncendido;
    request->redirect("/"); //lo mando a la ruta (/)
}
*/
void apagado(AsyncWebServerRequest *request){
  est = 1;
  request->redirect("/");
}
void baja(AsyncWebServerRequest *request){
  est = 2;
  request->redirect("/");
}
void media(AsyncWebServerRequest *request){
  est = 3;
  request->redirect("/");
}
void alta(AsyncWebServerRequest *request){
  est = 4;
  request->redirect("/");
}

void setup() {
  Serial.begin(115200);
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  // Conexion wifi como antes
  int timeout = 20; 
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(500);
    Serial.print(".");
    timeout--;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexion. Reiniciando...");
    delay(1000);
    ESP.restart();
  }
  Serial.println("\nWiFi conectado!");
  Serial.print("Dirección IP: http://");
  Serial.println(WiFi.localIP());

  // defino las rutas para las request 
  // Ahora ponemos el nombre de nuestra función dedicada
  server.on("/", HTTP_GET, handleRootRequest);
  server.on("/off", HTTP_GET, apagado);
  server.on("/low", HTTP_GET, baja);
  server.on("/medium", HTTP_GET, media);
  server.on("/high", HTTP_GET, alta);

  // Iniciar servidor
  server.begin();
}

void loop() {
  // El loop sigue libre para las tareas de hardware

}