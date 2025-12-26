#include "fuse.h"
#include "relay.h"
#include "voltage_detector.h"
#include "switches.h"

/** Global variables **********************************************************/
/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

fuse_status_t fuse_get_status() {
	if (switches_get_fuse()) {
		if (relay_get()) {
			if (voltage_detector_get()) {
				return FUSE_OK;
			} else {
				return FUSE_NOK;
			}
		} else {
			return FUSE_UNK;
		}
	} else {
		return FUSE_NA;
	}
}