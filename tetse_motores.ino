//Atribuição de pinos
#define enable1 3
#define enable2 6
#define IN1 4
#define IN2 5
#define IN3 7
#define IN4 8

//Faz os motores moverem o robô para trás
void regredir(int velocidade){

  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);

  analogWrite(enable1,velocidade);
  analogWrite(enable2,velocidade);
}

// Faz os motores moverem o robo para frente
void avancar(int velocidade){

  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
  
  analogWrite(enable1,velocidade);
  analogWrite(enable2,velocidade);
}

//Cessa a corrente que passa pelos motores, fazendo o robô ficar parado
void parar(){
  analogWrite(enable1,0);
  analogWrite(enable2,0);
}

void setup(){
  
  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
  pinMode(enable1,OUTPUT);
  pinMode(enable2,OUTPUT); 

  Serial.begin(9600);
  
}

void loop(){
  avancar(255);
  delay(3000);
  parar();
  delay(2000);

  regredir(255);
  delay(3000);
  parar();
  delay(2000);
}
