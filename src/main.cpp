#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Ultrasonic.h>

#define OPEN_ANGLE 0
#define CLOSED_ANGLE 90

#define SERVO_1_ID 0
#define SERVO_2_ID 1
#define SERVO_3_ID 2
#define SERVO_4_ID 4
#define SERVO_5_ID 8
#define SERVO_6_ID 12

#define MIN_ANGLE_PWM_MICROSECONDS 500
#define MAX_ANGLE_PWM_MICROSECONDS 2500

#define ULTRASONIC_1_TRIGGER_PIN 7
#define ULTRASONIC_1_ECHO_PIN 6

#define ULTRASONIC_2_TRIGGER_PIN 5
#define ULTRASONIC_2_ECHO_PIN 4

#define ULTRASONIC_3_TRIGGER_PIN 3
#define ULTRASONIC_3_ECHO_PIN 2

Adafruit_PWMServoDriver servo_driver = Adafruit_PWMServoDriver();
Ultrasonic ultrasonic1 = Ultrasonic(ULTRASONIC_1_TRIGGER_PIN, ULTRASONIC_1_ECHO_PIN);
Ultrasonic ultrasonic2 = Ultrasonic(ULTRASONIC_2_TRIGGER_PIN, ULTRASONIC_2_ECHO_PIN);
Ultrasonic ultrasonic3 = Ultrasonic(ULTRASONIC_3_TRIGGER_PIN, ULTRASONIC_3_ECHO_PIN);

String input_string = "";

int servo_1_angle_degrees = 0;
int servo_2_angle_degrees = 0;
int servo_3_angle_degrees = 0;
int servo_4_angle_degrees = 0;
int servo_5_angle_degrees = 0;
int servo_6_angle_degrees = 0;

int degrees_to_microseconds(int angle) {
  return map(angle, 0, 180, MIN_ANGLE_PWM_MICROSECONDS, MAX_ANGLE_PWM_MICROSECONDS);
}

int degrees_to_pwm(int angle) {
  int microseconds = degrees_to_microseconds(angle);
  double pwm_value = (double)microseconds / 20000.0 * 4096.0;
  return (int)pwm_value;
}

void handle_command(String command) {
  if (command.equals("C0")) {
    servo_1_angle_degrees = CLOSED_ANGLE;
    servo_2_angle_degrees = CLOSED_ANGLE;
  } else if (command.equals("O0")) {
    servo_1_angle_degrees = OPEN_ANGLE;
    servo_2_angle_degrees = OPEN_ANGLE;
  } else if (command.equals("C1")) {
    servo_3_angle_degrees = CLOSED_ANGLE;
    servo_4_angle_degrees = CLOSED_ANGLE;
  } else if (command.equals("O1")) {
    servo_3_angle_degrees = OPEN_ANGLE;
    servo_4_angle_degrees = OPEN_ANGLE;
  } else if (command.equals("C2")) {
    servo_5_angle_degrees = CLOSED_ANGLE;
    servo_6_angle_degrees = CLOSED_ANGLE;
  } else if (command.equals("O2")) {
    servo_5_angle_degrees = OPEN_ANGLE;
    servo_6_angle_degrees = OPEN_ANGLE;
  } else {
    Serial.print("Unknown command: ");
    Serial.println(command);
  }
}

void close_lid_1() {
  servo_1_angle_degrees = CLOSED_ANGLE;
  servo_2_angle_degrees = 180 - CLOSED_ANGLE;
}

void open_lid_1() {
  servo_1_angle_degrees = OPEN_ANGLE;
  servo_2_angle_degrees = 180 - OPEN_ANGLE;
}

void close_lid_2() {
  servo_3_angle_degrees = CLOSED_ANGLE;
  servo_4_angle_degrees = 180 - CLOSED_ANGLE;
}

void open_lid_2() {
  servo_3_angle_degrees = OPEN_ANGLE;
  servo_4_angle_degrees = 180 - OPEN_ANGLE;
}

void close_lid_3() {
  servo_5_angle_degrees = CLOSED_ANGLE;
  servo_6_angle_degrees = 180 - CLOSED_ANGLE;
}

void open_lid_3() {
  servo_5_angle_degrees = OPEN_ANGLE;
  servo_6_angle_degrees = 180 - OPEN_ANGLE;
}

void setup() {
  Serial.begin(9600);
  servo_driver.begin();
  servo_driver.setPWMFreq(50);

  close_lid_1();
  close_lid_2();
  close_lid_3();
}

void loop() {
  while(Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      handle_command(input_string);
      input_string = "";
    } else {
      input_string += c;
    }
  }

  Serial.print("Ultrasonic Sensor 1 Distance: ");
  Serial.println(ultrasonic1.read(CM));
  Serial.print("Ultrasonic Sensor 2 Distance: ");
  Serial.println(ultrasonic2.read(CM));
  Serial.print("Ultrasonic Sensor 3 Distance: ");
  Serial.println(ultrasonic3.read(CM));

  servo_driver.setPin(SERVO_1_ID, degrees_to_pwm(servo_1_angle_degrees));
  servo_driver.setPin(SERVO_2_ID, degrees_to_pwm(servo_2_angle_degrees));
  servo_driver.setPin(SERVO_3_ID, degrees_to_pwm(servo_3_angle_degrees));
  servo_driver.setPin(SERVO_4_ID, degrees_to_pwm(servo_4_angle_degrees));
  servo_driver.setPin(SERVO_5_ID, degrees_to_pwm(servo_5_angle_degrees));
  servo_driver.setPin(SERVO_6_ID, degrees_to_pwm(servo_6_angle_degrees));

  // servo_1_angle_degrees += 1;
  // servo_1_angle_degrees = servo_1_angle_degrees % 180;
  // servo_2_angle_degrees += 1;
  // servo_2_angle_degrees = servo_2_angle_degrees % 180;
  // servo_3_angle_degrees += 1;
  // servo_3_angle_degrees = servo_3_angle_degrees % 180;
  // servo_4_angle_degrees += 1;
  // servo_4_angle_degrees = servo_4_angle_degrees % 180;
  // servo_5_angle_degrees += 1;
  // servo_5_angle_degrees = servo_5_angle_degrees % 180;
  // servo_6_angle_degrees += 1;
  // servo_6_angle_degrees = servo_6_angle_degrees % 180;

  delay(20);
}
