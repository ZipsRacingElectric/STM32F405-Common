// Header 
#include "energy_meter.h"

// Includes
#include <string.h>

// Message IDs ----------------------------------------------------------------------------------------------------------------
#define MEASUREMENT_MESSAGE_ID          0x10D
#define STATUS_MESSAGE_ID               0x40D
#define EMETER_TEMPERATURE_MESSAGE_ID   0x60D
// Conversions ----------------------------------------------------------------------------------------------------------------

// Cell Temperature (C)
#define CELL_TEMP_INVERSE_FACTOR      10.0f
#define CELL_TEMP_OFFSET                0.0f
#define CELL_TEMP_TO_WORD(temp) (uint16_t) (((temp) - CELL_TEMP_OFFSET) * CELL_TEMP_INVERSE_FACTOR + 0.5f)
// Function Prototypes --------------------------------------------------------------------------------------------------------

int8_t emeterReceiveHandler (void *node, CANRxFrame *frame);

// Functions ------------------------------------------------------------------------------------------------------------------

void emeterInit(emeter_t* emeter, const emeterConfig_t* config)
{
    // Initalize the CAN Node
    canNodeConfig_t nodeConfig =
    {
        .driver = config->driver,
        .receiveHandler = emeterReceiveHandler,
        .timeoutHandler = NULL,
        .timeoutPeriod = config->timeoutPeriod,
        .messageCount = 2
    };
    canNodeInit((canNode_t*) emeter, &nodeConfig);
}

// Receive Functions ----------------------------------------------------------------------------------------------------------

void emeterHandleMeasurementMessage (emeter_t* emeter, CANRxFrame* frame)
{
    memcpy (&emeter->current, &frame->data8[0], sizeof (float));
    memcpy (&emeter->voltage, &frame->data8[4], sizeof (float));
}

void emeterHandleStatusMessage (emeter_t* emeter, CANRxFrame* frame)
{
    uint8_t status = frame->data8[0];

    emeter->violation       = (status & 0x01) != 0;
    emeter->logging         = (status & 0x02) != 0;
    emeter->faultActive     = (status & 0x04) != 0;
    emeter->faultPrevActive = (status & 0x08) != 0;

    memcpy (&emeter->energy, &frame->data8[1], sizeof (float));
}

int8_t emeterReceiveHandler(void* node, CANRxFrame* frame)
{
    emeter_t* emeter = (emeter_t*) node;

    // Verify message format
    if (frame->IDE != CAN_IDE_STD ||
        frame->RTR != CAN_RTR_DATA ||
        frame->DLC != 8)
        return -1;
    
    switch (frame->SID)
    {   
        // Voltage and current message
        case MEASUREMENT_MESSAGE_ID:
            emeterHandleMeasurementMessage (emeter, frame);
            return 0;

        // Status message
        case STATUS_MESSAGE_ID:
            emeterHandleStatusMessage (emeter, frame);
            return 1;

        default:
            // Message doesn't belong to this node
            return -1;
    } 
}

// NOTE: Sends BMS sense line temperatures to the E-Meter
msg_t emeterSendTemperatures(emeter_t* emeter, float tempMin, float tempMax, float tempAvg, sysinterval_t timeout)
{   
    CANTxFrame transmit =
    {
        .DLC = 8,
        .IDE = CAN_IDE_STD,
        .SID = EMETER_TEMPERATURE_MESSAGE_ID,
        .data16 =
        {
            CELL_TEMP_TO_WORD(tempMax),
            CELL_TEMP_TO_WORD(tempMin),
            CELL_TEMP_TO_WORD(tempAvg)
        }
    };

    return canTransmitTimeout(emeter->driver, CAN_ANY_MAILBOX, &transmit, timeout);
}