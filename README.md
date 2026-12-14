# Half-Life---Week-4-Displays
My project for week 4 of Half Life, designing a display. This is both a clock, and an environmental sensor. The PCB has a 4-digit 7-segment display (CA56-12EWA)(U5), an LED Driver for the display (TM1637)(U1), a real time clock module (ds3231s)(U3), a temperature/humidity sensor (dht11)(U4), a rotary encoder for navigation between different menus (ec11)(SW1), and a connector for a strip of RGB LEDs to border the entire clock for design purposes (NeoPixels)(J1). The wiring for this PCB is horrible because I just started connecting dots until they couldn't, switched to back copper to do more, then used vias when I couldn't connect anymore (vias are a goated wiring function). The PCB also has 2 LEDs to indicate whether the time is AM (D1) or PM (D2).

This project is coded to have 3 menus. 
- Time Mode
- Temperature Mode
- Humidity Mode

Because the rotary encoder also doubles as a button, rotating the encoder changes the display brightness and pressing the encoder changes the menu mode. If you press button while showing time	it shows temperature, then if you press the button while showing temperature	it shows humidity, and finally if you press the button while showing humidity it goes back to time. If you haven't pressed the button for over 15 seconds, it automatically goes to time mode. 

| Part | Qty | Unit Price (USD) | Total (USD) | Vendor |
| :--- | :---: | :---: | :---: | :--- |
| **Seeeduino Seeed Studio XIAO ESP32-C3** <br> | 1 | $1.01 | $1.01 | Aliexpress |
| **DS3231 Real-Time Clock Chip IC** <br> | 1 | $2.50 | $2.50 | Aliexpress |
| **50pcs 50V10uf 5x11mm Aluminum Electrolytic Capacitor** <br>  | 1 | $2.38 | $2.38 | Aliexpress |
| **3MM 5MM Light Emitting Diodes Electronics Kit** <br> | 1 | $2.50 | $2.50 | Aliexpress |
| **0.56 Inch 12Pins 4 Digits 7 Segment Display** <br> | 1 | $1.01 | $1.01 | Aliexpress |
| **10PCS TM1637 DIP-20 LED Digital Tube Driver Chip** <br> | 1 | $3.19 | $3.19 | Aliexpress |
| **Pin Header Socket C Connector** <br> | 1 | $2.08 | $2.08 | Aliexpress |
| **20Pcs 50V Direct Insertion Aluminum Electrolytic Capacitor** <br> | 1 | $2.86 | $2.86 | Aliexpress |
| **WS2812B Led Lights DC5V Smart RGB Led Strip Light** <br> | 1 | $1.01 | $1.01 | Aliexpress |
| **PCB Manufacturing** <br> | 1 | $4.00 | $4.00 | JLCPCB |
| **Module 2X Dht 11 Digital Humidity, Temperature Sensor** <br> | 1 | $1.74 | $1.74 | Amazon |
| **Tax & shipping** <br> *for the whole order* | - | - | $3.41 | - |
| **Total Funding Used** | | | **$27.69** / $30.00 | |
<img width="735" height="547" alt="Screenshot 2026-10-26 213911" src="https://github.com/user-attachments/assets/850209e0-5516-4ad6-b421-8f542f7642ca" />
(best artist of all time frfr)
<img width="1017" height="641" alt="Screenshot 2026-10-30 203252" src="https://github.com/user-attachments/assets/b4c285c2-d566-4187-bede-b0f0ef1cbe2e" />
<img width="1091" height="690" alt="Screenshot 2026-10-30 201613" src="https://github.com/user-attachments/assets/0328ce7b-4b71-42db-bff0-00a14c99db09" />
<img width="843" height="480" alt="Screenshot 2026-10-30 194432" src="https://github.com/user-attachments/assets/238d0924-c9bd-48d0-8664-4ee643f35bcf" />
<img width="656" height="743" alt="Screenshot 2026-10-30 193025" src="https://github.com/user-attachments/assets/2988897b-1ea0-4f5b-97d9-ce15c6916376" />
<img width="772" height="541" alt="Screenshot 2026-10-30 203308" src="https://github.com/user-attachments/assets/909c218c-b6b7-4136-bcb8-9611479e404e" />
<img width="621" height="701" alt="image" src="https://github.com/user-attachments/assets/e7f3ba18-4146-4a6b-86a3-bf9ab014af27" />

