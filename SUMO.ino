#define enable1 3
#define enable2 10
#define IN1     4
#define IN2     5
#define IN3     8
#define IN4     9

#define trigger 11
#define echo    12

#define TCRT5000_1 A0
#define TCRT5000_2 A1

#define valores_distancia 3
#define velocidade_max    255
#define distancia_minima  40

const float DISTANCIA_MAXIMA = 400.0;

// calcula a distancia do objeto mais proximo a frente do sensor
float calcular_distancia() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);

  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);

  const unsigned long tempo = pulseIn(echo, HIGH, 30000);
  const float velocidade = 0.0343;

  if (tempo == 0) return DISTANCIA_MAXIMA;

  return min(DISTANCIA_MAXIMA, (velocidade * tempo) / 2.0f);
}

// Algoritmo de ordenação crescente
void bubble_sort(float v[], int n) {
  for (int i = 0; i < n - 1; i++) {
    bool trocou = false;

    for (int j = 0; j < n - 1 - i; j++) {
      if (v[j] > v[j + 1]) {
        float tmp = v[j];
        v[j] = v[j + 1];
        v[j + 1] = tmp;
        trocou = true;
      }
    }

    if (!trocou) break;
  }
}

//Função que retorna a mediana de um array
float mediana(float distancias[], int n) {
  bubble_sort(distancias, n);

  if (n % 2 == 1) {
    return distancias[n / 2];
  }
  return (distancias[n / 2 - 1] + distancias[n / 2]) / 2.0f;
}

// Função que calcula a mediana dos valores das distancias lidas pelo sensor
float distancia_filtrada() {
  float amostras[valores_distancia];

  for (int i = 0; i < valores_distancia; i++) {
    amostras[i] = calcular_distancia();
    delay(60);
  }

  return mediana(amostras, valores_distancia);
}

// verifica se o alvo está na distancia ideal para ataque
bool detectar_alvo() {
  if (distancia_filtrada() <= 50) {
    return true;
  } else {
    return false;
  }
}

void avancar(int velocidade) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void regredir(int velocidade) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void parar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(enable1, 255);
  analogWrite(enable2, 255);
}

void girar_direita(int velocidade) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void girar_esquerda(int velocidade) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void busca() {
  int verificador = 0;

  while (verificador == 0) {
    if (!detectar_alvo()) {
      girar_direita(velocidade_max);
    } else {
      parar();
      verificador = 1;
    }
  }
}

void atacar() {
  int verificador_ataque = 0;

  while (verificador_ataque == 0) {
    if (!detectar_alvo()) {
      parar();
      verificador_ataque = 1;
    } else {
      avancar(velocidade_max);
    }
  }
}

void buscar_atacar() {
  busca();
  atacar();
}

void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(enable1, OUTPUT);
  pinMode(enable2, OUTPUT);

  Serial.begin(9600);
}

void loop() {
}
