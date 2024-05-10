#ifndef FILEMANAGEMENT_H
#define FILEMANAGEMENT_H

#include <LibFile.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "Debug.h"
#include "LibString.h"
//=======================================================================================================================================
#define FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH 230
//=======================================================================================================================================
typedef enum {
    DIRECTION_OF_MOVE_IN_FILE_BACKWARD = -1,
    DIRECTION_OF_MOVE_IN_FILE_STOP = 0,
    DIRECTION_OF_MOVE_IN_FILE_FORWARD = +1,
} DirectionOfMoveInFile;
//=======================================================================================================================================
typedef enum {
    FILE_SEEK_FROM_START = LFS_SEEK_SET,    // Seek relative to an absolute position
    FILE_SEEK_FROM_CURRENT = LFS_SEEK_CUR,  // Seek relative to the current file position
    FILE_SEEK_FROM_END = LFS_SEEK_END,      // Seek relative to the end of the file
} FileSeek;
//=======================================================================================================================================
typedef enum {
    FILE_OPENING_MODE_READ_ONLY = LFS_O_RDONLY,
    FILE_OPENING_MODE_WRITE_ONLY = LFS_O_WRONLY,
    FILE_OPENING_MODE_READ_AND_WRITE = LFS_O_RDWR,
    FILE_OPENING_MODE_CREATE_IF_IT_DOES_NOT_EXIST = LFS_O_CREAT,
    FILE_OPENING_MODE_FAIL_IF_FILE_ALREADY_EXIST = LFS_O_EXCL,
    FILE_OPENING_MODE_TRUNCATE_THE_EXISTING_FILE_TO_ZERO_SIZE = LFS_O_TRUNC,
    FILE_OPENING_MODE_APPEND = LFS_O_APPEND,
} FileOpenningMode;
//=======================================================================================================================================
typedef struct {
    uint8_t name[FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH + 1];
    int32_t handle;
} FileManagement;
//=======================================================================================================================================
bool fileManagement_isValid(const FileManagement* const __this__);
//=======================================================================================================================================
FileManagement* fileManagement_create(const int8_t* const fileName);
//=======================================================================================================================================
FileManagement* fileManagement_open(const int8_t* const fileName);
//=======================================================================================================================================
FileManagement* fileManagement_openOtherwiseCreate(const int8_t* const fileName);
//=======================================================================================================================================
FileManagement* fileManagement_openForAppending(const int8_t* const fileName);
//=======================================================================================================================================
bool fileManagement_close(FileManagement* const __this__);
//=======================================================================================================================================
bool fileManagement_deleteByFileName(const int8_t* const fileName);
//=======================================================================================================================================
bool fileManagement_delete(FileManagement* __this__);
//=======================================================================================================================================
int32_t fileManagement_read(FileManagement* const __this__, void* outputObject, size_t outputObjectLength);
//=======================================================================================================================================
bool fileManagement_readByFileName(const char* const fileName, void* outputObject, size_t outputObjectLength);
//=======================================================================================================================================
int32_t fileManagement_write(FileManagement* const __this__, void* inputObject, size_t inputObjectLength);
//=======================================================================================================================================
bool fileManagement_writeByFileName(const int8_t* const fileName, void* inputObject, size_t inputObjectLength);
//=======================================================================================================================================
int32_t fileManagement_seek(FileManagement* const __this__, int32_t offset, FileSeek fromWhere);
bool fileManagement_isSeeked(FileManagement* const __this__, int32_t offset, FileSeek fromWhere);
int32_t fileManagement_getOffset(DirectionOfMoveInFile directionOfMoveInFile, int32_t numberOfBytes);
//=======================================================================================================================================
const int64_t fileManagement_getSizeByFileName(const int8_t* const fileName);
//=======================================================================================================================================
const int64_t fileManagement_getSize(FileManagement* const __this__);
//=======================================================================================================================================
size_t fileManagement_getCountOfObjectByFileName(const int8_t* const fileName, size_t sizeOfObject);
//=======================================================================================================================================
size_t fileManagement_getCountOfObject(FileManagement* const __this__, size_t sizeOfObject);
//=======================================================================================================================================
bool fileManagement_isExistByFileName(const int8_t* const fileName);
bool fileManagement_isExist(const FileManagement* const __this__);
//=======================================================================================================================================
bool fileManagement_isOpenedFile(FileManagement* __this__);
//=======================================================================================================================================
int32_t fileManagement_addObjectAtTheEndOfFileByName(uint8_t* fileName, void* inputObject, size_t inputObjectLength);
//=======================================================================================================================================
TODO(must be tested correctly)

bool fileManagement_readTo(FileManagement* __this__, void* outputObject, size_t outputObjectLength, bool fowardStatus) ;
bool fileManagement_readToBackward(FileManagement* __this__, void* outputObject, size_t outputObjectLength) ;
bool fileManagement_readToForward(FileManagement* __this__, void* outputObject, size_t outputObjectLength);
//=======================================================================================================================================

#endif