#ifndef ENERGY_METER_H
#define ENERGY_METER_H

// Energy Meter ---------------------------------------------------------------------------------------------------------------
//
// Author: Jake Nowak
// Date Created: 2026.12.18
//
// Description: Object representing FSAE Energy Meter.
// Driver for receiveing CAN messages from E-meter and transmitting accumulator temperature messages to E-meter.

// Includes -------------------------------------------------------------------------------------------------------------------

// Includes
#include "can_node.h"

// Datatypes ------------------------------------------------------------------------------------------------------------------

typedef struct 
{
    CANDriver* driver;
    sysinterval_t timeoutPeriod;
} emeterConfig_t;

typedef struct
{
    CAN_NODE_FIELDS;

    /// @brief The current measured by the E-meter (A).
    float current;

    /// @brief The voltage measured by the E-meter (V).
    float voltage;

    /// @brief A violation has occured on the E-meter
    bool violation;

    /// @brief The E-meter is currently logging data
    bool logging;

    /// @brief A fault is active on the E-meter
    bool faultActive;

    /// @brief A fault was previously active on the E-meter.
    bool faultPrevActive;

    /// @brief The Energy calcualted by the E-Meter (Whr).
    float energy;
} emeter_t;

void emeterInit(emeter_t* emeter, const emeterConfig_t* config);

#endif // ENERGY_METER_H
