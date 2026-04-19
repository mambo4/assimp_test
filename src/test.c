// TRY VC++ version Iguees?
// https://the-asset-importer-lib-documentation.readthedocs.io/en/latest/usage/use_the_lib.html

// platform
#include <windows.h>
// std
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// assimp
#include <assimp/cimport.h>     // Plain-C interface
#include <assimp/scene.h>       // Output data structure
#include <assimp/postprocess.h> // Post processing flags
#include <assimp/types.h>

#define MESH_FILE ""
#define MSG "\n\n==============  ASSIMP DEMO ===============\n\n"
#define MODEL "../assets/mesh/colored_cube.obj"
#define MODEL2 "../assets/mesh/flat_vase.obj"

const char *msg = MSG;

bool file_exists_windows(const char *filename)
{
    if (filename == NULL)
    {
        printf("file_exists_windows: filename is NULL\n");
        return false;
    }

    DWORD attributes = GetFileAttributesA(filename);

    if (attributes == INVALID_FILE_ATTRIBUTES)
    {
        DWORD err = GetLastError();
        LPSTR msgBuf = NULL;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                       NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&msgBuf, 0, NULL);
        printf("GetFileAttributesA('%s') returned INVALID_FILE_ATTRIBUTES, GetLastError=%lu. %s\n",
               filename, (unsigned long)err, msgBuf ? msgBuf : "(no message)");
        if (msgBuf)
            LocalFree(msgBuf);
        return false;
    }

    if (attributes & FILE_ATTRIBUTE_DIRECTORY)
    {
        printf("file_exists_windows: path '%s' is a directory\n", filename);
        return false;
    }

    return true;
}

void DoTheErrorLogging(const char *errorMessage)
{
    printf(errorMessage);
}

void m4_assimp_print_aiSceneFlags(unsigned int  flags){
    if (flags & AI_SCENE_FLAGS_INCOMPLETE) printf("AI_SCENE_FLAGS_INCOMPLETE ");
    if (flags & AI_SCENE_FLAGS_VALIDATED ) printf("AI_SCENE_FLAGS_VALIDATED ");
    if (flags & AI_SCENE_FLAGS_VALIDATION_WARNING) printf("AI_SCENE_FLAGS_VALIDATION_WARNING ");
    if (flags & AI_SCENE_FLAGS_NON_VERBOSE_FORMAT) printf("AI_SCENE_FLAGS_NON_VERBOSE_FORMAT ");
    if (flags & AI_SCENE_FLAGS_TERRAIN) printf("AI_SCENE_FLAGS_TERRAIN ");
    if (flags & AI_SCENE_FLAGS_ALLOW_SHARED	) printf("AI_SCENE_FLAGS_ALLOW_SHARED ");
    printf("\n");
}

void m4_assimp_print_aiMeshNumUVComponents(unsigned int  mNumUVComponents[]){
    printf("[ ");
    for (int i=0;i < (sizeof (mNumUVComponents) /sizeof (mNumUVComponents[0]));i++) {
        printf("%d , ",mNumUVComponents[i]);
    }
    printf("]\n");
}

void m4_assimp_print_enum_aiPrimitiveType(enum aiPrimitiveType type ){
    switch(type)
    {    
    case  aiPrimitiveType_POINT:
        printf("POINT ");
        break;

    case  aiPrimitiveType_LINE:
        printf("LINE "); 
        break;

    case  aiPrimitiveType_TRIANGLE:
        printf("TRIANGLE ");
        break;

    case  aiPrimitiveType_POLYGON:
        printf("POLYGON ");
        break;

    case  aiPrimitiveType_NGONEncodingFlag :
        printf("NGONEncodingFlag ");
        break;
    }
  
    printf("\n");
}

void m4_assimp_print_aiVector3DArray(struct aiVector3D *aiVector3DArray,unsigned int count){
    for (unsigned int i=0;i<count;i++){
        struct aiVector3D element=aiVector3DArray[i];
        printf("\t\t(%f , %f , %f)\n",element.x,element.y,element.z);
    }
}

void m4_assimp_print_enum_aiPropertyTypeInfo(enum aiPropertyTypeInfo type){
    switch(type)
    {
    case  aiPTI_Float:
        printf(" mType: aiPTI_Float ");
        break;
    case  aiPTI_Double:
        printf(" mType: aiPTI_Double "); 
        break;
    case  aiPTI_String:
        printf(" mType: aiPTI_String ");
        break;
    case  aiPTI_Integer:
        printf(" mType: aiPTI_Integer ");
        break;
    case  aiPTI_Buffer :
        printf(" mType: aiPTI_Buffer ");
        break;
    }
}

void m4_assimp_print_aiMaterial(struct aiMaterial *pMaterial){
    // printf("%d mProperties at  %p\n",pMaterial->mNumProperties,(void*)pMaterial->mProperties);
    for (unsigned int i=0; i<pMaterial->mNumProperties; i++){
        struct aiMaterialProperty *property =pMaterial->mProperties[i];
        char* key=pMaterial->mProperties[i]->mKey.data;
        printf("\t%s",key);
        enum aiPropertyTypeInfo mType=pMaterial->mProperties[i]->mType;
        void* data=pMaterial->mProperties[i]->mData;
        switch(mType){
        case aiPTI_Float:
            float* ai_float=data;
            printf(": %f (float)",*ai_float);
            break;

        case  aiPTI_Double:
            double* ai_double=data;
            printf(": %f (double)",*ai_double);
            break;

        case  aiPTI_String:
            struct aiString* ai_string=data;
            printf(": %s",ai_string->data);
            
            break;
        case  aiPTI_Integer:
            int* ai_int=data;
            printf(": %d (int)",*ai_int);
            break;

        case  aiPTI_Buffer :
            printf(": %f(buffer)",pMaterial->mProperties[i]->mData);
            break;
        }
        printf("\n");
    }
}

void m4_assimp_print_scene_data(const struct aiScene* scene, const char* fileName){
    printf("file: '%s'\n", fileName);
    printf("mName: '%s'\n", scene->mName.data);
    printf("mRootNode: '%s'\n", scene->mRootNode->mName.data);
    printf("mFlags bits: ");
    m4_assimp_print_aiSceneFlags(scene->mFlags);
    printf("mNumMeshes: %d\n",scene->mNumMeshes);

    for(int i=0;i<scene->mNumMeshes;i++){
        printf("mMeshses[%d]:\n",i);
        struct aiMesh *pMesh=scene->mMeshes[i];
        printf("\tmName: '%s'\n",pMesh->mName.data);
        printf("\t%d mVertcies at %p\n",pMesh->mNumVertices,(void*)pMesh->mVertices);
        m4_assimp_print_aiVector3DArray(pMesh->mVertices,pMesh->mNumVertices);
        printf("\n");
        printf("\t%d mNormals at: %p \n",pMesh->mNumVertices,(void*)pMesh->mNormals);
        m4_assimp_print_aiVector3DArray(pMesh->mNormals,pMesh->mNumVertices);
        printf("\t%d mTangents at: %p \n",pMesh->mNumVertices,(void*)pMesh->mTangents);
        m4_assimp_print_aiVector3DArray(pMesh->mTangents,pMesh->mNumVertices);
        printf("\t%d mBitangents at: %p \n",pMesh->mNumVertices,(void*)pMesh->mBitangents);
        m4_assimp_print_aiVector3DArray(pMesh->mBitangents,pMesh->mNumVertices);
        printf("\t%d mFaces at %p\n",pMesh->mNumFaces,(void*)pMesh->mFaces); 
        for (int i=0;i<pMesh->mNumFaces;i++){
            struct aiFace face=pMesh->mFaces[i];
            printf("\t\t[%d]( ",i);
            for(int j=0;j<face.mNumIndices;j++){
                printf("%d ",face.mIndices[j]);
            }
            printf(")\n");
        }
        printf("\n");

        printf("\tmNumUVComponents: ");
        m4_assimp_print_aiMeshNumUVComponents(pMesh->mNumUVComponents);
        printf("\tmMaterialIndex: '%d'\n",pMesh->mMaterialIndex);
        printf("\tprimitive types:");
        m4_assimp_print_enum_aiPrimitiveType(pMesh->mPrimitiveTypes);
        printf("\t %d mBones\n",pMesh->mNumBones);
    }

    printf("mNumMaterials: %d\n",scene->mNumMaterials);
    for(int i=0;i<scene->mNumMaterials;i++){
        struct aiMaterial *pMaterial = scene->mMaterials[i];
        printf("mMaterials[%d]: ",i);
        m4_assimp_print_aiMaterial(pMaterial);
    }

    printf("mNumTextures: %d\n",scene->mNumTextures);
    printf("mNumSkeletons: %d\n",scene->mNumSkeletons);
    printf("mNumAnimations: %d\n",scene->mNumAnimations);
    printf("mNumLights: %d\n",scene->mNumLights);
    printf("mNumCameras: %d\n",scene->mNumCameras);
}    
    

bool m4_assimp_importScene(const char *pFile)
{
    // Start the import on the given file with some example postprocessing
    // Usually - if speed is not the most important aspect for you - you'll t
    // probably to request more postprocessing than we do in this example.
    const struct aiScene *scene = aiImportFile(pFile,
                                            aiProcess_CalcTangentSpace |
                                            aiProcess_Triangulate |
                                            aiProcess_JoinIdenticalVertices |
                                            aiProcess_SortByPType);
    // If the import failed, report it
    if (NULL == scene)
    {
        DoTheErrorLogging(aiGetErrorString());
        return false;
    }

    // Now we can access the file's contents

    m4_assimp_print_scene_data( scene, pFile);

    // We're done. Release all resources associated with this import
    aiReleaseImport(scene);
    return true;
}

int main()
{
    printf("%s", msg);
    char *absolutePath = NULL;
    absolutePath = _fullpath(NULL, MODEL2, 0);
    bool file_exists = file_exists_windows(absolutePath);
 
    //printf("model: %s, exists:%d\n", absolutePath, file_exists);

    if (file_exists)
    {
        m4_assimp_importScene(MODEL2);
    }else{
        printf("model: %s, does not exist\n", absolutePath);
    }
    return (0);
}
