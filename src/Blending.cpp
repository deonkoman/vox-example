#include "Blending.h"
#include "Graphics.h"

void DisableBlending()
{
    glDisable(GL_BLEND);
}


void EnableAlphaBlending()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void EnableAdditiveBlending()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
}