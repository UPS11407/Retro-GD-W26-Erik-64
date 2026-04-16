#ifndef RFID_H

#include <libdragon.h>
#include "physics.h"
#include "drawFunctions.h"

int lastState = 3;
int currentState = 3;

void ChangeColor(joypad_inputs_t RFIDInput, color_t *color)
{
    if(RFIDInput.btn.a && RFIDInput.btn.b){
        lastState = currentState;
        currentState = 2;
        *color = (color_t){
            .r = 0x00,
            .g = 0x00,
            .b = 0xFF,
            .a = 0x00
        };

        return;
    }

    if(RFIDInput.btn.a){
        lastState = currentState;
        currentState = 0;
        *color = (color_t){
            .r = 0xFF,
            .g = 0x00,
            .b = 0x00,
            .a = 0x00
        };

        return;
    }

    if(RFIDInput.btn.b){
        lastState = currentState;
        currentState = 1;
        *color = (color_t){
            .r = 0x00,
            .g = 0xFF,
            .b = 0x00,
            .a = 0x00
        };

        return;
    }

    //default case
    lastState = currentState;
    currentState = 3;
    *color = (color_t){
        .r = 0x00,
        .g = 0xFF,
        .b = 0xFF,
        .a = 0x00
    };

    return;
}

static const char *swapped_texture_path[7] = {
    "rom:/rock_texture.sprite", //wood -> spooky rock texture
    "rom:/wood_texture.sprite", //red X -> unused
    "rom:/sprite_texture.sprite", //unused
    "rom:/cube_texture.sprite", //four corners -> missing texture
    "rom:/physics_texture.sprite", //missing texture -> unused
    "rom:/metal_texture.sprite", //wood texture -> metal texture
    "rom:/wood_texture.sprite" //metal texture -> wood texture
};

//A only -> red + grenade works
//B only -> green + texture swap works
//A+B -> blue, no object movement

//A+B to B only -> green, no texture swap
//2 to 1

bool texturesReset = true;
bool geoReset = true;
bool grenadeReset = true;

void ChangeState(joypad_inputs_t RFIDInput, color_t *color, physics_object_t *playerObj)
{
    ChangeColor(RFIDInput, color); //set sky color

    //red sky -> grenade
    //green sky -> texture swaps
    //blue sky -> geo swaps
    
    if(!texturesReset&& currentState != 1){ //reset textures
        for (uint32_t i = 0; i < sizeof(texture_path) / sizeof(texture_path[0]); i++)
        {
            sprites[i] = sprite_load(texture_path[i]);
        }

        texturesReset = true;
    }

    if(!geoReset && !(RFIDInput.btn.a && RFIDInput.btn.b)){ //reset objects
        for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++){
            physics_object_t *obj = physicsObjects[i];

            if(strcmp(obj->tag, "geometry") != 0) continue; //skip if not geo

            ResetTransform(obj, 0b110);

            float temp[3];

            //position
            temp[0] = obj->position[0];
            temp[1] = obj->position[1];
            temp[2] = obj->position[2];

            obj->position[0] = obj->swappedPosition[0];
            obj->position[1] = obj->swappedPosition[1];
            obj->position[2] = obj->swappedPosition[2];

            obj->swappedPosition[0] = temp[0];
            obj->swappedPosition[1] = temp[1];
            obj->swappedPosition[2] = temp[2];

            //bounding box
            temp[0] = obj->boundingBox[0];
            temp[1] = obj->boundingBox[1];
            temp[2] = obj->boundingBox[2];

            obj->boundingBox[0] = obj->swappedBoundingBox[0];
            obj->boundingBox[1] = obj->swappedBoundingBox[1];
            obj->boundingBox[2] = obj->swappedBoundingBox[2];

            obj->swappedBoundingBox[0] = temp[0];
            obj->swappedBoundingBox[1] = temp[1];
            obj->swappedBoundingBox[2] = temp[2];
        }

        geoReset = true;
    }

    if(!grenadeReset && currentState != 0){
        playerObj->flag &= ~(1<<0); //disable grenade launcher

        grenadeReset = true;
    }

    if(RFIDInput.btn.a && RFIDInput.btn.b && geoReset){
        //geometry objects
        for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++){
            physics_object_t *obj = physicsObjects[i];

            if(strcmp(obj->tag, "geometry") != 0) continue; //skip if not geo

            float temp[3];
            temp[0] = obj->position[0];
            temp[1] = obj->position[1];
            temp[2] = obj->position[2];

            obj->position[0] = obj->swappedPosition[0];
            obj->position[1] = obj->swappedPosition[1];
            obj->position[2] = obj->swappedPosition[2];

            obj->swappedPosition[0] = temp[0];
            obj->swappedPosition[1] = temp[1];
            obj->swappedPosition[2] = temp[2];

            //bounding box
            temp[0] = obj->boundingBox[0];
            temp[1] = obj->boundingBox[1];
            temp[2] = obj->boundingBox[2];

            obj->boundingBox[0] = obj->swappedBoundingBox[0];
            obj->boundingBox[1] = obj->swappedBoundingBox[1];
            obj->boundingBox[2] = obj->swappedBoundingBox[2];

            obj->swappedBoundingBox[0] = temp[0];
            obj->swappedBoundingBox[1] = temp[1];
            obj->swappedBoundingBox[2] = temp[2];
        }

        geoReset = false;

        return;
    }

    if(RFIDInput.btn.a && !RFIDInput.btn.b){
        //enable grenade launcher
        playerObj->flag |= (1<<0);

        grenadeReset = false;

        return;
    }

    if(RFIDInput.btn.b && !RFIDInput.btn.a){
        //texture swap
        for (uint32_t i = 0; i < sizeof(texture_path) / sizeof(texture_path[0]); i++)
        {
            sprites[i] = sprite_load(swapped_texture_path[i]);
        }

        texturesReset = false;

        return;
    }
}


#endif