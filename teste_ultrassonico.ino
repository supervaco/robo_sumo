// ---------------------- DEFINIÇÃO DOS PINOS ----------------------
#define trigger 9    // Pino que dispara o pulso ultrassônico
#define echo    10   // Pino que recebe o eco do pulso

// ---------------------- CONFIGURAÇÕES ----------------------
#define valores_distancia 5   // Quantidade de amostras usadas na mediana

const float DISTANCIA_MAXIMA = 400.0;  // Alcance máximo do HC-SR04 (cm), usado quando não há eco


// Calcula a distância entre o sensor e a superfície mais próxima à frente
float calcular_distancia() {

  digitalWrite(trigger, LOW);
  delayMicroseconds(2);        // Garante que o trigger começa em nível baixo

  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);  // Emite o pulso ultrassônico por 10 µs

  const unsigned long tempo = pulseIn(echo, HIGH, 30000);  // Mede o tempo de recepção do eco (timeout de 30 ms)
  const float velocidade = 0.0343;                         // Velocidade do som em cm/µs

  if (tempo == 0) return DISTANCIA_MAXIMA;  // Sem eco (timeout): nada detectado à frente

  return min(DISTANCIA_MAXIMA, (velocidade * tempo) / 2);  // (X = V.T) A onda faz o trajeto de ida e volta, então divide por 2
}


// Algoritmo de ordenação crescente de um array (bubble sort)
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


// Calcula a mediana das distâncias medidas pela função calcular_distancia
float mediana(float distancias[], int n) {
  bubble_sort(distancias, n);

  if (n % 2 == 1) {
    return distancias[n / 2];
  }

  return (distancias[n / 2 - 1] + distancias[n / 2]) / 2.0;
}


// Junta as funções do sensor ultrassônico para obter uma distância mais estável
float distancia_filtrada() {
  float amostras[valores_distancia];

  for (int i = 0; i < valores_distancia; i++) {
    amostras[i] = calcular_distancia();
    delay(30);
  }

  return mediana(amostras, valores_distancia);
}


// ---------------------- CONFIGURAÇÃO INICIAL ----------------------
void setup() {

  // Configuração dos pinos
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);

  // Inicia a comunicação serial (para ver a distância no Monitor Serial)
  Serial.begin(9600);
}


// ---------------------- LOOP PRINCIPAL ----------------------
void loop() {
  float distancia = distancia_filtrada();

  // Mostra a distância no Monitor Serial
  Serial.println(distancia);

  if(distancia_filtrada <= 20){
    
  }
}
