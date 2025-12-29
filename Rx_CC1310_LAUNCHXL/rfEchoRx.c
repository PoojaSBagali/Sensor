#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <xdc/std.h>
#include <xdc/runtime/System.h>
#include <ti/sysbios/BIOS.h>
#include <ti/drivers/PIN.h>
#include <ti/drivers/UART.h>
#include <ti/drivers/rf/RF.h>
#include "Board.h"
#include "smartrf_settings.h"

#include <ti/devices/DeviceFamily.h>
#include DeviceFamily_constructPath(driverlib/rf_prop_mailbox.h)
#include DeviceFamily_constructPath(driverlib/rf_data_entry.h)

#define PAYLOAD_LENGTH 30

static RF_Object rfObject;
static RF_Handle rfHandle;
static UART_Handle uart;
static PIN_Handle ledHandle;
static PIN_State ledState;

static dataQueue_t dataQueue;
static uint8_t rxBuffer[sizeof(rfc_dataEntryGeneral_t) + PAYLOAD_LENGTH + 10];
static rfc_propRxOutput_t rxStats;

void rxCallback(RF_Handle h, RF_CmdHandle ch, RF_EventMask e)
{
    if (e & RF_EventRxEntryDone)
    {
        PIN_setOutputValue(ledHandle, Board_PIN_LED1,
                          !PIN_getOutputValue(Board_PIN_LED1));

        rfc_dataEntryGeneral_t *entry = (rfc_dataEntryGeneral_t*)dataQueue.pCurrEntry;
        uint8_t *data = &entry->data;

        uint16_t seq = (data[0] << 8) | data[1];

        char msg[64];
        sprintf(msg, "Seq:%u RSSI:%d\r\n", seq, rxStats.lastRssi);
        UART_write(uart, msg, strlen(msg));

        entry->status = DATA_ENTRY_PENDING;
    }
}

void *mainThread(void *arg0)
{
    UART_init();
    UART_Params uartParams;
    UART_Params_init(&uartParams);
    uartParams.baudRate = 115200;
    uartParams.writeDataMode = UART_DATA_BINARY;
    uart = UART_open(Board_UART0, &uartParams);

    char start[] = "RX Ready\r\n";
    UART_write(uart, start, strlen(start));

    PIN_Config ledTable[] = {
        Board_PIN_LED1 | PIN_GPIO_OUTPUT_EN | PIN_GPIO_LOW,
        PIN_TERMINATE
    };
    ledHandle = PIN_open(&ledState, ledTable);

    rfc_dataEntryGeneral_t *entry = (rfc_dataEntryGeneral_t*)rxBuffer;
    entry->status = DATA_ENTRY_PENDING;
    entry->config.type = DATA_ENTRY_TYPE_GEN;
    entry->config.lenSz = 0;
    entry->length = PAYLOAD_LENGTH;
    entry->pNextEntry = (uint8_t*)entry;

    dataQueue.pCurrEntry = (uint8_t*)entry;
    dataQueue.pLastEntry = NULL;

    RF_cmdPropRx.pQueue = &dataQueue;
    RF_cmdPropRx.pOutput = (uint8_t*)&rxStats;
    RF_cmdPropRx.maxPktLen = PAYLOAD_LENGTH;
    RF_cmdPropRx.pktConf.bRepeatOk = 1;
    RF_cmdPropRx.pktConf.bRepeatNok = 1;

    RF_Params rfParams;
    RF_Params_init(&rfParams);

    rfHandle = RF_open(&rfObject, &RF_prop,
                      (RF_RadioSetup*)&RF_cmdPropRadioDivSetup,
                      &rfParams);

    RF_runCmd(rfHandle, (RF_Op*)&RF_cmdFs, RF_PriorityNormal, NULL, 0);

    RF_runCmd(rfHandle, (RF_Op*)&RF_cmdPropRx,
             RF_PriorityNormal, &rxCallback,
             RF_EventRxEntryDone);

    return NULL;
}
