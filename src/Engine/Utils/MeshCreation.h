#ifndef MESHCREATION_H_
#define MESHCREATION_H_

// forward declare the triangle list structure
struct AEGfxTriList;

AEGfxTriList * MakeAEQuad(unsigned color);
AEGfxTriList * MakeAECircle(unsigned precision, unsigned color);

#endif
