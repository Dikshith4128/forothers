#include "system_init.h"
#include "mcu_system.h"
#include "mcu.h"
#include "mcu_gpio.h"
#include "bsp.h"


void system_init()
{

    mcu_init();
    //mcu_clock_config_hse();
    mcu_clock_config_hse_pll48();
    bsp_init();

}


void gpio_test_init()
{
    mcu_gpio_init();
}


