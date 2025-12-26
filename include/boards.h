/**
 * @file boards.h
 *
 * @brief Boards header
 *
 * @version v0.0.0
 *
 */

#ifndef BOARDS_H
#define BOARDS_H

#include "version.h"

#if defined (BOARD_INC)
  #include STRINGIZE(BOARD_INC.h)
#else
#error "Board is not defined"
#endif

#endif