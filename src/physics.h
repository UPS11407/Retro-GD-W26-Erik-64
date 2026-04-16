#ifndef PHYSICS_H
#define PHYSICS_H

#include "audio.h"

//maximum value of long divided by (1<<16) to prevent cast overflow when objects are thrown off the map or very far away.
#define LONG_MIN -32767
#define LONG_MAX 32767

struct physics_object; //early declaration to avoid warning message in function pointer

typedef void (*DrawFunction)(struct physics_object*);
typedef void (*UpdateFunction)(struct physics_object*);

void UpdatePhysics();
void CheckGrounded(struct physics_object *playerObj);
void ResetTransform(struct physics_object *obj, uint8_t vecFlag);

typedef struct physics_object{
    //object members
    bool isActive;
    char tag[10]; //10 bytes of storage for tag strings.
    UpdateFunction updateFunction;

    //transform members
    float position[3];
    float velocity[3];
    float acceleration[3];
    float swappedPosition[3]; //only required if object is tagged "geometry"

    //physics members
    bool isStatic;
    bool isIgnoredForCollisions;
    float boundingBox[3]; //half extents of the bounding box
    float swappedBoundingBox[3]; //only required if object is tagged "geometry"
    float mass; //default 1.0f

    //rendering members
    bool isDrawn;
    bool isRotating;
    float rotationAngles[3]; //optional unless isRotating
    float rotationIncrement[3]; //optional unless isRotating
    DrawFunction drawFunction; //optional
    uint8_t drawType; //optional
    int spriteIndex; //optional
    rdpq_texparms_t texParams; //optional

    //blanket members
    struct physics_object *objReferences[6]; //optional. 6 objects can be referenced at any time from this object.
    //0 -> moving platform point A
    //1 -> moving platform point B
    //2-5 unused
    uint8_t flag; //optional, byte for flagging

    //misc members
    uint64_t timer; //optional

} physics_object_t;

static physics_object_t *physicsObjects[11]; //array of physics objects in the scene for physics updates

static bool grounded = false;
static bool doubleJump = true;

void UpdatePhysics()
{
    for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++)
    {
        physics_object_t* currentObj = physicsObjects[i];

        if(currentObj->isActive == false) continue;

        //handle bomb increment
        if(strcmp(currentObj->tag, "bomb") == 0)
        {
            if(get_ticks() - currentObj->timer >= TICKS_PER_SECOND * 2)
            {
                currentObj->isActive = false;
                ResetTransform(currentObj, 0b100); //reset acceleration

                //explode logic
                for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++)
                {
                    physics_object_t* otherObj = physicsObjects[i];

                    if (otherObj == currentObj) continue;
                    if(!otherObj->isActive) continue;
                    if(otherObj->isStatic) continue;

                    float distance = sqrt(pow(currentObj->position[0] - otherObj->position[0], 2) + pow(currentObj->position[1] - otherObj->position[1], 2) + pow(currentObj->position[2] - otherObj->position[2], 2));
                    if(distance <= 10.0f)
                    {
                        float forceVec[3];
                        forceVec[0] = ((otherObj->position[0] - currentObj->position[0]) / distance * 4.0f) / otherObj->mass;
                        forceVec[1] = ((otherObj->position[1] - currentObj->position[1]) / distance * 4.0f) / otherObj->mass;
                        forceVec[2] = ((otherObj->position[2] - currentObj->position[2]) / distance * 4.0f) / otherObj->mass;

                        otherObj->velocity[0] += forceVec[0];
                        otherObj->velocity[1] += forceVec[1];
                        otherObj->velocity[2] += forceVec[2];
                    }
                }

                wav64_open(&wav, "rom:/bomb_sfx.wav64");
                wav64_play(&wav, 0);

                continue;
            }
        }

        if(currentObj->isStatic) continue;

        //update position
        bool canMove[3] = {true, true, true};
        for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++)
        {
            physics_object_t* otherObj = physicsObjects[i];
            if (otherObj == currentObj) continue;
            if (!otherObj->isActive) continue;
            if (otherObj->isIgnoredForCollisions) continue;
            if (strcmp(currentObj->tag, "bomb") == 0 && strcmp(otherObj->tag, "player") == 0) continue;

            //break it down into components (ex. can't move down but can move left/right)
            bool collidingX = (currentObj->position[0] + currentObj->velocity[0]) - currentObj->boundingBox[0] <= otherObj->position[0] + otherObj->boundingBox[0] && //xMin
                              (currentObj->position[0] + currentObj->velocity[0]) + currentObj->boundingBox[0] >= otherObj->position[0] - otherObj->boundingBox[0] && //xMax
                              currentObj->position[1] - currentObj->boundingBox[1] <= otherObj->position[1] + otherObj->boundingBox[1] && //yMin
                              currentObj->position[1] + currentObj->boundingBox[1] >= otherObj->position[1] - otherObj->boundingBox[1] && //yMax
                              currentObj->position[2] - currentObj->boundingBox[2] <= otherObj->position[2] + otherObj->boundingBox[2] && //zMin
                              currentObj->position[2] + currentObj->boundingBox[2] >= otherObj->position[2] - otherObj->boundingBox[2];   //zMax
                             
            bool collidingY = (currentObj->position[1] + currentObj->velocity[1]) - currentObj->boundingBox[1] <= otherObj->position[1] + otherObj->boundingBox[1] && //yMin
                              (currentObj->position[1] + currentObj->velocity[1]) + currentObj->boundingBox[1] >= otherObj->position[1] - otherObj->boundingBox[1] && //yMax
                              currentObj->position[0] - currentObj->boundingBox[0] <= otherObj->position[0] + otherObj->boundingBox[0] && //xMin
                              currentObj->position[0] + currentObj->boundingBox[0] >= otherObj->position[0] - otherObj->boundingBox[0] && //xMax
                              currentObj->position[2] - currentObj->boundingBox[2] <= otherObj->position[2] + otherObj->boundingBox[2] && //zMin
                              currentObj->position[2] + currentObj->boundingBox[2] >= otherObj->position[2] - otherObj->boundingBox[2];   //zMax
                             
            bool collidingZ = (currentObj->position[2] + currentObj->velocity[2]) - currentObj->boundingBox[2] <= otherObj->position[2] + otherObj->boundingBox[2] && //zMin
                              (currentObj->position[2] + currentObj->velocity[2]) + currentObj->boundingBox[2] >= otherObj->position[2] - otherObj->boundingBox[2] && //zMax
                              currentObj->position[0] - currentObj->boundingBox[0] <= otherObj->position[0] + otherObj->boundingBox[0] && //xMin
                              currentObj->position[0] + currentObj->boundingBox[0] >= otherObj->position[0] - otherObj->boundingBox[0] && //xMax
                              currentObj->position[1] - currentObj->boundingBox[1] <= otherObj->position[1] + otherObj->boundingBox[1] && //yMin
                              currentObj->position[1] + currentObj->boundingBox[1] >= otherObj->position[1] - otherObj->boundingBox[1];   //yMax

            if(collidingX)
            {
                canMove[0] = false;
                otherObj->velocity[0] += currentObj->velocity[0] * (currentObj->mass / otherObj->mass);
            }
            if(collidingY)
            {
                canMove[1] = false;
                otherObj->velocity[1] += currentObj->velocity[1] * (currentObj->mass / otherObj->mass);
            } 
            if(collidingZ)
            {
                canMove[2] = false;
                otherObj->velocity[2] += currentObj->velocity[2] * (currentObj->mass / otherObj->mass);
            }
        }

        if(strcmp(currentObj->tag, "bomb") == 0 && (!canMove[0] || !canMove[1] || !canMove[2]))
        {
            //hit wall, stick in place.
            currentObj->isStatic = true;
            currentObj->isRotating = false;
            //update position once more and then stick
            currentObj->position[0] += currentObj->velocity[0];
            currentObj->position[1] += currentObj->velocity[1];
            currentObj->position[2] += currentObj->velocity[2];

            ResetTransform(currentObj, 0b110); //reset velocity and acceleration

            break;
        }

        if(canMove[0]) currentObj->position[0] += currentObj->velocity[0];
        else
        {
            currentObj->velocity[0] = 0;
        }

        if(canMove[1]) currentObj->position[1] += currentObj->velocity[1]; 
        else
        {
            currentObj->velocity[1] = 0;
        }

        if(canMove[2]) currentObj->position[2] += currentObj->velocity[2]; 
        else
        {
            currentObj->velocity[2] = 0;
        }
        //update velocity based on acceleration
        currentObj->velocity[0] += currentObj->acceleration[0];
        currentObj->velocity[1] += currentObj->acceleration[1];
        currentObj->velocity[2] += currentObj->acceleration[2];

        //apply gravity
        currentObj->acceleration[2] = -0.05f;

        //apply friction
        if(currentObj->velocity[0] != 0)
        {
            currentObj->velocity[0] *= 0.83f;
        }
        if(currentObj->velocity[1] != 0)
        {
            currentObj->velocity[1] *= 0.83f;
        }
        if(currentObj->velocity[2] != 0)
        {
            currentObj->velocity[2] *= 0.98f;
        }

        if(currentObj->position[0] >= LONG_MAX || currentObj->position[0] <= LONG_MIN || currentObj->position[1] >= LONG_MAX || currentObj->position[1] <= LONG_MIN || currentObj->position[2] >= LONG_MAX || currentObj->position[2] <= LONG_MIN)
        {
            ResetTransform(currentObj, 0b111); //reset position, velocity, and acceleration
            currentObj->isActive = false;
        }
    }
}

void CheckGrounded(physics_object_t *physicsObj)
{
    grounded = false;
    for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++)
    {
        physics_object_t* otherObj = physicsObjects[i];
        if (otherObj == physicsObj) continue;
        if(!otherObj->isActive) continue;
        if (!otherObj->isStatic) continue;

        //if the player's zMin is less than 0.1 units above the other object's zMax, but not below the other object's zMin, and the player's x and y ranges overlap with the other object, then we are grounded.
        if((physicsObj->position[2] - physicsObj->boundingBox[2]) - (otherObj->position[2] + otherObj->boundingBox[2]) <= 0.1f && //zMin
           (physicsObj->position[2] - physicsObj->boundingBox[2]) >= (otherObj->position[2] - otherObj->boundingBox[2]) && //zMin
           physicsObj->position[0] - physicsObj->boundingBox[0] <= otherObj->position[0] + otherObj->boundingBox[0] && //xMin
           physicsObj->position[0] + physicsObj->boundingBox[0] >= otherObj->position[0] - otherObj->boundingBox[0] && //xMax
           physicsObj->position[1] - physicsObj->boundingBox[1] <= otherObj->position[1] + otherObj->boundingBox[1] && //yMin
           physicsObj->position[1] + physicsObj->boundingBox[1] >= otherObj->position[1] - otherObj->boundingBox[1])   //yMax
        {
            grounded = true;
            doubleJump = true;
            break;
        }
    }
}

void ResetTransform(physics_object_t *obj, uint8_t vecFlag)
{
    if (vecFlag & (1<<0)) //reset position
    {
        obj->position[0] = 0;
        obj->position[1] = 0;
        obj->position[2] = 0;
    }
    if (vecFlag & (1<<1)) //reset velocity
    {
        obj->velocity[0] = 0;
        obj->velocity[1] = 0;
        obj->velocity[2] = 0;
    }
    if (vecFlag & (1<<2)) //reset acceleration
    {
        obj->acceleration[0] = 0;
        obj->acceleration[1] = 0;
        obj->acceleration[2] = 0;
    }
}

#endif