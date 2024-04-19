#ifndef __LIB_FILE_H__
#define __LIB_FILE_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"



enum lfs_open_flags {
    // open flags
    LFS_O_RDONLY = 1,        // Open a file as read only
    LFS_O_WRONLY = 2,        // Open a file as write only
    LFS_O_RDWR   = 3,        // Open a file as read and write
    LFS_O_CREAT  = 0x0100,   // Create a file if it does not exist
    LFS_O_EXCL   = 0x0200,   // Fail if a file already exists
    LFS_O_TRUNC  = 0x0400,   // Truncate the existing file to zero size
    LFS_O_APPEND = 0x0800,   // Move to end of file on every write

    // internally used flags
    LFS_F_DIRTY   = 0x10000, // File does not match storage
    LFS_F_WRITING = 0x20000, // File has been written since last flush
    LFS_F_READING = 0x40000, // File has been read since last flush
    LFS_F_ERRED   = 0x80000, // An error occured during write
};

// File seek flags
enum lfs_whence_flags {
    LFS_SEEK_SET = 0,   // Seek relative to an absolute position
    LFS_SEEK_CUR = 1,   // Seek relative to the current file position
    LFS_SEEK_END = 2,   // Seek relative to the end of the file
};


extern int Lib_FileOpen(char *pscFileName, int ucMode);
extern int Lib_FileRead(int slFileHandle, unsigned char *pucData, unsigned long ulLen);
extern int Lib_FileWrite(int slFileHandle, unsigned char *pucData, unsigned long ulLen);
extern int Lib_FileClose(int slFileHandle);
extern int Lib_FileSeek(int slFileHandle, int slOffset, unsigned char ucFromwhere);
extern int Lib_FileSize(char  *pscFileName);
extern int Lib_FileRemove(const char  *pscFileName);
extern long Lib_FileFreeSize(void);
extern int Lib_FileMkdir(const char *pscName, unsigned char ucMode);
//extern int Lib_FileRename(const char *pscOldPath, const char *pscNewPath);
//extern int Lib_FileFtruncate(int slFileHandle, unsigned long ulLen);

#endif
