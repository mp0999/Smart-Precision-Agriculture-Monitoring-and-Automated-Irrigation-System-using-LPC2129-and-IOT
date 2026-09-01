--> Smart-Precision-Agriculture-Monitoring-and-Automated-Irrigation-System-using-LPC2129-and-IOT

     				-->OUR PROJECT MAP<--
						
                    SMART AGRICULTURE SYSTEM
                             │
                             ▼
                           SENSOR 
                             │
       ┌─────────────────────┼─────────────────────┐
       ▼                     ▼                     ▼
	-> Soil Moisture       -> Environment        -> Safety/Security             
	-> Water Level         -> DHT22 / LM35       -> Flame / PIR
	-> Rain / LDR
       │                     │                     │
       └─────────────────────┼─────────────────────┘
                             ▼
                    LPC2129 ARM7 CONTROLLER
                             │
                  ┌──────────┴──────────┐
                  ▼                     ▼
             LOCAL CONTROL          DATA HANDLING
                  │                         │
                  ▼                         ▼
          Irrigation Decision           RTC / EEPROM
                  │                       SD Card
                  ▼
                RELAY
                  │
                  ▼
             WATER PUMP
                  │
                  ▼
           FIELD IRRIGATION


             LPC2129 COMMUNICATION
                                
        ┌────────────┼────────────┐
        ▼            ▼            ▼
      UART          SPI          I²C
        │            │            │
     ESP8266      SD Card    RTC / EEPROM
        
        
	                LPC2129
	                   │
	                  CAN
	                   │
	                MCP2551
	                   │
	                   ▼
	              CAN NETWORK
	           Multiple Farm Nodes
## Features of Proposed System

- **Automatic Soil Moisture Monitoring** – Continuously monitors soil moisture to determine irrigation requirements.
- **Automatic Irrigation Control** – Automatically initiates or stops irrigation based on predefined conditions.
- **Water Level Monitoring** – Monitors water availability to ensure safe pump operation.
- **Temperature Monitoring (LM35)** – Measures ambient temperature using the LM35 sensor.
- **Temperature & Humidity Monitoring (DHT22)** – Measures environmental temperature and relative humidity.
- **Rain Detection** – Detects rainfall to avoid unnecessary irrigation.
- **Sunlight Intensity Monitoring (LDR)** – Monitors ambient sunlight intensity.
- **Fire Detection (Flame Sensor)** – Detects fire or flame conditions in the agricultural area.
- **Farm Security (PIR Motion Sensor)** – Detects motion for basic farm security monitoring.
- **Automatic Water Pump Control (Relay Module)** – Controls the water pump according to irrigation conditions.
- **Real-Time LCD Status Display** – Displays sensor readings, pump status, and system information.
- **UART-Based Monitoring & Debugging** – Provides real-time system status and debugging information through UART.

## Main Concept of the Project

The main concept of this project is to develop an automatic and intelligent agriculture monitoring and irrigation system using the **LPC2129 ARM7 Microcontroller**.

The LPC2129 continuously collects information from the **Soil Moisture Sensor, Water Level Sensor, LM35 Temperature Sensor, DHT22 Temperature & Humidity Sensor, Rain Sensor, LDR Sensor, Flame Sensor, PIR Motion Sensor, and DS1307 RTC**. Based on the collected data, the system automatically controls the **Relay Module and Water Pump** to provide irrigation only when required.

The processed information is displayed on the **16×2 LCD**, transmitted through **UART**, stored in the **AT24C256 EEPROM and SD Card Module**, and uploaded to the **ThingSpeak Cloud Platform** through the **ESP8266 Wi-Fi Module**. The **DS1307 RTC** provides accurate time and event tracking, while the **MCP2551 CAN Transceiver** provides support for CAN-based industrial communication.

The combination of **intelligent sensing, automated irrigation, environmental monitoring, farm safety, local monitoring, data storage, cloud connectivity, and industrial communication** provides a comprehensive smart precision agriculture solution designed to improve **water management, reduce resource wastage, and support efficient agricultural monitoring and irrigation**.

<img width="1535" height="1024" alt="done" src="https://github.com/user-attachments/assets/974bd351-a651-40be-8971-10f783105edd" />

