# Arduino Nano Drone Flight Controller

This is a minimal and functional drone flight controller firmware built using only:

-  Arduino Nano
-  MPU6050 (Gyroscope + Accelerometer)
-  PPM Receiver (e.g., FlySky iA6B)
- 4 ESCs + Brushless Motors (X configuration)
- Power from ESC’s BEC (5V)

# Features

PPM Receiver (8 Channel Input Support)
MPU6050 (Gyro + Accelerometer Support)
Auto Gyro Calibration on Startup
RC Input Handling (Throttle, Roll, Pitch, Yaw)
AUX Channel Arming (CH6 > 1500 to arm motors)
Self-Balancing via PID Controller
X-Configuration Motor Mixing
ESC PWM Signal Output using Servo Library
Safety Disarm Logic (Throttle low or AUX off)
Serial Debugging (optional output for monitoring)

# Hardware Connections

 Component          Arduino Pin
 MPU6050 SDA        A4          
 MPU6050 SCL        A5          
 MPU6050 VCC       5V from ESC BEC 
 MPU6050 GND       GND         
 PPM Receiver      D2          
 ESC Motor 1       D6          
 ESC Motor 2       D9          
 ESC Motor 3       D10         
 ESC Motor 4      D11         

# Motor Layout (X Configuration):

             FRONT
               ↑
       M1 (CW)     M2 (CCW)
        (D6)         (D9)

       M3 (CCW)    M4 (CW)
        (D10)        (D11)
               ↓
             REAR




# Required Libraries

Install from Arduino Library Manager:

- Arduino IDE
- PPMReader Library by gschorcht
- Servo.h (built-in){libraary}
- Wire.h (built-in){Library}
-MPU6050_light.h {library}

# Serial Output Example

adjust rhose value ( if need)
Roll: -1.3 | Pitch: 0.8 | T: 1433 | A1: 1044

Use Arduino Serial Monitor at 9600 baud to debug.

# Safety Notes
Always calibrate ESCs before flight

Test motors without props first

Use a proper power distribution board or 4-in-1 ESC

Don’t forget to balance your PID values

 note (if you want to test only flyght controler though arduino ide seriyal monitor then write   // Arming condition via AUX6
  if (aux6 > 1500) armed = false;
  else             armed = true,;
) if you dont  use this true ,false reverse method or direct code then you have to on your tx AUX 6 swtich00000000
