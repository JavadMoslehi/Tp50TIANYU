#include "FileManagement.h"

static const int32_t fileManagement_getHandle(FileManagement* thisFileManagement) {
    if (!thisFileManagement) {
        return -1;
    }
    return thisFileManagement->handle;
}
static void fileManagement_setName(FileManagement* thisFileManagement, const int8_t* const name) {
    if (!thisFileManagement) {
        return;
    }
    if (!string_hasContent(name)) {
        return;
    }
    memset(thisFileManagement->name, 0, sizeof(thisFileManagement->name));
    size_t nameLength = strlen(name);
    size_t lengthCanBeCopied = 0;

    if (nameLength <= sizeof(thisFileManagement->name) - 1) {
        lengthCanBeCopied = nameLength;
    } else {
        lengthCanBeCopied = sizeof(thisFileManagement->name) - 1;
    }
    strncpy(thisFileManagement->name, name, lengthCanBeCopied);
}
static const int8_t* const fileManagement_getName(FileManagement* thisFileManagement) {
    if (!thisFileManagement) {
        return NULL;
    }
    return thisFileManagement->name;
}
static FileManagement* const fileManagement_fileManagement(const int8_t* const fileName, bool creatingModeStatus) {
    if (!string_hasContent(fileName)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
        return (FileManagement* const)NULL;
    }
    //=============================================================================================================================================================
    FileManagement* fileManagement = (FileManagement*)Lib_malloc(sizeof(FileManagement));
    if (!fileManagement) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
        return (FileManagement* const)NULL;
    }
    memset(fileManagement, 0, sizeof(FileManagement));
    //=============================================================================================================================================================
    int32_t mode = 0;
    switch (creatingModeStatus) {
        case true:
            mode = FILE_OPENING_MODE_READ_AND_WRITE | FILE_OPENING_MODE_CREATE_IF_IT_DOES_NOT_EXIST | FILE_OPENING_MODE_APPEND;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "mode: %d", mode);
            break;
        case false:
            mode = FILE_OPENING_MODE_READ_AND_WRITE;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "mode: %d", mode);
            break;
    }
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
//---------------------------------------------------------------------------------------------------------------------------------
FileManagement* fileManagement_createFile(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, true);
}
FileManagement* fileManagement_openFile(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, false);
}
FileManagement* fileManagement_openOtherwiseCreate(const int8_t* const fileName) {
    FileManagement* fileManagement = fileManagement_openFile(fileName);
    if (!fileManagement) {
        fileManagement = fileManagement_createFile(fileName);
    }
    return fileManagement;
}
bool fileManagement_closeFile(FileManagement* const thisFileManagement) {
    if (thisFileManagement) {
        if (Lib_FileClose(thisFileManagement->handle) == 0) {
            Lib_free(thisFileManagement);
            return true;
        }
    }
    return false;
}
bool fileManagement_deleteFileByName(const int8_t* const fileName) {
    if (string_hasContent(fileName)) {
        return (Lib_FileRemove(fileName) == 0);
    }
    return false;
}
bool fileManagement_deleteFile(FileManagement* thisFileManagement) {
    if (thisFileManagement) {
        int8_t fileName[FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH + 1] = {0};
        strcpy(fileName, fileManagement_getName(thisFileManagement));
        if (fileManagement_closeFile(thisFileManagement)) {
            return fileManagement_deleteFileByName(fileName);
        }
    }
    return false;
}
int32_t fileManagement_readObjectFromFile(FileManagement* const thisFileManagement, void* outputObject, size_t outputObjectLength) {
    if (!thisFileManagement) {
        return -1;
    }
    if (!fileManagement_getHandle(thisFileManagement)) {
        return -2;
    }
    if (!string_hasContent(fileManagement_getName(thisFileManagement))) {
        return -3;
    }
    if (!outputObject) {
        return -4;
    }
    if (((int64_t)outputObjectLength) <= 0) {
        return -5;
    }
    int32_t outputObjectLengthRead = Lib_FileRead(fileManagement_getHandle(thisFileManagement), (uint8_t*)outputObject, (unsigned long)outputObjectLength);
    return outputObjectLengthRead;
}
bool fileManagement_readObjectFromFileByName(const char* const fileName, void* outputObject, size_t outputObjectLength) {
    // FileManagement* fileManagement = fileManagement_openOtherwiseCreate(fileName);
    // if (fileManagement) {
    //     int32_t outputObjectLengthRead = fileManagement_readObjectFromFile(fileManagement, inputObject, outputObjectLength);
    //     fileManagement_closeFile(fileManagement);
    //     return outputObjectLengthRead;
    // }
    // return -1;
    FileManagement* fileManagement = NULL;
    bool resultOfReading = false;
    if (fileManagement = fileManagement_openFile(fileName)) {
        if (fileManagement_readObjectFromFile(fileManagement, outputObject, outputObjectLength) == outputObjectLength) {
            resultOfReading = true;
        }
        fileManagement_closeFile(fileManagement);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfReading: %s", string_boolalpha(resultOfReading));
    return resultOfReading;
}

// bool fileManagement_readCurrentObjectFromFileByName(FileManagement* const __this__, void* outputObject, size_t outputObjectLength) {
//     bool resultOfReading = false;
//     if (__this__) {
//         fileManagement_isSeekInFile
//         if (fileManagement_seekInFile(__this__,fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, outputObjectLength), FILE_SEEK_FROM_CURRENT)) {
//             if (fileManagement_readObjectFromFile(fileManagement, outputObject, outputObjectLength) == outputObjectLength) {
//                 resultOfReading = true;
//             }
//             fileManagement_closeFile(fileManagement);
//         }
//     }
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfReading: %s", string_boolalpha(resultOfReading));
//     return resultOfReading;
// }

int32_t fileManagement_writeObjectIntoFile(FileManagement* const thisFileManagement, void* inputObject, size_t inputObjectLength) {
    if (!thisFileManagement) {
        return -1;
    }
    if (!fileManagement_getHandle(thisFileManagement)) {
        return -2;
    }
    if (!string_hasContent(fileManagement_getName(thisFileManagement))) {
        return -3;
    }
    if (!inputObject) {
        return -4;
    }
    if (((int64_t)inputObjectLength) <= 0) {
        return -5;
    }
    int32_t inputObjectLengthWritten = Lib_FileWrite(fileManagement_getHandle(thisFileManagement), (int8_t*)inputObject, (unsigned long)inputObjectLength);
    return inputObjectLengthWritten;
}
bool fileManagement_writeObjectIntoFileByName(const int8_t* const fileName, void* inputObject, size_t inputObjectLength) {
    // bool resultOfSaving = false;
    // FileManagement* fileManagement = fileManagement_openOtherwiseCreate(fileName);
    // if (fileManagement!=NULL) {
    //     int32_t inputObjectLengthWritten = fileManagement_writeObjectIntoFile(fileManagement, inputObject, inputObjectLength);
    //     fileManagement_closeFile(fileManagement);
    //     resultOfSaving = (inputObjectLengthWritten == inputObjectLength);
    // }
    // return resultOfSaving;

    //=====================================================================================================
    bool resultOfWriting = false;
    FileManagement* fileManagement = NULL;
    if (!(fileManagement = fileManagement_openFile(fileName))) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "%s did not open and it must be created", fileName);
        if (!(fileManagement = fileManagement_createFile(fileName))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "%s did not create", fileName);
        }
    }
    if (fileManagement) {
        if (fileManagement_writeObjectIntoFile(fileManagement, inputObject, inputObjectLength) == inputObjectLength) {
            resultOfWriting = true;
        }
        fileManagement_closeFile(fileManagement);
    }
    //=====================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfWriting: %s", string_boolalpha(resultOfWriting));
    return resultOfWriting;
    //=====================================================================================================
}
int32_t fileManagement_seekInFile(FileManagement* const thisFileManagement, int32_t offset, FileSeek fromWhere) {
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
    return Lib_FileSeek(fileManagement_getHandle(thisFileManagement), (int32_t)offset, (uint8_t)seekWhere);
}
bool fileManagement_isSeekInFile(FileManagement* const thisFileManagement, int32_t offset, FileSeek fromWhere) {
    return (fileManagement_seekInFile(thisFileManagement, offset, fromWhere) == 0);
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
const int32_t fileManagement_getFileSizeByName(const int8_t* const fileName) {
    int32_t result = (int32_t)Lib_FileSize(fileName);
    return (result < 0) ? 0 : result;
}
const int32_t fileManagement_getFileSize(FileManagement* const thisFileManagement) {
    return fileManagement_getFileSizeByName(fileManagement_getName(thisFileManagement));
}
size_t fileManagement_getObjectCountByName(const int8_t* const fileName, size_t sizeOfObject) {
    return (size_t)(fileManagement_getFileSizeByName(fileName) / sizeOfObject);
}
size_t fileManagement_getObjectCount(FileManagement* const thisFileManagement, size_t sizeOfObject) {
    return (size_t)(fileManagement_getFileSize(thisFileManagement) / sizeOfObject);
}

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

bool fileManagement_isExistFileByName(const int8_t* const fileName) {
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
bool fileManagement_isExistFile(const FileManagement* const thisFileManagement) {
    return (thisFileManagement == NULL) ? (false) : (fileManagement_isExistFileByName(fileManagement_getName(thisFileManagement)));
}
//=======================================================================================================================================
bool fileManagement_isOpenedFile(FileManagement* thisFileManagement) {
    return (thisFileManagement == NULL) ? (false) : (fileManagement_getHandle(thisFileManagement) >= 0);
}
//=======================================================================================================================================

//===========================================================================================
TODO(must be tested correctly)
int32_t fileManagement_addObjectAtTheEndOfFileByName(uint8_t* fileName, void* inputObject, size_t inputObjectLength) {
    FileManagement* fileManagement = (FileManagement*)NULL;
    fileManagement = fileManagement_openFile((char*)fileName);
    if (!fileManagement) {
        fileManagement = fileManagement_createFile((char*)fileName);
    }
    int32_t writtenBytes = 0;
    if (fileManagement) {
        fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
        writtenBytes = fileManagement_writeObjectIntoFile(fileManagement, inputObject, inputObjectLength);
    }
    fileManagement_closeFile(fileManagement);
    return writtenBytes;
}
//===========================================================================================