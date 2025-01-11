/**
 * @file		OvMesh.h
 * @brief		Declaration of the OvMesh class and its Subtype enumeration for representing different mesh types in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


class ENG_API OvMesh
{
public://
    /**
     * @brief Enumeration representing the kind of mesh.
     */
    enum class Subtype : int
    {
        DEFAULT = 0,        ///< Default mesh type.
        NORMALMAPPED,       ///< Normal-mapped mesh type.
        TESSELLATED,        ///< Tessellated mesh type.
        LAST                ///< Terminator to indicate the last subtype.
    };
};
