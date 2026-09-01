# Smart-Precision-Agriculture-Monitoring-and-Automated-Irrigation-System-using-LPC2129-and-IOT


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
