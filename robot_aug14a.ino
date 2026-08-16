#include <Servo.h>

Servo myservo;

// --- ТВОИ КОНТАКТЫ ---
int leftMotorA = 8;
int leftMotorB = 9;
int rightMotorA = 10;
int rightMotorB = 11;

int servoPin = 4;  // S4 на расширителе
int trigPin = 2;   // S2 на расширителе
int echoPin = 3;   // S3 на расширителе

long duration;
int distance;

void setup() {
  Serial.begin(9600); // Для отладки (не обязательно)
  
  pinMode(leftMotorA, OUTPUT);
  pinMode(leftMotorB, OUTPUT);
  pinMode(rightMotorA, OUTPUT);
  pinMode(rightMotorB, OUTPUT);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myservo.attach(servoPin);
  myservo.write(90); // Ставим голову прямо при старте
  delay(1000);
}

void loop() {
  int dist = getDistance();

  // ЕСЛИ ПЕРЕД НИМ БОЛЬШЕ 30 СМ (ЧИСТО) - ЕДЕМ ВПЕРЕД
  if (dist > 30) {
    moveForward();
    myservo.write(90); // Голова смотрит прямо
  } 
  // ЕСЛИ ПЕРЕД НИМ МЕНЬШЕ 30 СМ - ТОРМОЗ И РАЗВЕДКА
  else {
    stopCar(); // Останавливаемся!
    
    // Смотрим налево
    myservo.write(180);
    delay(400);
    int leftDist = getDistance();
    
    // Смотрим направо
    myservo.write(0);
    delay(400);
    int rightDist = getDistance();
    
    // Возвращаем голову прямо
    myservo.write(90);
    
    // Сравниваем, где больше места
    if (leftDist > rightDist) {
      turnLeft();   // Если слева свободнее
    } else {
      turnRight();  // Если справа свободнее
    }
    
    delay(400); // Едет в выбранную сторону 0.4 секунды
    stopCar();  // Останавливается
    delay(200);
  }
  
  delay(50); // НЕБОЛЬШАЯ ЗАДЕРЖКА, чтобы датчик не глючил
}

// --- ФУНКЦИЯ ЗАЩИТЫ ОТ ГЛЮКОВ ---
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  int dist = duration * 0.034 / 2;

  // ЕСЛИ ДАТЧИК ОШИБСЯ (0 см или более 4 метров) - ВОЗВРАЩАЕМ БЕСКОНЕЧНОСТЬ
  if (dist == 0 || dist > 400) {
    return 999; 
  } else {
    return dist;
  }
}

// --- ДВИЖЕНИЕ ---
void moveForward() {
  digitalWrite(leftMotorA, HIGH);
  digitalWrite(leftMotorB, LOW);
  digitalWrite(rightMotorA, HIGH);
  digitalWrite(rightMotorB, LOW);
}

void stopCar() {
  digitalWrite(leftMotorA, LOW);
  digitalWrite(leftMotorB, LOW);
  digitalWrite(rightMotorA, LOW);
  digitalWrite(rightMotorB, LOW);
}

void turnLeft() {
  // ЛЕВОЕ КОЛЕСО НАЗАД, ПРАВОЕ ВПЕРЕД
  digitalWrite(leftMotorA, LOW);
  digitalWrite(leftMotorB, HIGH); 
  digitalWrite(rightMotorA, HIGH);
  digitalWrite(rightMotorB, LOW); 
}

void turnRight() {
  // ЛЕВОЕ ВПЕРЕД, ПРАВОЕ НАЗАД
  digitalWrite(leftMotorA, HIGH);
  digitalWrite(leftMotorB, LOW);
  digitalWrite(rightMotorA, LOW);
  digitalWrite(rightMotorB, HIGH);
}