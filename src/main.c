#include <stdio.h>
#include <string.h>
#include <math.h>

//engine includes
#include <libdragon.h>

//controller includes
#include <joypad.h>

//openGL includes
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/gl_integration.h>

//project includes
#include "physics.h"
#include "drawFunctions.h"
#include "RFIDController.h"

void DrawFunctionGeneric(physics_object_t *obj)
{
    switch (obj->drawType)
    {
        case 0: //cube
            draw_cube(obj->boundingBox, obj->spriteIndex, &obj->texParams);
            break;
        case 1: //plane
            draw_plane(obj->boundingBox, obj->spriteIndex, &obj->texParams);
            break;
        
        default:
            break;
    }
}

int main(void)
{
    #pragma region Physics Objects
    //phyiscs init
    physics_object_t player = {
        .isActive = true,
        .tag = "player",

        .position = {0, -10, 5},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},

        .isStatic = false,
        .isIgnoredForCollisions = false,
        .boundingBox = {1, 1, 1.5f},
        .mass = 1.0f,

        .isDrawn = false,
        .isRotating = false,
        .flag = 0b00000000
    };

    physicsObjects[0] = &player;

    physics_object_t cube1 = {
        .isActive = true,
        .tag = "geometry",

        .position = {0, 0, 8},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {0, 4, 6},
        
        .isStatic = false,
        .isIgnoredForCollisions = false,
        .boundingBox = {2, 2, 2},
        .swappedBoundingBox = {6, 2, 2},
        .mass = 2.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 3,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE
        },
    };

    physicsObjects[1] = &cube1;

    physics_object_t cube2 = {
        .isActive = true,
        .tag = "geometry",

        .position = {5, 0, 0},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {5, -1, 3},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {2, 2, 3.0f},
        .swappedBoundingBox = {2, 2, 1},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 3,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[2] = &cube2;

    physics_object_t floorPlane = {
        .isActive = true,
        .tag = "ground",

        .position = {0, 0, -3},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {40, 40, 0.15f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 1,
        .spriteIndex = 5,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[3] = &floorPlane;

    physics_object_t bombObj = {
        .isActive = false,
        .tag = "bomb",
        
        .position = {0, 0, 0},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},

        .isStatic = false,
        .isIgnoredForCollisions = true,
        .boundingBox = {0.5f, 0.5f, 0.5f},
        .mass = 0.75f,
        
        .isDrawn = true,
        .isRotating = true,
        .rotationAngles = {0, 0, 0},
        .rotationIncrement = {0.75f, 0.375f, 0.5625f},
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 1,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE
        },
    };

    physicsObjects[4] = &bombObj;

    physics_object_t cube3 = {
        .isActive = true,
        .tag = "geometry",
        
        .position = {-5, 0, 1.5f},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {-16, 6, 3},
        
        .isStatic = false,
        .isIgnoredForCollisions = false,
        .boundingBox = {2, 2, 4},
        .swappedBoundingBox = {2, 4, 2},
        .mass = 1.0f,
        
        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 3,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE
        },
    };

    physicsObjects[5] = &cube3;

    physics_object_t platform2 = {
        .isActive = true,
        .tag = "geometry",

        .position = {12, 6, 6},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {12, -20, 18},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {5, 5, 1.0f},
        .swappedBoundingBox = {5, 5, 1.0f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 0,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[6] = &platform2;

    physics_object_t platform3 = {
        .isActive = true,
        .tag = "geometry",

        .position = {-12, 0, 8},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {0, -12, 8},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {5, 5, 1.0f},
        .swappedBoundingBox = {5, 5, 0.5f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 0,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[7] = &platform3;

    physics_object_t platform4 = {
        .isActive = true,
        .tag = "geometry",

        .position = {-8, -12, 18},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {10, -2, 24},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {5, 5, 1.0f},
        .swappedBoundingBox = {3, 3, 1.0f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 0,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[8] = &platform4;

    physics_object_t platform5 = {
        .isActive = true,
        .tag = "geometry",

        .position = {0, 0, 1000},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {20, 16, 32},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {5, 5, 1.0f},
        .swappedBoundingBox = {3, 3, 1.0f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 6,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[9] = &platform5;

    physics_object_t platform6 = {
        .isActive = true,
        .tag = "geometry",

        .position = {20, 16, 32},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},
        .swappedPosition = {0, 0, 1000},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {3, 3, 1.0f},
        .swappedBoundingBox = {5, 5, 1.0f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 6,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        },
    };

    physicsObjects[10] = &platform6;

    /*
    physics_object_t movingPlatform = {
        .isActive = true,
        .tag = "geometry",

        .position = {-5, -8, 32},
        .velocity = {0, 0, 0},
        .acceleration = {0, 0, 0},

        .isStatic = true,
        .isIgnoredForCollisions = false,
        .boundingBox = {5, 5, 1.0f},
        .mass = 1.0f,

        .isDrawn = true,
        .isRotating = false,
        .drawFunction = DrawFunctionGeneric,
        .drawType = 0,
        .spriteIndex = 0,
        .texParams = {
            .s.repeats = REPEAT_INFINITE,
            .t.repeats = REPEAT_INFINITE,
        }
    };

    physicsObjects[9] = &movingPlatform; */

    for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++)
    {
        if(physicsObjects[i]->mass == 0) physicsObjects[i]->mass = 1.0f;
    }

    #pragma endregion

    //movement & camera members
    float camYaw = 0;
    float camPitch = 0;
    float camRot[3] = {player.position[0], player.position[1] + 1, player.position[2]}; //cam forward vector

    //shooting members
    bool canShoot = true;
    uint64_t lastShoot = 0;

    debug_init_usblog();
    console_set_debug(true);

    //filesystem init
    dfs_init(DFS_DEFAULT_LOCATION);

    //3D graphics init
    display_init(RESOLUTION_640x480, DEPTH_16_BPP, 3, GAMMA_NONE, FILTERS_RESAMPLE);
    rdpq_init();
    gl_init();

    //texture loading
    for (uint32_t i = 0; i < sizeof(texture_path) / sizeof(texture_path[0]); i++)
    {
        sprites[i] = sprite_load(texture_path[i]);
    }

    float aspect_ratio = (float)display_get_width() / (float)display_get_height();
    float near_plane = 0.5f;
    float far_plane = 130.0f;

    glMatrixMode(GL_PROJECTION);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    glLoadIdentity();
    glFrustum(
        -near_plane*aspect_ratio,
        near_plane*aspect_ratio,
        -near_plane,
        near_plane,
        near_plane,
        far_plane
    );

    //gamepad
    joypad_init();  

    //audio
    audio_init(48000, 4);
    mixer_init(32);

    mixer_ch_set_limits(6, 0, 128000, 0);

    color_t drawColor = {
        .r = 0xFF,
        .g = 0xFF,
        .b = 0xFF,
        .a = 0x00
    };

    //game loop
    while(true) {
        UpdatePhysics();
        CheckGrounded(&player);

        //must use joypad_poll to get current controller status before any of the controller read functions will return the correct values
        joypad_poll();

        joypad_inputs_t currentInput = joypad_get_inputs(0);
        joypad_inputs_t RFIDInput = joypad_get_inputs(1);

        //RFIDInput.btn.a = 1;
        //RFIDInput.btn.b = 1;
        
        ChangeState(RFIDInput, &drawColor, &player);

        //player movement
        float moveDir[2] = {0, 0};

        if(currentInput.btn.c_up)
        {
            camPitch += 2.5f;
        }
        if(currentInput.btn.c_down)
        {
            camPitch -= 2.5f;
        }
        if(currentInput.btn.c_left)
        {
            camYaw -= 2.5f;
        }
        if(currentInput.btn.c_right)
        {
            camYaw += 2.5f;
        }

        //normalize movemdir
        if(moveDir[0] != 0 || moveDir[1] != 0)
        {
            moveDir[0] /= sqrt(pow(moveDir[0], 2) + pow(moveDir[1], 2));
            moveDir[1] /= sqrt(pow(moveDir[0], 2) + pow(moveDir[1], 2));
        }

        if(currentInput.stick_x > 10 || currentInput.stick_x < -10)
        {
            moveDir[0] += currentInput.stick_x * 0.05f;
        }
        if(currentInput.stick_y > 10 || currentInput.stick_y < -10)
        {
            moveDir[1] += currentInput.stick_y * 0.05f;
        }

        //clamp pitch
        if(camPitch > 80.0f) camPitch = 80.0f;
        if(camPitch < -80.0f) camPitch = -80.0f;

        float fx = cos(camPitch * M_PI / 180) * sin(camYaw * M_PI / 180);
        float fy = cos(camPitch * M_PI / 180) * cos(camYaw * M_PI / 180);
        float fz = sin(camPitch * M_PI / 180);

        float forwardX = sin(camYaw * M_PI / 180);
        float forwardY = cos(camYaw * M_PI / 180);

        float rightX = forwardY;
        float rightY = -forwardX;

        //update player velocity from input, relative to camera forward
        player.velocity[0] += (forwardX * moveDir[1] + rightX * moveDir[0]) * 0.25f;
        player.velocity[1] += (forwardY * moveDir[1] + rightY * moveDir[0]) * 0.25f;

        if(sqrt(pow(player.velocity[0], 2) + pow(player.velocity[1], 2)) > 0.25f)
        {
            float tempVel[2];
            tempVel[0] = (player.velocity[0] / sqrt(pow(player.velocity[0], 2) + pow(player.velocity[1], 2))) * 0.25f;
            tempVel[1] = (player.velocity[1] / sqrt(pow(player.velocity[0], 2) + pow(player.velocity[1], 2))) * 0.25f;

            player.velocity[0] = tempVel[0];
            player.velocity[1] = tempVel[1];
        }

        camRot[0] = player.position[0] + fx;
        camRot[1] = player.position[1] + fy;
        camRot[2] = player.position[2] + player.boundingBox[2] + fz;

        joypad_buttons_t newButtons = joypad_get_buttons_pressed(0);
        if(newButtons.a && (grounded || doubleJump))
        {
            if(!grounded) doubleJump = false;
            player.velocity[2] = 0;
            player.velocity[2] += 1.0f; //jump impulse force
        }

        if(lastShoot + (TICKS_PER_SECOND * 2) < get_ticks() && !canShoot)
        {
            canShoot = true;
        }

        if(newButtons.z && canShoot)
        {
            if(player.flag & (1 << 0)){
                lastShoot = get_ticks();
                canShoot = false;
                bombObj.isActive = true;
                bombObj.isStatic = false;
                bombObj.isRotating = true;

                bombObj.rotationAngles[0] = 0;
                bombObj.rotationAngles[1] = 0;
                bombObj.rotationAngles[2] = 0;
                
                bombObj.position[0] = player.position[0];
                bombObj.position[1] = player.position[1];
                bombObj.position[2] = player.position[2] + player.boundingBox[2];
                
                float newVelocity[3];
                newVelocity[0] = camRot[0] - player.position[0];
                newVelocity[1] = camRot[1] - player.position[1];
                newVelocity[2] = camRot[2] - (player.position[2] + player.boundingBox[2]);

                bombObj.velocity[0] = (newVelocity[0] / sqrt(pow(newVelocity[0], 2) + pow(newVelocity[1], 2) + pow(newVelocity[2], 2))) * 2.1f;
                bombObj.velocity[1] = (newVelocity[1] / sqrt(pow(newVelocity[0], 2) + pow(newVelocity[1], 2) + pow(newVelocity[2], 2))) * 2.1f;
                bombObj.velocity[2] = (newVelocity[2] / sqrt(pow(newVelocity[0], 2) + pow(newVelocity[1], 2) + pow(newVelocity[2], 2))) * 1.2f;


                bombObj.timer = get_ticks();
            }
        }

        //audio buffers
        if(audio_can_write()){
            short *buf = audio_write_begin();

            mixer_poll(buf, audio_get_buffer_length());

            audio_write_end();
        }


        //grab frame and z buffers
        surface_t* disp = display_get();
        surface_t* zbuf = display_get_zbuf();

        //attach buffers to display processor
        rdpq_attach_clear(disp, zbuf);

        //set background to white
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        rdpq_set_mode_fill(drawColor);
        rdpq_fill_rectangle(0, 0, display_get_width(), display_get_height());

        //texture init
        gl_context_begin();
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(
            player.position[0], player.position[1], player.position[2]+player.boundingBox[2], //position (z is increased by bounding box so camera is at head level)
            camRot[0], camRot[1], camRot[2], //forward vector
            0, 0, 1 //up vector
        );

        glEnable(GL_RDPQ_TEXTURING_N64);

        glTexSizeN64(16, 16);

        rdpq_set_mode_standard();
        rdpq_mode_filter(FILTER_BILINEAR);
        rdpq_mode_blender(RDPQ_BLENDER_MULTIPLY);

        for(int i = 0; i < sizeof(physicsObjects) / sizeof(physicsObjects[0]); i++)
        {
            physics_object_t* currentObj = physicsObjects[i];
            if(!currentObj->isActive) continue;
            if(!currentObj->isDrawn) continue;

            glPushMatrix();
            glTranslatef(currentObj->position[0], currentObj->position[1], currentObj->position[2]);

            if(currentObj->isRotating)
            {
                glRotatef(currentObj->rotationAngles[0], 1.0f, 0.0f, 0.0f);
                glRotatef(currentObj->rotationAngles[1], 0.0f, 1.0f, 0.0f);
                glRotatef(currentObj->rotationAngles[2], 0.0f, 0.0f, 1.0f);

                currentObj->rotationAngles[0] += currentObj->rotationIncrement[0];
                currentObj->rotationAngles[1] += currentObj->rotationIncrement[1];
                currentObj->rotationAngles[2] += currentObj->rotationIncrement[2];
            }

            currentObj->drawFunction(currentObj);

            glPopMatrix();
        }

        glDisable(GL_RDPQ_TEXTURING_N64);

        gl_context_end();

        //send frame buffer to display
        rdpq_detach_show();
    }

    //disable gamepad system
    joypad_close();

    wav64_close(&wav);

    audio_close();
    mixer_close();
}