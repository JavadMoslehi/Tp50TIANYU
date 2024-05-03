#include "FileManagement.h"
//=======================================================================================================================================
static const int32_t fileManagement_getHandle(FileManagement* __this__) {
    if (!__this__) {
        return -1;
    }
    return __this__->handle;
}//=======================================================================================================================================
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
}//=======================================================================================================================================
static const int8_t* const fileManagement_getName(FileManagement* __this__) {
    if (!__this__) {
        return NULL;
    }
    return __this__->name;
}//=======================================================================================================================================
static FileManagement* const fileManagement_fileManagement(const int8_t* const fileName, bool creatingModeStatus) {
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
//=======================================================================================================================================
bool fileManagement_isValid(const FileManagement* const __this__) {
    return __this__ && (fileManagement_getHandle(__this__) >= 0) && string_hasContent(fileManagement_getName(__this__));
}
//=======================================================================================================================================
FileManagement* fileManagement_createFile(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, true);
}
//=======================================================================================================================================
FileManagement* fileManagement_openFile(const int8_t* const fileName) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "");
    return fileManagement_fileManagement(fileName, false);
}
//=======================================================================================================================================
FileManagement* fileManagement_openOtherwiseCreate(const int8_t* const fileName) {
    FileManagement* fileManagement = fileManagement_openFile(fileName);
    if (!fileManagement) {
        fileManagement = fileManagement_createFile(fileName);
    }
    return fileManagement;
}
//=======================================================================================================================================
bool fileManagement_closeFile(FileManagement* const __this__) {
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
bool fileManagement_deleteFileByName(const int8_t* const fileName) {
    bool result = false;
    if (string_hasContent(fileName)) {
        result = (Lib_FileRemove(fileName) == 0);
    }
    return result;
}
//=======================================================================================================================================
bool fileManagement_deleteFile(FileManagement* __this__) {
    bool result = false;
    if (fileManagement_isValid(__this__)) {
        int8_t fileName[FILE_MANAGEMENT_MAXIMUM_NAME_LENGTH + 1] = {0};
        strcpy(fileName, fileManagement_getName(__this__));
        if (fileManagement_closeFile(__this__)) {
            result = fileManagement_deleteFileByName(fileName);
        }
    }
    return result;
}
//=======================================================================================================================================
int32_t fileManagement_readObjectFromFile(FileManagement* const __this__, void* outputObject, size_t outputObjectLength) {
    if (!fileManagement_isValid(__this__) || !outputObject || (((int64_t)outputObjectLength) <= 0)) {
        return -1;
    }
    int32_t outputObjectLengthRead = Lib_FileRead(fileManagement_getHandle(__this__), (uint8_t*)outputObject, (unsigned long)outputObjectLength);
    return outputObjectLengthRead;
}
//=======================================================================================================================================
bool fileManagement_readObjectFromFileByName(const char* const fileName, void* outputObject, size_t outputObjectLength) {
    bool resultOfReading = false;

    FileManagement* fileManagement = NULL;
    if (fileManagement = fileManagement_openFile(fileName)) {
        if (fileManagement_readObjectFromFile(fileManagement, outputObject, outputObjectLength) == outputObjectLength) {
            resultOfReading = true;
        }
        fileManagement_closeFile(fileManagement);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfReading: %s", string_boolalpha(resultOfReading));
    return resultOfReading;
}
//=======================================================================================================================================
int32_t fileManagement_writeObjectIntoFile(FileManagement* const __this__, void* inputObject, size_t inputObjectLength) {
    if (!fileManagement_isValid(__this__) || !inputObject || (((int64_t)inputObjectLength) <= 0)) {
        return -1;
    }
    int32_t inputObjectLengthWritten = Lib_FileWrite(fileManagement_getHandle(__this__), (int8_t*)inputObject, (unsigned long)inputObjectLength);
    return inputObjectLengthWritten;
}
//=======================================================================================================================================
bool fileManagement_writeObjectIntoFileByName(const int8_t* const fileName, void* inputObject, size_t inputObjectLength) {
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
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, "resultOfWriting: %s", string_boolalpha(resultOfWriting));
    return resultOfWriting;
}
//=======================================================================================================================================
int32_t fileManagement_seekInFile(FileManagement* const __this__, int32_t offset, FileSeek fromWhere) {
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
    return Lib_FileSeek(fileManagement_getHandle(__this__), (int32_t)offset, (uint8_t)seekWhere);
}
bool fileManagement_isSeekInFile(FileManagement* const __this__, int32_t offset, FileSeek fromWhere) {
    return (fileManagement_seekInFile(__this__, offset, fromWhere) == 0);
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
const int32_t fileManagement_getFileSizeByName(const int8_t* const fileName) {
    int32_t result = (int32_t)Lib_FileSize(fileName);
    return (result < 0) ? 0 : result;
}
//=======================================================================================================================================
const int32_t fileManagement_getFileSize(FileManagement* const __this__) {
    return fileManagement_getFileSizeByName(fileManagement_getName(__this__));
}
//=======================================================================================================================================
size_t fileManagement_getObjectCountByName(const int8_t* const fileName, size_t sizeOfObject) {
    return (size_t)(fileManagement_getFileSizeByName(fileName) / sizeOfObject);
}
//=======================================================================================================================================
size_t fileManagement_getObjectCount(FileManagement* const __this__, size_t sizeOfObject) {
    return (size_t)(fileManagement_getFileSize(__this__) / sizeOfObject);
}
//=======================================================================================================================================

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

//=======================================================================================================================================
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
bool fileManagement_isExistFile(const FileManagement* const __this__) {
    return (__this__ == NULL) ? (false) : (fileManagement_isExistFileByName(fileManagement_getName(__this__)));
}
//=======================================================================================================================================
bool fileManagement_isOpenedFile(FileManagement* __this__) {
    return (fileManagement_isValid(__this__)) ? (false) : (fileManagement_getHandle(__this__) >= 0);
}
//=======================================================================================================================================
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
//=======================================================================================================================================
