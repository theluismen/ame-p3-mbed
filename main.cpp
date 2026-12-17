#include "mbed.h"
#include <cstdio>

#include "Thermistor.h"
#include "LightSensor.h"

/* Pin Configuration */
Thermistor      thermistor(A0, 5);
LightSensor     lightsensor(A1);
BufferedSerial  bluetooth(D1, D0, 9600);

// main() runs in its own thread in the OS
int main()
{
    char buffer[64];
    
    while (true) {

        float temperature = thermistor.celsius();
        float light = lightsensor.readPercentage();
        
        snprintf(buffer, sizeof(buffer), "T: %.2f C; L: %.2f %%\r\n", temperature, light);
        
        bluetooth.write(buffer, strlen(buffer));
        
        printf("T: %.2f C\t\tL: %.2f%%\n", temperature, light);

        ThisThread::sleep_for(500ms);
    }
}