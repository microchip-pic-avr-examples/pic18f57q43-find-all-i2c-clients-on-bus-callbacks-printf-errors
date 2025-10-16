/*
© [2025] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
/**
 * I2C_HOST EXAMPLE Generated Driver File
 * 
 * @file i2c_host example.c
 * 
 * @ingroup i2c_host example
 * 
 * @version I2C_HOST EXAMPLE Example Version 1.0.1
 *
 * @brief Generated file for
 *        Example:           1. Find all I2C clients on bus 
 *        Implementation:    Interrupts with callbacks 
 *        Visualization:     Printf with error handling   
 *        MCU Device family: PIC18
*/
/* ------------------------------------------------------------------

#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/timer/delay.h"

uint8_t I2C_ProbeAll(const i2c_host_interface_t* i2cHost, uint8_t *deviceAddresses);
void I2C_FindAndReportDevices(void);
int main(void);

extern const i2c_host_interface_t* i2cHost = &I2C_Host; //TODO: If want to change I2C Host instance, update pointer to I2C Host struct

uint8_t I2C_ProbeAll(const i2c_host_interface_t* i2cHost, uint8_t *deviceAddresses)
{
    uint8_t txData = 0;
    uint16_t txLength = 0;
    uint8_t devicesFound = 0;

    for (uint8_t probeAddress = 0U; probeAddress < 0x80U; probeAddress++)
    {
        i2cHost->Write((uint16_t)probeAddress, &txData, txLength);
        // Wait for I2C module to be ready 
        while (i2cHost->IsBusy())
        {
        }

        i2c_host_error_t errorState = i2cHost->ErrorGet(); // Update errorState with the result of ErrorGet()
        if(errorState == I2C_ERROR_NONE)
        {
            deviceAddresses[devicesFound] = probeAddress;
            devicesFound++;
            (int) printf("Address: 0x%02X I2C_ERROR_NONE \r\n", probeAddress);
            IO_LED_Toggle(); 
        }
        else
        {
            // Handle the error appropriately
            switch (errorState)
            {
                case I2C_ERROR_ADDR_NACK:
                    (int) printf("ERROR: NACK at 0x%02X\r\n", probeAddress);
                    break;
                case I2C_ERROR_DATA_NACK:
                    (int) printf("ERROR: Data NACK at 0x%02X\r\n", probeAddress);
                    break;
                case I2C_ERROR_BUS_COLLISION:
                    (int) printf("ERROR: Bus Collision at 0x%02X\r\n", probeAddress);
                    break;
                default:
                    (int) printf("ERROR: Unknown at 0x%02X\r\n", probeAddress);
                    break;
            }
        }
    }
    (int) printf("End potential I2C bus addresses\r\n\r\n");
    return devicesFound;
}

void I2C_FindAndReportDevices(void)
{
    uint8_t devicesFound = 0;
    uint8_t deviceAddresses[64];  // Note: Adjust the size of this array if memory constraints arise. 
                                  // This array only needs to store the addresses of successfully detected devices.
    
    devicesFound = I2C_ProbeAll(i2cHost, deviceAddresses);

    (int) printf("\r\nDevices found = %u \r\n", devicesFound);

    for (uint8_t i = 0; i < devicesFound; i++)
    {
        (int) printf("0x%02X ", deviceAddresses[i]);
    }
    (int) printf("\r\n\r\n");
    IO_LED_SetLow();  //Turn LED on once all I2C Clients are found (assuming active low LED);   
}

int main(void)
{
    DELAY_milliseconds(200); // Prevent program running when programming 
    
    SYSTEM_Initialize();  
    INTERRUPT_GlobalInterruptEnable();

    (int) printf("Example: 1. Find all I2C clients on bus, Implementation: Interrupts with callbacks, Visualization: Printf with error handling\r\n");
    (int) printf("MCU Device family: PIC18 \r\n\r\n");
    (int) printf("Looking for all devices on i2cHost\r\n");
    I2C_FindAndReportDevices(); 

    while(1){}     
}

------------------------------------------------------------------ */
