# LORA-Based-Secure-Wireless-Communication-using-AES-128
This project implements a secure long-range wireless communication system using the SX1278 LoRa module integrated with AES-128 encryption. It is designed for low-power IoT and embedded applications where reliable and protected data transmission is essential.

The Hardware part of the project -->
  1). The Components used in this project :
    * SX1278  (lora module)
    * Antenna (100m range)
    * Arduino NANO
    * LCD I2C
    * Vera board or bread board
    * logic level (if the nano produce more than the 3.2 amps current and more 5v voltage)
    * AMS117 (voltage regulator)  5v --> 3.3v

2). Pin Connection:

    1. lora to nano
        SX1278 Pin	                                 Arduino Nano Pin
        VCC                                          	3.3V ⚠ (Important: Not 5V)
        GND	                                          GND
        NSS (CS)	                                    D10
        SCK	                                          D13
        MOSI	                                        D11
        MISO	                                        D12
        RST                                          	D9
        DIO0	                                        D2


   2.  LCD I2c                                      Arduino Nano Pin
        SDL                                          A4
        SCL                                          A5
        VCC                                          5V
        GND                                          GND

3.    BUZZER                                       Arduino Nano Pin
        +VE                                          D8
        -VE                                          GND

4. COUPLING CAPACITORS ARE USED AT POWER PINS FOR NOISE REDUCTION

    
            
