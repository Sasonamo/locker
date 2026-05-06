/// ============================================================
//  PRUEBA DISPLAYS 7 SEG - MULTIPLEXADOS (cátodo común)
//  Segmentos compartidos: pines 2-8  (a, b, c, d, e, f, g)
//  Control display 1 (decenas): pin 10
//  Control display 2 (unidades): pin 11
//  Para cátodo común: LOW = display activo
// ============================================================

// Pines de segmentos compartidos {a, b, c, d, e, f, g}
const int SEG[] = {2, 3, 4, 5, 6, 7, 8};

// Pines de control (cátodo de cada display)
const int CTRL_D1 = 10; // Display 1 - decenas
const int CTRL_D2 = 11; // Display 2 - unidades

// Tabla de segmentos por dígito {a, b, c, d, e, f, g}
// 1 = encendido, 0 = apagado
const bool digitos[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

void escribirDigito(int num) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEG[i], digitos[num][i]);
  }
}

void apagarSegmentos() {
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEG[i], LOW);
  }
}

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(SEG[i], OUTPUT);
  }
  pinMode(CTRL_D1, OUTPUT);
  pinMode(CTRL_D2, OUTPUT);

  digitalWrite(CTRL_D1, HIGH);
  digitalWrite(CTRL_D2, HIGH);
  apagarSegmentos();
}

void loop() {
  // --- Prueba Display 1: cuenta 0 al 9 ---
  digitalWrite(CTRL_D2, HIGH);
  for (int n = 0; n <= 9; n++) {
    escribirDigito(n);
    digitalWrite(CTRL_D1, LOW);
    delay(700);
    digitalWrite(CTRL_D1, HIGH);
  }

  // --- Prueba Display 2: cuenta 0 al 9 ---
  digitalWrite(CTRL_D1, HIGH);
  for (int n = 0; n <= 9; n++) {
    escribirDigito(n);
    digitalWrite(CTRL_D2, LOW);
    delay(700);
    digitalWrite(CTRL_D2, HIGH);
  }
}