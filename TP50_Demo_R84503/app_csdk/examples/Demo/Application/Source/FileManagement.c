#include "FileManagement.h"
//=======================================================================================================================================
static const int32_t fileManagement_getHandle(FileManagement* __this__) {
    if (!__this__) {
        return -1;
    }
    return __this__->handle;
}  //=======================================================================================================================================
static void fileManagement_setName(FileManagement* __this__, const int8_t* const name) {
    if (!__this__) {
        return;
    }
    if (!string_hasContent(name)) {
        return;
    }
    memset(__this__->name, 0, sizeof(__this__->name));
    size_t nameLength = strlen(name);
    size_t lengthCanBeCopied = 0;

    if (nameLength <= sizeof(__this__->name) - 1) {
        lengthCanBeCopied = nameLength;
    } else {
        lengthCanBeCopied = sizeof(__this__->name) - 1;
    }
    strncpy(__this__->name, name, lengthCanBeCopied);
}  //=======================================================================================================================================
static const int8_t* const fileManagement_getName(FileManagement* __this__) {
    if (!__this__) {
        return NULL;
    }
    return __this__->name;
}  //=======================================================================================================================================
// static FileManagement* const fileManagement_fileManagement(const int8_t* const fileName, bool creatingModeStatus) {
//     if (!string_hasContent(fileName)) {
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
//         return (FileManagement* const)NULL;
//     }
//
//     FileManagement* fileManagement = (FileManagement*)Lib_malloc(sizeof(FileManagement));
//     if (!fileManagement) {
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
//         return (FileManagement* const)NULL;
//     }
//     memset(fileManagement, 0, sizeof(FileManagement));
//
//     int32_t mode = 0;
//     switch (creatingModeStatus) {
//         case true:
//             mode = FILE_OPENING_MODE_READ_AND_WRITE | FILE_OPENING_MODE_CREATE_IF_IT_DOES_NOT_EXIST | FILE_OPENING_MODE_APPEND;
//             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "mode: %d", mode);
//             break;
//         case false:
//             mode = FILE_OPENING_MODE_READ_AND_WRITE;
//             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "mode: %d", mode);
//             break;
//     }
//     fileManagement_setName(fileManagement, fileName);
//     int32_t handle = Lib_FileOpen(fileName, mode);
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "handle :%d", handle);
//     if (handle < 0) {
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
//         Lib_free(fileManagement);
//         return NULL;
//     }
//     fileManagement->handle = handle;
//     return (FileManagement* const)fileManagement;
// }

static FileManagement* const fileManagement_fileManagement(const int8_t* const fileName, int32_t mode) {
    if (!string_hasContent(fileName)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
        return (FileManagement* const)NULL;
    }

    FileManagement* fileManagement = (FileManagement*)Lib_malloc(sizeof(FileManagement));
    if (!fileManagement) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
        return (FileManagement* const)NULL;
    }
    memset(fileManagement, 0, sizeof(FileManagement));
    fileManagement_setName(fileManagement, fileName);
    int32_t handle = Lib_FileOpen(fileName, mode);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "handle :%d", handle);
    if (handle < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
        Lib_free(fileManagement);
        return NULL;
    }
    fileManagement->handle = handle;
    return (FileManagement* const)fileManagement;
}

//=======================================================================================================================================
bool fileManagement_isValid(const FileManagement* const __this__) {
    return __this__ && (fileManagement_getHandle(__this__) >= 0) && string_hasContent(fileManagement_getName(__this__));
}
// //=======================================================================================================================================
// FileManagement* fileManagement_create(const int8_t* const fileName) {
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
//     return fileManagement_fileManagement(fileName, true);
// }
// //=======================================================================================================================================
// FileManagement* fileManagement_open(const int8_t* const fileName) {
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
//     return fileManagement_fileManagement(fileName, false);
// }
// //=======================================================================================================================================
// FileManagement* fileManagement_openOtherwiseCreate(const int8_t* const fileName) {
//     FileManagement* fileManagement = fileManagement_open(fileName);
//     if (!fileManagement) {
//         fileManagement = fileManagement_create(fileName);
//     }
//     return fileManagement;
// }

//=======================================================================================================================================
FileManagement* fileManagement_create(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, FILE_OPENING_MODE_READ_AND_WRITE | FILE_OPENING_MODE_CREATE_IF_IT_DOES_NOT_EXIST);
}
//=======================================================================================================================================
FileManagement* fileManagement_open(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, FILE_OPENING_MODE_READ_AND_WRITE);
}
//=======================================================================================================================================
FileManagement* fileManagement_openOtherwiseCreate(const int8_t* const fileName) {
    FileManagement* fileManagement = fileManagement_open(fileName);
    if (!fileManagement) {
        fileManagement = fileManagement_create(fileName);
    }
    return fileManagement;
}
//=======================================================================================================================================
FileManagement* fileManagement_openForAppending(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, FILE_OPENING_MODE_READ_AND_WRITE | FILE_OPENING_MODE_CREATE_IF_IT_DOES_NOT_EXIST | FILE_OPENING_MODE_APPEND);
}

//=======================================================================================================================================
bool fileManagement_close(FileManagement* const __this__) {
    bool result = false;
    if (fileManagement_isValid(__this__)) {
        if (Lib_FileClose(__this__->handle) == 0) {
            Lib_free(__this__);
            result = true;
        }
    }
    return result;
}
//=======================================================================================================================================
bool fileManagement_deleteByFileName(const int8_t* const fileName) {
    bool result = false;
    if (string_hasContent(fileName)) {
        result = (Lib_FileRemove(fileName) == 0);
    }
    return result;
}
//=======================================================================================================================================
bool fileManagement_delete(FileManagement* __this__) {
    bool result = false;
    if (fileManagement_isValid(__this__)) {
        int8_t fileName[FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH + 1] = {0};
        strcpy(fileName, fileManagement_getName(__this__));
        if (fileManagement_close(__this__)) {
            result = fileManagement_deleteByFileName(fileName);
        }
    }
    return result;
}
//=======================================================================================================================================
int32_t fileManagement_read(FileManagement* const __this__, void* outputObject, size_t outputObjectLength) {
    if (!fileManagement_isValid(__this__) || !outputObject || (((int64_t)outputObjectLength) <= 0)) {
        return -1;
    }
    int32_t outputObjectLengthRead = Lib_FileRead(fileManagement_getHandle(__this__), (uint8_t*)outputObject, (unsigned long)outputObjectLength);
    return outputObjectLengthRead;
}
//=======================================================================================================================================
bool fileManagement_readByFileName(const char* const fileName, void* outputObject, size_t outputObjectLength) {
    bool resultOfReading = false;
    FileManagement* fileManagement = NULL;
    if (fileManagement = fileManagement_open(fileName)) {
        resultOfReading = (fileManagement_read(fileManagement, outputObject, outputObjectLength) == outputObjectLength);
        fileManagement_close(fileManagement);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfReading: %s", string_boolalpha(resultOfReading));
    return resultOfReading;
}
//=======================================================================================================================================
int32_t fileManagement_write(FileManagement* const __this__, void* inputObject, size_t inputObjectLength) {
    if (!fileManagement_isValid(__this__) || !inputObject || (((int64_t)inputObjectLength) <= 0)) {
        return -1;
    }
    int32_t inputObjectLengthWritten = Lib_FileWrite(fileManagement_getHandle(__this__), (int8_t*)inputObject, (unsigned long)inputObjectLength);
    return inputObjectLengthWritten;
}
//=======================================================================================================================================
bool fileManagement_writeByFileName(const int8_t* const fileName, void* inputObject, size_t inputObjectLength) {
    bool resultOfWriting = false;
    FileManagement* fileManagement = NULL;
    if (!(fileManagement = fileManagement_open(fileName))) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "%s did not open and it must be created", fileName);
        if (!(fileManagement = fileManagement_create(fileName))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "%s did not create", fileName);
        }
    }
    if (fileManagement) {
        resultOfWriting = (fileManagement_write(fileManagement, inputObject, inputObjectLength) == inputObjectLength);
        fileManagement_close(fileManagement);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfWriting: %s", string_boolalpha(resultOfWriting));
    return resultOfWriting;
}
//=======================================================================================================================================
int32_t fileManagement_seek(FileManagement* const __this__, int32_t offset, FileSeek fromWhere) {
    uint8_t seekWhere;
    switch (fromWhere) {
        case FILE_SEEK_FROM_START:
            seekWhere = SEEK_SET;
            break;
        case FILE_SEEK_FROM_END:
            seekWhere = SEEK_END;
            break;
        default:
            seekWhere = SEEK_CUR;
            break;
    }
    int32_t seekResult = Lib_FileSeek(fileManagement_getHandle(__this__), (int32_t)offset, (uint8_t)seekWhere);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "seekResult: %d", seekResult);
    return seekResult;
}

bool fileManagement_isSeeked(FileManagement* const __this__, int32_t offset, FileSeek fromWhere) {
    return (fileManagement_seek(__this__, offset, fromWhere) >= 0);
}
int32_t fileManagement_getOffset(DirectionOfMoveInFile directionOfMoveInFile, int32_t numberOfBytes) {
    int32_t offset = 0;
    switch (directionOfMoveInFile) {
        case DIRECTION_OF_MOVE_IN_FILE_BACKWARD:
            offset = DIRECTION_OF_MOVE_IN_FILE_BACKWARD * numberOfBytes;
            break;
        case DIRECTION_OF_MOVE_IN_FILE_STOP:
            offset = DIRECTION_OF_MOVE_IN_FILE_STOP * numberOfBytes;
            break;
        case DIRECTION_OF_MOVE_IN_FILE_FORWARD:
            offset = DIRECTION_OF_MOVE_IN_FILE_FORWARD * numberOfBytes;
            break;
    }
    return offset;
}
//=======================================================================================================================================
const int64_t fileManagement_getSizeByFileName(const int8_t* const fileName) {
    int64_t result = (int64_t)Lib_FileSize(fileName);
    return (result < 0) ? 0 : result;
}
//=======================================================================================================================================
const int64_t fileManagement_getSize(FileManagement* const __this__) {
    return fileManagement_isValid(__this__) ? fileManagement_getSizeByFileName(fileManagement_getName(__this__)) : 0;
}
//=======================================================================================================================================
size_t fileManagement_getCountOfObjectByFileName(const int8_t* const fileName, size_t sizeOfObject) {
    return (size_t)(fileManagement_getSizeByFileName(fileName) / sizeOfObject);
}
//=======================================================================================================================================
size_t fileManagement_getCountOfObject(FileManagement* const __this__, size_t sizeOfObject) {
    return (size_t)(fileManagement_getSize(__this__) / sizeOfObject);
}
//=======================================================================================================================================

// int fileManagement_renameFileByName(int8_t* oldName, int8_t* newName) {
// 	FileManagement* pFile;
// 	FileManagement* pTempFile;
// 	unsigned char* pFileData = NULL;
// 	unsigned short wLen;
// 	unsigned long dwSegment = 512;
// 	unsigned long dwFileLen = fileManagement_getSizeByFileName(oldName);
// 	unsigned long i = 0;
//
// 	dwSegment = dwFileLen;
// 	if (!dwFileLen)
// 		return -1;
//
// 	pFileData = (unsigned char*)malloc(dwSegment);
// 	pTempFile = fileManagement_create(newName);
// 	if (!pTempFile)
// 	{
// 		fileManagement_close(pTempFile);
// 		return -1;
// 	}
//
// 	pFile = fileManagement_open(oldName);
// 	wLen = (unsigned short) dwSegment;
// 	while (i < dwFileLen) {
// 		fileManagement_seek(pFile, i, FILE_SEEK_FROM_START);
// 		fileManagement_read(pFile, pFileData, wLen);
// 		fileManagement_write(pTempFile, pFileData, wLen);
//
// 		i += wLen;
// 	}
//
// 	free(pFileData);
// 	fileManagement_close(pFile);
// 	fileManagement_close(pTempFile);
// 	fileManagement_deleteByFileName(oldName);
// 	oldName = NULL;
//
// 	return 0;
// }
//

//=======================================================================================================================================
bool fileManagement_isExistByFileName(const int8_t* const fileName) {
    if (string_hasContent(fileName)) {
        int32_t fileHandle = Lib_FileOpen(fileName, O_RDWR);
        if (fileHandle == -8009) {
            return true;
        }
        if (fileHandle >= 0 || fileHandle == -8001) {
            Lib_FileClose(fileHandle);
            return true;
        }
    }
    return false;
}
bool fileManagement_isExist(const FileManagement* const __this__) {
    return fileManagement_isValid(__this__) ? fileManagement_isExistByFileName(fileManagement_getName(__this__)) : false;
}
//=======================================================================================================================================
bool fileManagement_isOpenedFile(FileManagement* __this__) {
    return (fileManagement_isValid(__this__)) ? (fileManagement_getHandle(__this__) >= 0) : false;
}
//=======================================================================================================================================
TODO(must be tested correctly)
int32_t fileManagement_addObjectAtTheEndOfFileByName(uint8_t* fileName, void* inputObject, size_t inputObjectLength) {
    int32_t writtenBytes = 0;
    FileManagement* fileManagement = (FileManagement*)NULL;
    // fileManagement = fileManagement_open((char*)fileName);
    // if (!fileManagement) {
    //     fileManagement = fileManagement_create((char*)fileName);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "file was not opened, but it was created and after that was opened");
    // } else {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "file was opened");
    // }
    fileManagement = fileManagement_openForAppending((char*)fileName);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "file name: %s", fileManagement_getName(fileManagement));
    if (!fileManagement) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "file was not opened");
        return writtenBytes;
    }
    // int64_t fileSize = fileManagement_getSize(fileManagement);
    int64_t fileSize = fileManagement_getSizeByFileName(fileManagement->name);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "before writting, fileSize: %lld", fileSize);
    if (fileManagement) {
        // if (fileManagement_isSeeked(fileManagement, 0, /*FILE_SEEK_FROM_END*/LFS_SEEK_SET)) {
        if (Lib_FileSeek(fileManagement->handle, 0, LFS_SEEK_SET) == 0) {
            writtenBytes = fileManagement_write(fileManagement, inputObject, inputObjectLength);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "object was written, writtenBytes: %d", writtenBytes);
            // fileSize = fileManagement_getSize(fileManagement);
            fileSize = Lib_FileSize(fileManagement->name);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "after writting, fileSize: %lld", fileSize);
        }
    }
    fileManagement_close(fileManagement);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "writtenBytes: %d", writtenBytes);
    return writtenBytes;
}
int32_t fileManagement_addObjectAtTheEndOfFileByName_1(uint8_t* fileName, void* inputObject, size_t inputObjectLength) {
    int32_t writtenBytes = 0;
    if (string_isEmpty(fileName)) {
        return writtenBytes;
    }
    int32_t fileHandle = Lib_FileOpen(fileName, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "fileHandle: %d", fileHandle);
    if (fileHandle < 0) {
        return writtenBytes;
    }
    int64_t fileSize = Lib_FileSize(fileName);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "before writting, fileSize: %lld", fileSize);

    if (fileHandle >= 0) {
        int32_t ret = Lib_FileSeek(fileHandle, 0, LFS_SEEK_SET);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "ret: %d", ret);
        if (ret < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
            return writtenBytes;
        }

        writtenBytes = Lib_FileWrite(fileHandle, inputObject, inputObjectLength);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "object was written, writtenBytes: %d", writtenBytes);
        fileSize = Lib_FileSize(fileName);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "after writting, fileSize: %lld", fileSize);
    }
    Lib_FileClose(fileHandle);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "writtenBytes: %d", writtenBytes);
    return writtenBytes;
}
//=======================================================================================================================================
TODOVAR(write it for write function)
bool fileManagement_readTo(FileManagement* __this__, void* outputObject, size_t outputObjectLength, bool fowardStatus) {
    bool result = false;
    DirectionOfMoveInFile directionOfMoveInFile = fowardStatus ? DIRECTION_OF_MOVE_IN_FILE_FORWARD : DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
    if (fileManagement_isValid(__this__) && outputObject && (outputObjectLength > 0)) {
        if (fileManagement_isSeeked(__this__, fileManagement_getOffset(directionOfMoveInFile, outputObjectLength), FILE_SEEK_FROM_CURRENT)) {
            if (fileManagement_read(__this__, outputObject, outputObjectLength) == outputObjectLength) {
                result = true;
            }
        }
    }

    return result;
}
bool fileManagement_readToBackward(FileManagement* __this__, void* outputObject, size_t outputObjectLength) {
    // bool result = false;
    // if (fileManagement_isValid(__this__) && outputObject && (outputObjectLength > 0)) {
    //     if (fileManagement_isSeeked(__this__, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, outputObjectLength), FILE_SEEK_FROM_CURRENT)) {
    //         if (fileManagement_read(__this__, outputObject, outputObjectLength) == outputObjectLength) {
    //             result = true;
    //         }
    //     }
    // }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "result: %s", string_boolalpha(result));
    // return result;
    return fileManagement_readTo(__this__, outputObject, outputObjectLength, false);
}
bool fileManagement_readToForward(FileManagement* __this__, void* outputObject, size_t outputObjectLength) {
    return fileManagement_readTo(__this__, outputObject, outputObjectLength, true);
}
//=======================================================================================================================================