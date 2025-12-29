#include <stdint.h>
#include <string.h>

/* Drivers */
#include <ti/drivers/GPIO.h>
#include <ti/drivers/UART2.h>
#include <ti/drivers/rf/RF.h>

/* SysConfig */
#include "ti_drivers_config.h"
#include "ti_radio_config.h"

#define PAYLOAD_LEN 2

static RF_Object rfObject;
static RF_Handle rfHandle;
static uint8_t packet[PAYLOAD_LEN];

void *mainThread(void *arg0)
{
    /* ---------------- UART2 ---------------- */
    UART2_Params uartParams;
    UART2_Params_init(&uartParams);
    uartParams.baudRate  = 115200;
    uartParams.readMode  = UART2_Mode_BLOCKING;
    uartParams.writeMode = UART2_Mode_BLOCKING;

    UART2_Handle uart = UART2_open(CONFIG_UART2_0, &uartParams);
    if (uart == NULL) {
        while (1);
    }

    UART2_rxEnable(uart);

    UART2_write(uart,
                (uint8_t *)"TX START\r\n",
                strlen("TX START\r\n"),
                NULL);

    /* ---------------- GPIO ---------------- */
    GPIO_init();
    GPIO_setConfig(CONFIG_GPIO_RLED,
                   GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);

    /* ---------------- RF ---------------- */
    RF_Params rfParams;
    RF_Params_init(&rfParams);

    RF_cmdPropTx.pktLen = PAYLOAD_LEN;
    RF_cmdPropTx.pPkt   = packet;
    RF_cmdPropTx.startTrigger.triggerType = TRIG_NOW;

    rfHandle = RF_open(&rfObject,
                       &RF_prop,
                       (RF_RadioSetup *)&RF_cmdPropRadioDivSetup,
                       &rfParams);

    RF_runCmd(rfHandle,
              (RF_Op *)&RF_cmdFs,
              RF_PriorityNormal,
              NULL,
              0);

    uint16_t seq = 0;

    /* ---------------- TX LOOP ---------------- */
    while (1)
    {
        packet[0] = seq >> 8;
        packet[1] = seq & 0xFF;
        seq++;

        RF_runCmd(rfHandle,
                  (RF_Op *)&RF_cmdPropTx,
                  RF_PriorityNormal,
                  NULL,
                  0);

        GPIO_toggle(CONFIG_GPIO_RLED);

        UART2_write(uart,
                    (uint8_t *)"TX\r\n",
                    4,
                    NULL);

        RF_yield(rfHandle);

        /* simple delay */
        for (volatile uint32_t i = 0; i < 2000000; i++);
    }
}
