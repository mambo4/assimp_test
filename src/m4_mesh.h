
/********************************************************************************
m4_structType enum

to levergae Eskil Steenberg's cool struct header trick
https://youtu.be/443UNeGrFoM?list=PLUJn3SlcLb962Lm7rrGJoYhYa1LJwWgFL&t=4278

TODO: this should be in a seperate m4_struct.h or .cpp

********************************************************************************/
typedef enum{
    M4_ST_MESH,
    M4_ST_SKINMESH,
    M4_ST_COUNT
}m4_structType;

//TODO: this should be in a seperate m4_struct.h or .cpp
typedef struct{
    char name[32];
    m4_structType type;
}m4_structTypeHeader;

/********************************************************************************
m4_mesh structs
holds static mesh data for m4_vulkan engine (TBW lol)
********************************************************************************/

typedef struct{
    union {
        float x;
        float r;
    };

    union {
        float y;
        float g;
    };

    union {
        float z;
        float b;
    };

}m4_vec3;

typedef struct{
    union {float x = 0.0f;float u;};
    union {float y = 0.0f;float v;};
}m4_vec2;

typedef struct{
    unsigned int numVertices;
    int numVeretxColorChannels;
    int numUvChannels;
    int numBones;
    int numInfluencesPerVert;

    m4_vec3 *pVertices;
    m4_vec3 *pNormals;
    m4_vec3 *pTangents;
    m4_vec3 *pBitangents; 
    m4_vec2 *pUVs;

}m4_mesh;
