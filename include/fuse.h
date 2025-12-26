/**
 * @file fuse.h
 *
 * @brief Fuse module header
 *
 * Module that calculates the state of a fuse based on the state of a relay
 * and a voltage measurement.
 *
 * @version v0.0.0
 *
 */

#ifndef __FUSE_H
#define __FUSE_H

/**
 * @brief Fuse status type
 */
typedef enum {
	FUSE_UNK = 0, /**< Unknown fuse status. */
	FUSE_OK  = 1, /**< Fuse in good condition. */
	FUSE_NOK = 2, /**< Fuse in bad condition. */
	FUSE_NA  = 3, /**< Fuse not available. */
} fuse_status_t;

/**
 * @brief Calculates the state of the fuse
 *
 * @retval FUSE_UNK if the fuse status is unknown.
 * @retval FUSE_OK if the fuse is in good condition.
 * @retval FUSE_NOK if the fuse is in bad condition.
 * @retval FUSE_NA if the fuse is not available.
 */
fuse_status_t fuse_get_status();

#endif // __FUSE_H