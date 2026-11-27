#include <Adafruit_PWMServoDriver.h>
#include <AFMotor.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);
int Speed = 255;

int servo1Pos, servo2Pos, servo3Pos, servo4Pos, servo5Pos, servo6Pos; // current position
int servo1PPos, servo2PPos, servo3PPos, servo4PPos, servo5PPos, servo6PPos; // previous position
int servo01SP[50], servo02SP[50], servo03SP[50], servo04SP[50], servo05SP[50], servo06SP[50]; // for storing positions/steps
int index = 0;

char command;
char alpha;
int  speedDelay = 20;

#define SERVO_FREQ 50 // Analog servos run at ~50 Hz updates

void setup() {
   Serial.begin(9600);
    pwm.begin();
    pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ);  // Analog servos run at ~50 Hz updates

  // Move robot arm to initial position
   servo1PPos = 320;
  pwm.setPWM(12,0,servo1PPos);
  servo2PPos = 300;
  pwm.setPWM(5,0,servo2PPos);
  servo3PPos = 120;
  pwm.setPWM(1,0,servo3PPos);
  servo4PPos = 95;
  pwm.setPWM(3,0,servo4PPos);
  servo5PPos = 60;
  pwm.setPWM(4,0,servo5PPos);
  servo6PPos = 110;
  pwm.setPWM(10,0,servo6PPos);

  motor1.setSpeed(Speed);
  motor2.setSpeed(Speed);
  motor3.setSpeed(Speed);
  motor4.setSpeed(Speed);
  // put your setup code here, to run once:

}

void loop() {
   if (Serial.available() > 0) {
    command = Serial.read();  // Read the data
   
 if (command == 'a'){
      alpha = 'a';
     }
      if (command == 'b'){
      alpha = 'b';
     }
      if (command == 'c'){
      alpha = 'c';
     }
      if (command == 'd'){
      alpha = 'd';
     }
      if (command == 'e'){
      alpha = 'e';
     }
      if (command == 'f'){
      alpha = 'f';
     }
      if (command == 'g'){
      alpha = 'g';
     }
      if (command == 'h'){
      alpha = 'h';
     }
      if (command == 'i'){
      alpha = 'i';
     }
      if (command == 'j'){
      alpha = 'j';
     }
      if (command == 'k'){
      alpha = 'k';
     }
      if (command == 'l'){
      alpha = 'l';
     }
      if (command == 'm'){
      alpha = 'm';
     }
      if (command == 'n'){
      alpha = 'n';
     }
      if (command == 'o'){
      alpha = 'o';
     }
      if (command == 'p'){
      alpha = 'p';
     }
      if (command == 'q'){
      alpha = 'q';
     }
      if (command == 'r'){
      alpha = 'r';
     }
      if (command == 's'){
      alpha = 's';
     }
      if (command == 't'){
      alpha = 't';
     }
      if (command == 'u'){
      alpha = 'u';
     }
     
      if (command == 'v'){
      alpha = 'v';
     }
      if (command == 'w'){
      alpha = 'w';
     }
      if (command == 'x'){
      alpha = 'x';
     }
      if (command == 'y'){
      alpha = 'y';
     }
     if (command == 'z'){
      alpha = 'z';
     }
     if (command == 'A'){
      alpha = 'A';
     }
     if (command == 'B'){
      alpha = 'B';
     }
     if (alpha == 'z'){
      moveforward();
     }
      if (alpha == 'r'){
      moveright();
     }
     if (alpha == 's'){
      stopMoving();
     }
     if (alpha == 'm'){
      moveleft();
     }
     if (alpha == 'o'){
      movebackward();
     }
     if (alpha == 'q'){
      moveforwardleft();
     }
     if (alpha == 'v'){
      movebackwardleft();
     }
     if (alpha == 'w'){
      moveforwardright();
     }
     if (alpha == 'x'){
      movebackwardright();
     }
     if (alpha == 'A'){
      rotateright();
     }
     if (alpha == 'B'){
      rotateleft();
     }

      while (alpha == 'a') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(12,0,servo1PPos);
      servo1PPos++;
      delay(speedDelay);
    }
    // Move servo 1 in negative direction
    while (alpha =='b') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(12,0,servo1PPos);
      servo1PPos--;
      delay(speedDelay);
    }
    // Move servo 2
    while (alpha == 'c') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(5,0,servo2PPos);
      servo2PPos++;
      delay(speedDelay);
    }
    while (alpha == 'd') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(5,0,servo2PPos);
      servo2PPos--;
      delay(speedDelay);
    }
    // Move servo 3
    while (alpha == 'e') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(1,0,servo3PPos);
      servo3PPos++;
      delay(speedDelay);
    }
    while (alpha == 'f') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(1,0,servo3PPos);
      servo3PPos--;
      delay(speedDelay);
    }
    // Move servo 4
    while (alpha == 'g') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(3,0,servo4PPos);
      servo4PPos++;
      delay(speedDelay);
    }
    while (alpha == 'h') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(3,0,servo4PPos);
      servo4PPos--;
      delay(speedDelay);
    }
    // Move servo 5
    while (alpha == 'i') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(4,0,servo5PPos);
      servo5PPos++;
      delay(speedDelay);
    }
    while (alpha == 'j') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(4,0,servo5PPos);
      servo5PPos--;
      delay(speedDelay);
    }
    // Move servo 6
    while (alpha == 'k') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(10,0,servo6PPos);
      servo6PPos++;
      delay(speedDelay);
    }
    while (alpha == 'l') {
      if (Serial.available() > 0) {
        alpha = Serial.read();
      }
      pwm.setPWM(10,0,servo6PPos);
      servo6PPos--;
      delay(speedDelay);
    }
     if (alpha == 'u') {
      
      servo01SP[index] = servo1PPos;  // save position into the array
      servo02SP[index] = servo2PPos;
      servo03SP[index] = servo3PPos;
      servo04SP[index] = servo4PPos;
      servo05SP[index] = servo5PPos;
      servo06SP[index] = servo6PPos;
      index++;                        // Increase the array index
      alpha = 's';
    }
    if (alpha == 'n') {
      runSteps();

      // If button "RESET" is pressed
      if (command != 'n') {
        stopMoving();
        memset(servo01SP, 0, sizeof(servo01SP)); // Clear the array data to 0
        memset(servo02SP, 0, sizeof(servo02SP));
        memset(servo03SP, 0, sizeof(servo03SP));
        memset(servo04SP, 0, sizeof(servo04SP));
        memset(servo05SP, 0, sizeof(servo05SP));
        memset(servo06SP, 0, sizeof(servo06SP));
        index = 0;  // Index to 0
      }
    }
   }
}
     
 void moveforward() { 
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
void movebackward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}
void moveleft() {
  motor1.run(FORWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(BACKWARD);
}
void moveright() {
  motor1.run(BACKWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(FORWARD);
}
void rotateleft() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
void rotateright() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}
void moveforwardleft() {
  motor1.run(FORWARD);
  motor2.run(RELEASE);
  motor3.run(FORWARD);
  motor4.run(RELEASE);
}
void moveforwardright() {
  motor1.run(RELEASE);
  motor2.run(FORWARD);
  motor3.run(RELEASE);
  motor4.run(FORWARD);
}
void movebackwardright() {
  motor1.run(BACKWARD);
  motor2.run(RELEASE);
  motor3.run(BACKWARD);
  motor4.run(RELEASE);
}
void movebackwardleft() {
  motor1.run(RELEASE);
  motor2.run(BACKWARD);
  motor3.run(RELEASE);
  motor4.run(BACKWARD);
}
void stopMoving() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
 void runSteps() {
  while (command != 't') {   // Run the steps over and over again until "RESET" button is pressed
    for (int i = 0; i <= index - 2; i++) {  // Run through all steps(index)
      if (Serial.available() > 0) {      // Check for incomding data
        command = Serial.read();
        if ( command == 'p') {           // If button "PAUSE" is pressed
          while (command != 'n') {         // Wait until "RUN" is pressed again
            if (Serial.available() > 0) {
              command = Serial.read();
              if ( command == 't') {
                break;
              }
            }
          }
        }
   }

    // Servo 1
      if (servo01SP[i] == servo01SP[i + 1]) {
      }
      if (servo01SP[i] > servo01SP[i + 1]) {
        for ( int j = servo01SP[i]; j >= servo01SP[i + 1]; j--) {
          pwm.setPWM(12,0,j);
          delay(speedDelay);
        }
      }
      if (servo01SP[i] < servo01SP[i + 1]) {
        for ( int j = servo01SP[i]; j <= servo01SP[i + 1]; j++) {
         pwm.setPWM(12,0,j);
          delay(speedDelay);
        }
      }

      // Servo 2
      if (servo02SP[i] == servo02SP[i + 1]) {
      }
      if (servo02SP[i] > servo02SP[i + 1]) {
        for ( int j = servo02SP[i]; j >= servo02SP[i + 1]; j--) {
         pwm.setPWM(5,0,j);
          delay(speedDelay);
        }
      }
      if (servo02SP[i] < servo02SP[i + 1]) {
        for ( int j = servo02SP[i]; j <= servo02SP[i + 1]; j++) {
          pwm.setPWM(5,0,j);
          delay(speedDelay);
        }
      }

      // Servo 3
      if (servo03SP[i] == servo03SP[i + 1]) {
      }
      if (servo03SP[i] > servo03SP[i + 1]) {
        for ( int j = servo03SP[i]; j >= servo03SP[i + 1]; j--) {
          pwm.setPWM(1,0,j);
          delay(speedDelay);
        }
      }
      if (servo03SP[i] < servo03SP[i + 1]) {
        for ( int j = servo03SP[i]; j <= servo03SP[i + 1]; j++) {
          pwm.setPWM(1,0,j);
          delay(speedDelay);
        }
      }

      // Servo 4
      if (servo04SP[i] == servo04SP[i + 1]) {
      }
      if (servo04SP[i] > servo04SP[i + 1]) {
        for ( int j = servo04SP[i]; j >= servo04SP[i + 1]; j--) {
          pwm.setPWM(3,0,j);
          delay(speedDelay);
        }
      }
      if (servo04SP[i] < servo04SP[i + 1]) {
        for ( int j = servo04SP[i]; j <= servo04SP[i + 1]; j++) {
          pwm.setPWM(3,0,j);
          delay(speedDelay);
        }
      }

      // Servo 5
      if (servo05SP[i] == servo05SP[i + 1]) {
      }
      if (servo05SP[i] > servo05SP[i + 1]) {
        for ( int j = servo05SP[i]; j >= servo05SP[i + 1]; j--) {
          pwm.setPWM(4,0,j);
          delay(speedDelay);
        }
      }
      if (servo05SP[i] < servo05SP[i + 1]) {
        for ( int j = servo05SP[i]; j <= servo05SP[i + 1]; j++) {
          pwm.setPWM(4,0,j);
          delay(speedDelay);
        }
      }

      // Servo 6
      if (servo06SP[i] == servo06SP[i + 1]) {
      }
      if (servo06SP[i] > servo06SP[i + 1]) {
        for ( int j = servo06SP[i]; j >= servo06SP[i + 1]; j--) {
          pwm.setPWM(10,0,j);
          delay(speedDelay);
        }
      }
      if (servo06SP[i] < servo06SP[i + 1]) {
        for ( int j = servo06SP[i]; j <= servo06SP[i + 1]; j++) {
          pwm.setPWM(10,0,j);
          delay(speedDelay);
        }
      }
    }
  }
 }
  
