ifndef ENERGY_METER_MK
define ENERGY_METER_MK
1
endef

# Include the module's common dependencies
include common/src/can/can_node.mk

# Add the module's source file to the compilation
CSRC += common/src/can/energy_meter.c

endif # ENERGY_METER_MK