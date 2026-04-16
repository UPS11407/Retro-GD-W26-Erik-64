#ifndef UPDATE_FUNCS_H
#define UPDATE_FUNCS_H

#include "physics.h"

void UpdatePingPongPlatform(physics_object_t *platformObj);

void UpdatePingPongPlatform(physics_object_t *platformObj)
{
    //move back and forth from point A to point B
    if(platformObj->objReferences[0] == NULL) throw "Error: A ping pong platform is missing point A reference. Object tag: %s", platformObj->tag;
    if(platformObj->objReferences[1] == NULL) throw "Error: A ping pong platform is missing point B reference. Object tag: %s", platformObj->tag;
}

#endif