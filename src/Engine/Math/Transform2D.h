// ----------------------------------------------------------------------------
//	Copyright (C)DigiPen Institute of Technology.
//	Reproduction or disclosure of this file or its contents without the prior
//	written consent of DigiPen Institute of Technology is prohibited.
//
//	File Name:		Transform2D.h
//	Purpose:		Declaration of Transform2D class and operations.
//	Project:		cs230_tkomair_2
//	Author:			Thomas Komair (tkomair@digipen.edu)
// ----------------------------------------------------------------------------
#ifndef TRANSFORM_2D_H_
#define TRANSFORM_2D_H_
//-----------------------------------------------------------------------------
#include "Vector2.h"
#include "Matrix33.h"

struct Transform2D
{
    Vector2 mPosition    = {0.0f, 0.0f}; // Position
    Vector2 mScale       = {1.0f, 1.0f}; // Scale
    float   mOrientation = 0.0f;         // Orientation in radians!
};

// Matrix computation
// @TODO
//! ---------------------------------------------------------------------------
// \fn		ToMatrix
// \brief	Returns the local to world matrix such that M = T*R*S
// ---------------------------------------------------------------------------
Matrix33 ToMatrix(const Transform2D * pTransform);
 
// @TODO
//! ---------------------------------------------------------------------------
// \fn		ToInvMatrix
// \brief	Returns the world to local matrix such that Minv = Sinv*Rinv*Tinv.
//			IMPORTANT:
//			You can't use AEMtx33Inverse for this function, you must compute
//			each inverse matrix separately and concatenate them in the correct
//			order.
// ---------------------------------------------------------------------------
Matrix33 ToInvMatrix(const Transform2D * pTransform);


// @TODO
//! ---------------------------------------------------------------------------
// \fn		Concat
// \brief	Transform concatenation as seen in class, such that
//			result = pTransform1 * pTransform2.
//			IMPORTANT: YOU CAN'T USE MATRICES IN THIS FUNCTION
// ---------------------------------------------------------------------------
Transform2D Concat(const Transform2D * pTransform1, const Transform2D * pTransform2);


// @TODO
//! ---------------------------------------------------------------------------
// \fn		InverseConcat
// \brief	Transform concatenation as seen in class, such that
//			result = inverse(pTransform1) * pTransform2.
//			IMPORTANT: YOU CAN'T USE MATRICES IN THIS FUNCTION
// ---------------------------------------------------------------------------
Transform2D InverseConcat(const Transform2D * pTransform1, const Transform2D * pTransform2);

#endif // TRANSFORM_2D_H_