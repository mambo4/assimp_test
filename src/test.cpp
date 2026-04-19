//

//platform 
#include <windows.h>
//std
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h> 

//assimp
#include <assimp/cimport.h>        // Plain-C interface
#include <assimp/scene.h>          // Output data structure
#include <assimp/postprocess.h>    // Post processing flags

#define MESH_FILE ""
#define MSG "\n\n==============  ASSIMP DEMO ===============\n\n"
#define MODEL "../assets/mesh/colored_cube.obj"
#define BOOL_TO_STRING(b) ((b) ? "true" : "false")

const char* msg=MSG;

bool file_exists_windows(const char* filename) {
    if (filename == NULL) {
        printf("file_exists_windows: filename is NULL\n");
        return false;
    }

    DWORD attributes = GetFileAttributesA(filename);

    if (attributes == INVALID_FILE_ATTRIBUTES) {
        DWORD err = GetLastError();
        LPSTR msgBuf = NULL;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                       NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&msgBuf, 0, NULL);
        printf("GetFileAttributesA('%s') returned INVALID_FILE_ATTRIBUTES, GetLastError=%lu. %s\n",
               filename, (unsigned long)err, msgBuf ? msgBuf : "(no message)");
        if (msgBuf) LocalFree(msgBuf);
        return false;
    }

    if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
        printf("file_exists_windows: path '%s' is a directory\n", filename);
        return false;
    }

    return true;
}

void DoTheErrorLogging(const char* errorMessage){
    printf(errorMessage);
}

void DoTheSceneProcessing(const aiScene* scene){
    printf("scene name: %\n",scene->mName.C_Str());
    printf("root node: %s\n",scene->mRootNode->mName.C_Str());
}

bool m4_assimp_importScene( const char* pFile) {
  // Start the import on the given file with some example postprocessing
  // Usually - if speed is not the most important aspect for you - you'll t
  // probably to request more postprocessing than we do in this example.
  const struct aiScene* scene = aiImportFile( pFile,
    aiProcess_CalcTangentSpace       |
    aiProcess_Triangulate            |
    aiProcess_JoinIdenticalVertices  |
    aiProcess_SortByPType);

  // If the import failed, report it
  if( NULL == scene) {
    DoTheErrorLogging( aiGetErrorString());
    return false;
  }

  // Now we can access the file's contents
  DoTheSceneProcessing( scene);

  //We're done. Release all resources associated with this import
  aiReleaseImport( scene);
  return true;
}


int main(){
    printf("%s",msg);
    char *absolutePath = NULL;
    absolutePath = _fullpath(NULL, MODEL, 0);
    bool file_exists= file_exists_windows(absolutePath);

    printf("model: %s, exists:%d\n",absolutePath,file_exists);
    if (file_exists){
        m4_assimp_importScene(MODEL);
    }
    return(0);
}
