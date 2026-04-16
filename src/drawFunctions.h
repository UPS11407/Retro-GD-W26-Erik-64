#ifndef DRAW_FUNCS_H
#define DRAW_FUNCS_H

#include <libdragon.h>
#include <GL/gl.h>
#include <GL/gl_integration.h>

void draw_plane(float bb[2], int spriteIndex, rdpq_texparms_t *params);
void draw_cube(float bb[3], int spriteIndex, rdpq_texparms_t *params);


static const char *texture_path[7] = {
    "rom:/wood_texture.sprite",
    "rom:/other_texture.sprite",
    "rom:/sprite_texture.sprite",
    "rom:/physics_texture.sprite",
    "rom:/cube_texture.sprite",
    "rom:/wood_texture.sprite",
    "rom:/metal_texture.sprite"
};

static sprite_t *sprites[7];

void draw_plane(float bb[2], int spriteIndex, rdpq_texparms_t *params)
{
    rdpq_sprite_upload(
            TILE0,
            sprites[spriteIndex],
            params
        );

    glBegin(GL_QUADS);

    float uv_x = bb[0];
    float uv_y = bb[1];

    glTexCoord2f(0.0f, 0.0f); glVertex3f(-bb[0], -bb[1],  0);
    glTexCoord2f(uv_x, 0.0f); glVertex3f( bb[0], -bb[1],  0);
    glTexCoord2f(uv_x, uv_y); glVertex3f( bb[0],  bb[1],  0);
    glTexCoord2f(0.0f, uv_y); glVertex3f(-bb[0],  bb[1],  0);

    glEnd();
}

void draw_cube(float bb[3], int spriteIndex, rdpq_texparms_t *params)
{
    rdpq_sprite_upload(
            TILE0,
            sprites[spriteIndex],
            params
        );

    //map UVs to bounding box
    float uv_x = bb[0];
    float uv_y = bb[1];
    float uv_z = bb[2]; 

    glBegin(GL_QUADS);

    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-bb[0], -bb[1],  bb[2]);
    glTexCoord2f(uv_x, 0.0f); glVertex3f( bb[0], -bb[1],  bb[2]);
    glTexCoord2f(uv_x, uv_y); glVertex3f( bb[0],  bb[1],  bb[2]);
    glTexCoord2f(0.0f, uv_y); glVertex3f(-bb[0],  bb[1],  bb[2]);

    // Back face
    glTexCoord2f(uv_x, 0.0f); glVertex3f(-bb[0], -bb[1], -bb[2]);
    glTexCoord2f(uv_x, uv_y); glVertex3f(-bb[0],  bb[1], -bb[2]);
    glTexCoord2f(0.0f, uv_y); glVertex3f( bb[0],  bb[1], -bb[2]);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( bb[0], -bb[1], -bb[2]);

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-bb[0], -bb[1], -bb[2]);
    glTexCoord2f(uv_z, 0.0f); glVertex3f(-bb[0], -bb[1],  bb[2]);
    glTexCoord2f(uv_z, uv_y); glVertex3f(-bb[0],  bb[1],  bb[2]);
    glTexCoord2f(0.0f, uv_y); glVertex3f(-bb[0],  bb[1], -bb[2]);

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f( bb[0], -bb[1],  bb[2]);
    glTexCoord2f(uv_z, 0.0f); glVertex3f( bb[0], -bb[1], -bb[2]);
    glTexCoord2f(uv_z, uv_y); glVertex3f( bb[0],  bb[1], -bb[2]);
    glTexCoord2f(0.0f, uv_y); glVertex3f( bb[0],  bb[1],  bb[2]);

    // Top face
    glTexCoord2f(0.0f, uv_z); glVertex3f(-bb[0],  bb[1],  bb[2]);
    glTexCoord2f(uv_x, uv_z); glVertex3f( bb[0],  bb[1],  bb[2]);
    glTexCoord2f(uv_x, 0.0f); glVertex3f( bb[0],  bb[1], -bb[2]);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-bb[0],  bb[1], -bb[2]);

    // Bottom face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-bb[0], -bb[1], -bb[2]);
    glTexCoord2f(uv_x, 0.0f); glVertex3f( bb[0], -bb[1], -bb[2]);
    glTexCoord2f(uv_x, uv_z); glVertex3f( bb[0], -bb[1],  bb[2]);
    glTexCoord2f(0.0f, uv_z); glVertex3f(-bb[0], -bb[1],  bb[2]);

    glEnd();
}


#endif