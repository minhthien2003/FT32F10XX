#include "main.h"
#include "DevComm.h"
#include "HalI2C.h"
#include "DevGPIO.h"
#include "DevTimer.h"
#include "DevADC.h"


int main(void)
{

    //Init UART
    //UART_CONFIG();
    DEVCOM->Initialize();
    I2C_InitBus(I2C1, 100000);
    DevGPIOInit();

    SysTick_Config(SystemCoreClock / 1000); // 1ms tick
    DevTimerInit();

    DevADCInit();

    while (1)
    {
        /* code */
        ;
    }
    
}
