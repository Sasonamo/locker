#include <Adafruit_Fingerprint.h> // se incluye la librería <Adafruit_Fingerprint.h> (esta es la librería que maneja la huella)
#include <SoftwareSerial.h> // se incluye la libreria SoftwareSerial.h que permite que se utilicen varios pines del arduino como puerto serial 

// se definen los pines del sensor de huella digital como seriales (para que funcione el sensor)
SoftwareSerial mySerial(3, 4); // se crea el objeto  mySerial, en el que 3 es Rx y 4 es Tx 

// Se crea un objeto con el nombre "finger", y se define que usará el puerto mySerial
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

int buzzer = 8; // Se define que el buzzer va conectado al pin 8 del arduino
int cerradura = 9; // Se define que el solenoide va conectado al pin 9 del arduino
int led_Rojo = 10; // Se define que el led rojo va conectado al pin 10 del arduino
int led_Amarillo = 11; // Se define que el led amarillo va conectado al pin 11 del arduino
int led_Verde = 12; // Se define que el led verde va conectado al pin 12 del arduino


void setup() {
  Serial.begin(9600); // se establece la velocidad de comunicación con el monitor serial
  finger.begin(57600); // se establece la velocidad de comunicación con el sensor de huella 

  pinMode(led_Rojo, OUTPUT);  // se define al led rojo como salida 
  digitalWrite(led_Rojo, LOW); // se define el estado inicial del led rojo como low (es decir, apagado)
  pinMode(led_Amarillo, OUTPUT); // se define al led amarillo como salida 
  digitalWrite(led_Amarillo, LOW); // se define el estado inicial del led amarillo como low (es decir, apagado)
  pinMode(led_Verde, OUTPUT); // se define al led verde como salida 
  digitalWrite(led_Verde, LOW); // se define el estado inicial del led verde como low (es decir, apagado)
  pinMode(buzzer, OUTPUT); // se define buzzer como salida 
  digitalWrite(buzzer, LOW); // se define el estado inicial del buzzer como low (es decir, apagado)
  pinMode(cerradura, OUTPUT);  // se define la cerradura solenoide como salida
  digitalWrite(cerradura, LOW); // se define el estado inicial de la cerradura como low (es decir, apagada)

  Serial.println("Iniciando sistema..."); // esto imprime en el monitor serial "Iniciando sistema" nos sirve como indicador de que está corriendo el código 

  if (finger.verifyPassword()) { // acá se llama a la función finger.verifyPassword (permite saber si el sensor está conectado), si esta es true: 
    Serial.println("Sensor listo"); // se imprime en el monitor serial "Sensor listo"
  } else { // sino
    Serial.println("Error con el sensor"); // se imprime en el monitor serial "Error con el sensor"
    while (1); // Detiene el bucle infinito del programa
  }
}
  void loop() { // acá comienza como tal la función que da vida al circuito 
  int resultado = leerHuella(); // se le asigna a la variable el valor que se de en la función "leerHuella"

  if (resultado > 0) { // si el resultado es mayor a 0  (si la huella se encuentra registrada)
    Serial.print("Huella detectada, ID: "); // se imprime "Huella detectada, ID: *Inserte numero de ID* "
    Serial.println(resultado); // se imprime el valor asignado a la variable resultado 
    digitalWrite(led_Verde, HIGH); // se prende el led verde 
    digitalWrite(buzzer, HIGH); // se prende el buzzer 
    delay(200); // se esperan 2 segundos
    digitalWrite(buzzer, LOW); // se apaga el buzzer 
    digitalWrite(led_Verde, LOW); // se apaga el led verde 
    digitalWrite(cerradura, HIGH); // se prende la cerradura (le permite abrir)
    delay(3000); // se espera 30 segundos 
    digitalWrite(cerradura, LOW); // vuelve a apagarse la cerradura (se cierra) 
  } 
  else if (resultado == 0) { // esto se define para evitar que el circuito haga cosas extrañas si no ha sido ingresada una huella
  }
  else if (resultado == -1) { // si la variable resultado es igual a -1 (si el sensor no lee bien la huella)

    digitalWrite(led_Amarillo, HIGH); // se prende el led amarillo 

    for (int i = 0; i < 2; i++) { // se define una función con el ciclo for para que el código dentro del mismo se ejecute dos veces 
      digitalWrite(buzzer, HIGH); // prende el buzzer 
      delay(200); // espera 0.2 segundos 
      digitalWrite(buzzer, LOW); // apaga el buzzer 
      delay(200); // espera otros 0.2 segundos 
    }
    digitalWrite(led_Amarillo, LOW); // apaga el led amarillo 

  } 
  else{ // en caso de que sea distinto de los casos definidos (que la huella no se encuentre en la base de datos) : 

    Serial.println("Huella no reconocida"); // Imprime en el monitor serial "Huella no reconocida"
    digitalWrite(led_Rojo, HIGH); // prende el led rojo 

    for (int i = 0; i < 3; i++) { // se define un ciclo que permite que el código de dentro se ejecute 3 veces (que el buzzer pite 3 veces)
      digitalWrite(buzzer, HIGH); // se prende el buzzer 
      delay(200); // se esperan 0.2 segundos 
      digitalWrite(buzzer, LOW); // se apaga el buzzer 
      delay(200); // se esperan otros 0.2 segundos 
    }
    digitalWrite(led_Rojo, LOW); // apaga el led rojo 
  }
}


int leerHuella() { // se define la función leer huella 

// Acá entramos a territorio desconocido, el código de la función de la huella incluye funciones especifícas de la librería Adafruit_Fingerprint.h
// Explico brevemente el proceso que sigue el sensor para poder detectar la huella: 
// la función finger.getImage le indica al sensor que tome la imagen de la huella que le pongan 
// la función finger.image2Tz convierte la imagen tomada a un modelo matemático más entendible para el sensor 
// la función finger.fingerFastSearch compara el modelo tomado por finger.image2Tz con su base de datos para buscar coincidencias 

  int huella = finger.getImage(); // se define a la variable huella como el resultado de la función finger.getImage()

  if (huella == FINGERPRINT_NOFINGER) { // si no se ha puesto la huella
    return 0; // devuelve 0 
  }

  if (huella == FINGERPRINT_IMAGEMESS) { // si el sensor tiene un error durante la lectura de la huella
    Serial.println("Imagen borrosa "); // se imprime en el monitor serial "Imagen borrosa"
    return -1; // devuelve -1 
  }

  huella = finger.image2Tz(); // acá convertimos la imagen tomada en el modelo matemático que entiende el sensor 
  if (huella != FINGERPRINT_OK) {  // si la huella no queda bien procesada en el sistema 
    Serial.println("Error al procesar imagen"); // se imprime "Error al procesar imagen"
    return 0; // devuelve 0 
  }

  huella = finger.fingerFastSearch(); // acá buscamos en la base de datos del sensor a ver si la imagen tomada coincide con las registradas
  if (huella != FINGERPRINT_OK) { // si la huella no se encuentra registrada 
    return -2; // devuelve -2 
  }

  return finger.fingerID; // si la huella se encuentra registrada en la base de datos, la función devolverá el valor equivalente al registro de la huella tomada 
}