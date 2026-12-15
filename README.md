🚗 Smart Car Parking System

📌 About the Project

The Smart Car Parking System is an embedded systems project developed using the PIC16F877A microcontroller and Embedded C. The project aims to automate vehicle counting and parking slot monitoring, making parking management simpler and more efficient.

IR sensors are used at the entry and exit points to detect vehicles and update the parking count. Drivers can request entry using a push button, while LEDs indicate the entry status. An I2C LCD displays the number of available parking slots.

The vehicle count is stored in the microcontroller's EEPROM so that the stored count is retained even after power loss.

✨ Key Features

- Automatic vehicle detection using IR sensors.
- Vehicle counting at entry and exit points.
- Push-button-based entry request.
- LED indication for entry status and parking availability.
- I2C LCD display for available parking slots.
- EEPROM storage to retain vehicle count after power loss.

🛠️ Components & Technologies

Hardware Components:

- PIC16F877A Microcontroller
- IR Sensors
- Push Button
- LEDs
- I2C LCD Display

Software & Tools:

- Embedded C
- MPLAB / PIC development environment
- Proteus Simulation

⚙️ Working Principle

1. The entry IR sensor detects an incoming vehicle.
2. The driver presses the push button to request entry.
3. The system checks the available parking capacity.
4. LEDs indicate whether entry is allowed or the parking lot is full.
5. The exit IR sensor detects departing vehicles and updates the count.
6. The LCD displays the remaining available slots.
7. EEPROM stores the updated vehicle count for data retention during power loss.

🎬 Working Demonstration

Watch the working demonstration of the Smart Car Parking System:

"▶️ Watch the Project Demo" 
https://youtu.be/UIajo8Qqve8 , 
https://youtube.com/shorts/Dw4AXlpjSE4?feature=share


🚀 Future Improvements

- Real-time parking slot monitoring.
- Integration with a mobile application.
- Wireless monitoring of parking availability.
- Improved user interface for parking management.

👩‍💻 Developed By

Sarah Alex Kurien

B.Tech – Electronics and Communication Engineering

---

This project provided hands-on experience in microcontroller programming, sensor interfacing, LCD communication, EEPROM data storage and Proteus simulation.
