#ifndef __LIB_FOTA_H__
#define __LIB_FOTA_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"


typedef enum
{
    UPGRADE_TYPE_APP,
    UPGRADE_TYPE_OS,
    UPGRADE_TYPE_WIFI,
    UPGRADE_TYPE_SE,
    UPGRADE_TYPE_FILE,
} E_UPGRADE_TYPE;

extern int Lib_LoadApplicationFile (char *pscFileName, E_UPGRADE_TYPE eFileType);
extern int Lib_TmsVerify(unsigned char ucKeyID, const char *pscTmsFirmFile);



#endif
