// ----------------------------------------------------------------------------
//	Copyright (C)DigiPen Institute of Technology.
//	Reproduction or disclosure of this file or its contents without the prior
//	written consent of DigiPen Institute of Technology is prohibited.
//	
//	File Name:		Collisions.h
//	Purpose:		Declares static containment and overlap tests between 
//					different primitives.
//	Project:		cs230_tkomair_2_2
//	Author:			Thomas Komair (tkomair@digipen.edu)
// ----------------------------------------------------------------------------
#ifndef COLLISION_H
#define COLLISION_H
// ----------------------------------------------------------------------------

struct Contact
{
	Vector2	mPi;
	Vector2	mNormal;
	float	mPenetration;
};

struct Vector2;
struct Transform2D;

// @DONE in 2.2
//! ---------------------------------------------------------------------------
// \fn		PointInCircle
// \brief	This function determines if a static point is inside a static circle
// 			- P:		The point to test for circle containment
// 			- Center:	Center of the circle
// 			- Radius:	Radius of the circle
// 
//  \return	true if the point is contained in the circle, false otherwise.
// ---------------------------------------------------------------------------
bool PointInCircle(const Vector2 & Pt, const Vector2 & Center, float Radius);

// @DONE in 2.2
//! ---------------------------------------------------------------------------
//	\fn		PointInRect
//	\brief	This function checks if the point Pos is colliding with the rectangle
//			whose center is Rect, width is "Width" and height is Height
//
//  \return	true if the point is contained in the rectangle, false otherwise.
// ---------------------------------------------------------------------------
bool PointInRect(const Vector2 & Pt, const Vector2 & Rect, float Width, float Height);

// @DONE in 2.2
//! ---------------------------------------------------------------------------
//	\fn		PointInOrientedRect
//	\brief	This function checks if the point Pos is colliding with an oriented rectangle
//			whose center is Rect, width is "Width", height is Height and rotation "AngleRad"
//
//  \return	true if the point is contained in the rectangle, false otherwise.
// ---------------------------------------------------------------------------
bool PointInOrientedRect(const Vector2 & Pt, const Vector2 & Rect, float Width, float Height, float AngleRad);

// @TODO
//! ---------------------------------------------------------------------------
//	\fn		CircleToCircle
//	\brief	This function checks for collision between 2 circles. If an overlap
//			 exists AND pResult is not NULL, it stores the contact data into pResult.
//			Circle0: Center is Center0, radius is "Radius0"
//			Circle1: Center is Center1, radius is "Radius1"
//
// \details	
//			- You should check for pResult not being equal to NULL.
//			- You must compute ALL the contact data.
//			- Normal must be from Circle0 to Circle1.
//			- Point of intersection must be on the edge of Circle0. It represents
//			  The point where both circles touch (after collision is resolved).
// 
//  \return	true if both circles overlap, false otherwise.
// ---------------------------------------------------------------------------
bool CircleToCircle(const Vector2 & Center0, float Radius0, const Vector2 & Center1, float Radius1, Contact * pResult = nullptr);

// @TODO
//! ---------------------------------------------------------------------------
// \fn		RectToRect
// \brief	This functions checks if 2 rectangles are colliding. If an overlap
//			 exists AND pResult is not NULL, it stores the contact data into pResult.
//			Rectangle0: Center is pRect0, width is "Width0" and height is "Height0"
//			Rectangle1: Center is pRect1, width is "Width1" and height is "Height1"
// 
// \details	
//			- You should check for pResult not being equal to NULL.
//			- You must compute ALL the contact data.
//			- Normal must be from Rect0 to Rect1.
//			- Skip the computation of the point of intersection if computePti is false
//			- To determine the point of collision, use the following logic:
//				* check if any corner of box2 is inside of box1, if so use 
//				  it as the point of interesection. 
//				* otherwise, check if any corner of box1 is inside of box2, use
//				  it as the point of intersection.
//
//  \return	true if both rectangles overlap, false otherwise.
// ---------------------------------------------------------------------------
bool RectToRect(const Vector2 & Rect0, float Width0, float Height0, const Vector2 & Rect1, float Width1, float Height1, Contact * pResult = nullptr, bool computePti = true);

// @TODO
//! ---------------------------------------------------------------------------
// \fn		RectToCircle
// \brief	This function checks if a circle is colliding with a rectangle. If an overlap
//			 exists AND pResult is not NULL, it stores the contact data into pResult.
//			Rectangle: Defined at center "Rect" of width and height "Width", "Height", respectively
//			Center: Defined at center "Center", and of radius "Radius"
//
// \details	
//			- You should check for pResult not being equal to NULL.
//			- You must handle the case when the circle is inside the rectangle
//			  as described in class. 
//			- You must compute ALL the contact data.
//			- You must assume that the contact viewer is the rectangle. 
//			  (i.e. normal goes from Box to Circle).
// 
//  \return	true if both shapes overlap, false otherwise.
// ---------------------------------------------------------------------------
bool RectToCircle(const Vector2 & Rect, float Width, float Height, const Vector2 & Center, float Radius, Contact* pResult = nullptr);

// @TODO
//! ---------------------------------------------------------------------------
// \fn		OrientedRectToCircle
// \brief	This function checks if a circle is colliding with an oriented rectangle.
//			If an overlap exists, it stores the contact data into pResult.
// 
//			Rectangle: Defined at center "Rect" of width and height "Width", "Height", 
//			and rotation "AngelRad" respectively
//			Center: Defined at center "Center", and of radius "Radius"
// 
// \details	
//			- You should check for pResult not being equal to NULL.
//			- You should use RectToCircle.
//			- You must compute ALL the contact data.
//			- You must assume that the contact viewer is the OBB. (i.e. normal goes from 
//			  Box to Circle).
//
//  \return	true if both shapes overlap, false otherwise.
// ---------------------------------------------------------------------------
bool OrientedRectToCircle(const Vector2 & Rect, float Width, float Height, float AngleRad, const Vector2 & Center, float Radius, Contact* pResult = nullptr);

// @TODO
//! ---------------------------------------------------------------------------
// \fn		OrientedRectToOrientedRectEx
// \brief	Checks overlap between two oriented box, using the Separating Axis
// 			Theorem described in class. If an overlap exists, it stores the 
// 			contact data into pResult.
//
// \details	
//			- You should check for pResult not being equal to NULL
//			- You must compute ALL the contact data.
//			- Normal should always be from OBB1 to OBB2
//			- Skip the computation of the point of intersection if computePti is false
// 
//  \return	true if the shapes overlap, false otherwise
// ---------------------------------------------------------------------------
bool OrientedRectToOrientedRect(const Transform2D& OBB1, const Transform2D& OBB2, Contact* pResult = nullptr, bool computePi = true);

#endif
