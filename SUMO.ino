//falta adicionar comentários

#define enable1 3
#define enable2 6
#define IN1     4
#define IN2     5
#define IN3     7
#define IN4     8

#define trigger 9
#define echo    10

#define TCRT5000_1 A0
#define TCRT5000_2 A1

#define valores_distancia 3
#define velocidade_max    255
#define distancia_minima  40

const float DISTANCIA_MAXIMA = 400.0;

float calcular_distancia(){

  digitalWrite(trigger, LOW);
  delayMicroseconds(2);

  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);

  const unsigned long tempo = pulseIn(echo, HIGH, 30000);
  const float velocidade = 0.0343;

  if (tempo == 0) return DISTANCIA_MAXIMA;

  return min(DISTANCIA_MAXIMA, (velocidade * tempo) / 2);
}

void bubble_sort(float v[], int n){
  for (int i = 0; i < n - 1; i++){
    bool trocou = false;

    for (int j = 0; j < n - 1 - i; j++){
      if (v[j] > v[j + 1]){
        float tmp = v[j];
        v[j] = v[j + 1];
        v[j + 1] = tmp;
        trocou = true;
      }
    }

    if (!trocou) break;
  }
}

float mediana(float distancias[], int n){
  bubble_sort(distancias, n);

  if (n % 2 == 1){
    return distancias[n / 2];
  }
  return (distancias[n / 2 - 1] + distancias[n / 2]) / 2.0;
}

float distancia_filtrada(){
  float amostras[valores_distancia];

  for (int i = 0; i < valores_distancia; i++){
    amostras[i] = calcular_distancia();
    delay(60);
  }

  return mediana(amostras, valores_distancia);
}

void avancar(int velocidade){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void regredir(int velocidade){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void parar(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(enable1, 255);
  analogWrite(enable2, 255);
}

#define distancia_deteccao 40
#define velocidade_giro    150
#define tempo_giro         80
#define tempo_freio        40

void girar_direita(int velocidade){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void girar_esquerda(int velocidade){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(enable1, velocidade);
  analogWrite(enable2, velocidade);
}

void buscar_alvo(){
  while (true){

    girar_direita(velocidade_giro);
    unsigned long inicio = millis();
    while (millis() - inicio < tempo_giro){
    }

    parar();
    inicio = millis();
    while (millis() - inicio < tempo_freio){
    }

    float distancia = distancia_filtrada();
    Serial.println(distancia);

    if (distancia <= distancia_deteccao) return;
  }
}

void atacar(){
  avancar(velocidade_max);

  while (distancia_filtrada() <= distancia_deteccao){
  }

  parar();
}

void buscar_e_atacar(){
  buscar_alvo();
  atacar();
}

int LIMIAR = 500;

const bool verificador = true;

const int AMOSTRAS = 5;

int lerSensor(int pino) {
  long soma = 0;
  for (int i = 0; i < AMOSTRAS; i++) {
    soma += analogRead(pino);
    delay(2);
  }
  return soma / AMOSTRAS;
}

bool verificar_linha(int valor){
  if (verificador) {
    return (valor > LIMIAR);
  } else {
    return (valor < LIMIAR);
  }
}

bool linha_detectada(){
  return verificar_linha(lerSensor(TCRT5000_1)) || verificar_linha(lerSensor(TCRT5000_2));
}

#define velocidade_recuo 200
#define tempo_recuo      300
#define tempo_giro_fuga  250

void fugir_da_linha(){
  parar();
  delay(tempo_freio);

  regredir(velocidade_recuo);
  delay(tempo_recuo);

  girar_direita(velocidade_giro);
  delay(tempo_giro_fuga);

  parar();
}

void atacar_seguro(){

  if (linha_detectada()){
    fugir_da_linha();
    return;
  }

  avancar(velocidade_max);

  while (true){
    float amostras[valores_distancia];

    for (int i = 0; i < valores_distancia; i++){
      amostras[i] = calcular_distancia();

      unsigned long inicio = millis();
      while (millis() - inicio < 60){
        if (linha_detectada()){
          fugir_da_linha();
          return;
        }
      }
    }

    if (mediana(amostras, valores_distancia) > distancia_deteccao) break;
  }

  parar();
}

void buscar_e_atacar_seguro(){
  buscar_alvo();
  atacar_seguro();
}

void testar_sensores_linha(){
  int valor1 = lerSensor(TCRT5000_1);
  int valor2 = lerSensor(TCRT5000_2);

  Serial.print("A0: ");
  Serial.print(valor1);
  Serial.print(verificar_linha(valor1) ? " -> PRETO" : " -> BRANCO");

  Serial.print("   |   A1: ");
  Serial.print(valor2);
  Serial.println(verificar_linha(valor2) ? " -> PRETO" : " -> BRANCO");

  delay(200);
}

void setup(){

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

void loop(){

  buscar_e_atacar_seguro();
}