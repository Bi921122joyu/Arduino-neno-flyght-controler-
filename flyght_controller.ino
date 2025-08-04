#include <Wire.h>
#include <PPMReader.h>
#include <Servo.h>
#include <MPU6050_light.h>

#define PPM_PIN 2
#define NUM_CHANNELS 8

PPMReader ppm(PPM_PIN, NUM_CHANNELS);

Servo motor1; // D6
Servo motor2; // D9
Servo motor3; // D10
Servo motor4; // D11

MPU6050 mpu(Wire);

unsigned long lastUpdate = 0;
float desired_angle_roll = 0, desired_angle_pitch = 0, desired_yaw_rate = 0;
float pid_roll, pid_pitch, pid_yaw;
float error_roll, error_pitch, error_yaw;
float prev_error_roll = 0, prev_error_pitch = 0, prev_error_yaw = 0;
float integral_roll = 0, integral_pitch = 0, integral_yaw = 0;

float Kp = 3.0, Ki = 0.02, Kd = 1.4;
float yaw_Kp = 2.0, yaw_Ki = 0.02, yaw_Kd = 1.0;

int throttle, roll_input, pitch_input, yaw_input, aux6;

bool armed = false;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.begin();
  mpu.calcOffsets(true, true); // Auto calibration with Serial Monitor
  
  motor1.attach(6);   // CW
  motor2.attach(9);   // CCW
  motor3.attach(10);  // CCW
  motor4.attach(11);  // CW

  setAllMotors(1000); // Initial motor stop (min throttle)
  delay(3000);
}

void loop() {
  mpu.update();

  // Read PPM channels
  throttle    = ppm.latestValidChannelValue(1, 1000); // CH1 = Throttle
  roll_input  = ppm.latestValidChannelValue(2, 1500); // CH2
  pitch_input = ppm.latestValidChannelValue(3, 1500); // CH3
  yaw_input   = ppm.latestValidChannelValue(4, 1500); // CH4
  aux6        = ppm.latestValidChannelValue(6, 1000); // CH6 (arming)

  // Arming condition via AUX6
  if (aux6 > 1500) armed = true;
  else             armed = false;

  if (!armed || throttle < 0) {
    setAllMotors(1000);
    return;
  }

  float dt = (millis() - lastUpdate) / 1000.0;
  lastUpdate = millis();

  // Desired angles from transmitter
  desired_angle_roll  = map(roll_input, 1000, 2000, -20, 20);
  desired_angle_pitch = map(pitch_input, 1000, 2000, -20, 20);
  desired_yaw_rate    = map(yaw_input, 1000, 2000, -100, 100);

  // Calculate errors
  error_roll  = desired_angle_roll  - mpu.getAngleX();
  error_pitch = desired_angle_pitch - mpu.getAngleY();
  error_yaw   = desired_yaw_rate    - mpu.getGyroZ();

  // PID calculations
  integral_roll  += error_roll * dt;
  integral_pitch += error_pitch * dt;
  integral_yaw   += error_yaw * dt;

  float derivative_roll  = (error_roll - prev_error_roll) / dt;
  float derivative_pitch = (error_pitch - prev_error_pitch) / dt;
  float derivative_yaw   = (error_yaw - prev_error_yaw) / dt;

  pid_roll  = Kp * error_roll + Ki * integral_roll + Kd * derivative_roll;
  pid_pitch = Kp * error_pitch + Ki * integral_pitch + Kd * derivative_pitch;
  pid_yaw   = yaw_Kp * error_yaw + yaw_Ki * integral_yaw + yaw_Kd * derivative_yaw;

  prev_error_roll  = error_roll;
  prev_error_pitch = error_pitch;
  prev_error_yaw   = error_yaw;

  int base_speed = throttle;

  // X-configuration motor mixing
  int m1 = base_speed + pid_pitch - pid_roll - pid_yaw;  // Front Left  (D6)
  int m2 = base_speed + pid_pitch + pid_roll + pid_yaw;  // Front Right (D9)
  int m3 = base_speed - pid_pitch + pid_roll - pid_yaw;  // Rear Right  (D10)
  int m4 = base_speed - pid_pitch - pid_roll + pid_yaw;  // Rear Left   (D11)

  // Constrain PWM output
  m1 = constrain(m1, 1000, 2000);
  m2 = constrain(m2, 1000, 2000);
  m3 = constrain(m3, 1000, 2000);
  m4 = constrain(m4, 1000, 2000);

  motor1.writeMicroseconds(m1);
  motor2.writeMicroseconds(m2);
  motor3.writeMicroseconds(m3);
  motor4.writeMicroseconds(m4);

  // Debug info (optional)
  Serial.print("Roll:"); Serial.print(mpu.getAngleX());
  Serial.print(" Pitch:"); Serial.print(mpu.getAngleY());
  Serial.print(" Throttle:"); Serial.println(throttle);
}

void setAllMotors(int speed) {
  motor1.writeMicroseconds(speed);
  motor2.writeMicroseconds(speed);
  motor3.writeMicroseconds(speed);
  motor4.writeMicroseconds(speed);
} 