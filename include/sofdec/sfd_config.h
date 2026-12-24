#ifndef SOFDEC_SFD_CONFIG_H
#define SOFDEC_SFD_CONFIG_H

#include "sofdec/sfd_handle.h"

/* What SFD_Init takes. */
typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    int vsync_frequency;
} SfdLibraryConfig;

#endif
