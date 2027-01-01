# Arduino Robot "Shared" Libraries 
- Add an update with explanation of Arduino Robot/Rover projects 
- List all libraries and purpose

libraries/                   ← SHARED LIBRARIES (found automatically by the IDE)  
        │   ├── STEAM_ROBOTS_Utilities/   ← No dependencies: math helpers, filters  
        │   ├── STEAM_ROBOTS_HAL/         ← Pin checks + DigitalOut for active-low parts  
        │   ├── STEAM_ROBOTS_Drivers/     ← Motor controllers (TB6612, L298N)  
        │   ├── STEAM_ROBOS_Sensors/     ← HC-SR04, encoders, battery, bumpers, line; DistanceSensor + Gyro interfaces  
        │   ├── STEAM_ROBOTS_MPU6050/     ← MPU-6050 IMU (needs Wire, so it has its own library)  
        │   ├── STEAM_ROBOTS_VL53L0X/     ← VL53L0X ToF adapter (needs Pololu's library)  
        │   ├── STEAM_ROBOTS_Control/     ← PID, DiffDrive, SlewRateLimiter, odometry, heading (pure math)  
        │   ├── STEAM_ROBOTS_Communication/ ← Host-to-Device serial commands  
        │   ├── STEAM_ROBOTS_Safety/      ← DeadmanTimer, EStopLatch  
        │   └── STEAM_ROBOTS_WiFi/
