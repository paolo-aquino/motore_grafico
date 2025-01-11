/**
 * @file		main.h
 * @brief		Header file defining platform-specific separators for file paths.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once

// Export API:
#ifdef _WINDOWS

#define SEPARATOR "\\"

#else // Under linux
#define SEPARATOR "/"
#endif


