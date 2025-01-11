/**
 * @file		OvLight.h
 * @brief		Declaration of the OvLight class and its Subtype enumeration for representing different light types in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


class ENG_API OvLight
{
public://
    /**
     * @brief Enumeration representing the kind of light.
     */
    enum class Subtype : int
    {
        OMNI = 0,           ///< Omni light type.
        DIRECTIONAL,        ///< Directional light type.
        SPOT,               ///< Spot light type.
        LAST                ///< Terminator to indicate the last subtype.
    };
};
