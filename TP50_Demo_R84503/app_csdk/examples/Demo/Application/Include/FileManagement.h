#ifndef FILEMANAGEMENT_H
#define FILEMANAGEMENT_H

#include <LibFile.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "Debug.h"
#include "LibString.h"

#define FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH 230

typedef enum {
    DIRECTION_OF_MOVE_IN_FILE_BACKWARD = -1,
    DIRECTION_OF_MOVE_IN_FILE_STOP = 0,
    DIRECTION_OF_MOVE_IN_FILE_FORWARD = +1,
} DirectionOfMoveInFile;

typedef enum {
    FILE_SEEK_FROM_START = LFS_SEEK_SET,    // Seek relative to an absolute position
    FILE_SEEK_FROM_CURRENT = LFS_SEEK_CUR,  // Seek relative to the current file position
    FILE_SEEK_FROM_END = LFS_SEEK_END,      // Seek relative to the end of the file
} FileSeek;

typedef struct {
    uint8_t name[FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH + 1];
    int32_t handle;
} FileManagement;

typedef enum {
    FILE_OPENING_MODE_READ_ONLY = LFS_O_RDONLY,
    FILE_OPENING_MODE_WRITE_ONLY = LFS_O_WRONLY,
    FILE_OPENING_MODE_READ_AND_WRITE = LFS_O_RDWR,
    FILE_OPENING_MODE_CREATE_IF_IT_DOES_NOT_EXIST = LFS_O_CREAT,
    FILE_OPENING_MODE_FAIL_IF_FILE_ALREADY_EXIST = LFS_O_EXCL,
    FILE_OPENING_MODE_TRUNCATE_THE_EXISTING_FILE_TO_ZERO_SIZE = LFS_O_TRUNC,
    FILE_OPENING_MODE_APPEND = LFS_O_APPEND,
} FileOpenningMode;

//---------------------------------------------------------------------------------------------------------------------------------
FileManagement* fileManagement_createFile(const int8_t* const fileName);
FileManagement* fileManagement_openFile(const int8_t* const fileName);
FileManagement* fileManagement_openOtherwiseCreate(const int8_t* const fileName);
bool fileManagement_closeFile(FileManagement* const thisFileManagement);
bool fileManagement_deleteFileByName(const int8_t* const fileName);
bool fileManagement_deleteFile(FileManagement* thisFileManagement);
int32_t fileManagement_readObjectFromFile(FileManagement* const thisFileManagement, void* outputObject, size_t outputObjectLength);
bool fileManagement_readObjectFromFileByName(const char* const fileName, void* outputObject, size_t outputObjectLength);
int32_t fileManagement_writeObjectIntoFile(FileManagement* const thisFileManagement, void* inputObject, size_t inputObjectLength);
bool fileManagement_writeObjectIntoFileByName(const int8_t* const fileName, void* inputObject, size_t inputObjectLength) ;
int32_t fileManagement_seekInFile(FileManagement* const thisFileManagement, int32_t offset, FileSeek fromWhere);
bool fileManagement_isSeekInFile(FileManagement* const thisFileManagement, int32_t offset, FileSeek fromWhere);
int32_t fileManagement_getOffset(DirectionOfMoveInFile directionOfMoveInFile, int32_t numberOfBytes);
const int32_t fileManagement_getFileSizeByName(const int8_t* const fileName);
const int32_t fileManagement_getFileSize(FileManagement* const thisFileManagement);
size_t fileManagement_getObjectCountByName(const int8_t* const fileName, size_t sizeOfObject);
size_t fileManagement_getObjectCount(FileManagement* const thisFileManagement, size_t sizeOfObject);

// int fileManagement_renameFileByName(int8_t* oldName, int8_t* newName) {
// 	FileManagement* pFile;
// 	FileManagement* pTempFile;
// 	unsigned char* pFileData = NULL;
// 	unsigned short wLen;
// 	unsigned long dwSegment = 512;
// 	unsigned long dwFileLen = fileManagement_getFileSizeByName(oldName);
// 	unsigned long i = 0;
//
// 	dwSegment = dwFileLen;
// 	if (!dwFileLen)
// 		return -1;
//
// 	pFileData = (unsigned char*)malloc(dwSegment);
// 	pTempFile = fileManagement_createFile(newName);
// 	if (!pTempFile)
// 	{
// 		fileManagement_closeFile(pTempFile);
// 		return -1;
// 	}
//
// 	pFile = fileManagement_openFile(oldName);
// 	wLen = (unsigned short) dwSegment;
// 	while (i < dwFileLen) {
// 		fileManagement_seekInFile(pFile, i, FILE_SEEK_FROM_START);
// 		fileManagement_readObjectFromFile(pFile, pFileData, wLen);
// 		fileManagement_writeObjectIntoFile(pTempFile, pFileData, wLen);
//
// 		i += wLen;
// 	}
//
// 	free(pFileData);
// 	fileManagement_closeFile(pFile);
// 	fileManagement_closeFile(pTempFile);
// 	fileManagement_deleteFileByName(oldName);
// 	oldName = NULL;
//
// 	return 0;
// }
//

bool fileManagement_isExistFileByName(const int8_t* const fileName);
bool fileManagement_isExistFile(const FileManagement* const thisFileManagement);
//=======================================================================================================================================
bool fileManagement_isOpenedFile(FileManagement* thisFileManagement);
//=======================================================================================================================================
int32_t fileManagement_addObjectAtTheEndOfFileByName(uint8_t*fileName, void* inputObject, size_t inputObjectLength) ;
//=======================================================================================================================================


#endif