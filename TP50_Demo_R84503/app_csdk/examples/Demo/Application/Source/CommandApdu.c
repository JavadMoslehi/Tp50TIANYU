#include "CommandApdu.h"

CommandApdu* const commandApdu_reset(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? (memset(thisCommandApdu, 0, sizeof(thisCommandApdu)), thisCommandApdu) : NULL;
}
CommandApdu* commandApdu_new() {
    CommandApdu* commandApdu = (CommandApdu*)malloc(sizeof(CommandApdu));
    return (commandApdu != NULL) ? commandApdu_reset(commandApdu) : NULL;
}
void commandApdu_delete(CommandApdu* const thisCommandApdu) {
    thisCommandApdu ? free(thisCommandApdu) : NULL;
}
void commandApdu_setClass(CommandApdu* const thisCommandApdu, uint8_t cardClass) {
    if (thisCommandApdu) {
        thisCommandApdu->Command[0] = cardClass;
    }
}
uint8_t commandApdu_getClass(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? thisCommandApdu->Command[0] : 0xff;
}
void commandApdu_setInsruction(CommandApdu* const thisCommandApdu, uint8_t instruction) {
    if (thisCommandApdu) {
        thisCommandApdu->Command[1] = instruction;
    }
}
uint8_t commandApdu_getInstruction(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? thisCommandApdu->Command[1] : 0xff;
}
void commandApdu_setParameter1(CommandApdu* const thisCommandApdu, uint8_t parameter1) {
    if (thisCommandApdu) {
        thisCommandApdu->Command[2] = parameter1;
    }
}
uint8_t commandApdu_getParameter1(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? thisCommandApdu->Command[2] : 0xff;
}
void commandApdu_setParameter2(CommandApdu* const thisCommandApdu, uint8_t parameter2) {
    if (thisCommandApdu) {
        thisCommandApdu->Command[3] = parameter2;
    }
}
uint8_t commandApdu_getParameter2(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? thisCommandApdu->Command[3] : 0xff;
}
void commandApdu_setDataLength(CommandApdu* const thisCommandApdu, uint16_t lengthOfData) {
    thisCommandApdu ? thisCommandApdu->Lc = lengthOfData : NULL;
}
uint16_t commandApdu_getDataLength(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? thisCommandApdu->Lc : 0xffff;
}
void commandApdu_setData(CommandApdu* const thisCommandApdu, uint8_t data[], uint16_t lengthOfData) {
    if (thisCommandApdu && data && lengthOfData > 0) {
        thisCommandApdu->Lc = lengthOfData;
        memset(&thisCommandApdu->DataIn, 0, sizeof(thisCommandApdu->DataIn));
        memcpy(&thisCommandApdu->DataIn, data, lengthOfData);
    }
}
void commandApdu_getData(CommandApdu* const thisCommandApdu, uint8_t data[], uint16_t* lengthOfData) {
    if (thisCommandApdu && data && lengthOfData) {
        *lengthOfData = thisCommandApdu->Lc;
        memcpy(data, thisCommandApdu->DataIn, thisCommandApdu->Lc);
    }
}
void commandApdu_setEpilogueDataLength(CommandApdu* const thisCommandApdu, uint16_t epilogueDataLength) {
    thisCommandApdu ? thisCommandApdu->Le = epilogueDataLength : NULL;
}
uint16_t commandApdu_getEpilogueDataLength(CommandApdu* const thisCommandApdu) {
    return thisCommandApdu ? thisCommandApdu->Le : 0xffff;
}
//====================================================================================================================
// these functions are for testing, if these functions act correctly, use them and up functions should be deleted
CommandApdu* const commandApdu_createCase4(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[], uint16_t inputEpilogueDataLength) {
    commandApdu_reset(thisCommandApdu);
    commandApdu_setClass(thisCommandApdu, inputClass);
    commandApdu_setInsruction(thisCommandApdu, inputInstruction);
    commandApdu_setParameter1(thisCommandApdu, inputParameter1);
    commandApdu_setParameter2(thisCommandApdu, inputParameter2);
    commandApdu_setDataLength(thisCommandApdu, inputDataLength);
    commandApdu_setData(thisCommandApdu, inputData, inputDataLength);
    commandApdu_setEpilogueDataLength(thisCommandApdu, inputEpilogueDataLength);
    return thisCommandApdu;
}
CommandApdu* const commandApdu_createCase3(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[]) {
    commandApdu_createCase4(thisCommandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData, 0x0000);
    return thisCommandApdu;
}
CommandApdu* const commandApdu_createCase2(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputEpilogueDataLength) {
    commandApdu_createCase4(thisCommandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, 0x0000, NULL, inputEpilogueDataLength);
    return thisCommandApdu;
}
CommandApdu* const commandApdu_createCase1(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2) {
    commandApdu_createCase4(thisCommandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, 0x0000, NULL, 0x0000);
    return thisCommandApdu;
}

size_t commandApdu_toUint8Array(CommandApdu* const thisCommandApdu, uint8_t outputArray[], size_t outputArrayTotalCapacity) {
    if (!thisCommandApdu || !outputArray || outputArrayTotalCapacity <= 0) {
        return -1;
    }
    size_t outputArrayLength = 0;
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0) {
        memmove(outputArray + outputArrayLength, &thisCommandApdu->Command[0], 1);
        outputArrayLength++;
        outputArrayTotalCapacity--;
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0) {
        memmove(outputArray + outputArrayLength, &thisCommandApdu->Command[1], 1);
        outputArrayLength++;
        outputArrayTotalCapacity--;
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0) {
        memmove(outputArray + outputArrayLength, &thisCommandApdu->Command[2], 1);
        outputArrayLength++;
        outputArrayTotalCapacity--;
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0) {
        memmove(outputArray + outputArrayLength, &thisCommandApdu->Command[3], 1);
        outputArrayLength++;
        outputArrayTotalCapacity--;
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0 && thisCommandApdu->Lc > 0 && (outputArrayTotalCapacity >= (thisCommandApdu->Lc <= 0xff ? sizeof(uint8_t) : sizeof(uint16_t)))) {
        if (thisCommandApdu->Lc <= 0xff) {
            memmove(outputArray + outputArrayLength, &thisCommandApdu->Lc, sizeof(uint8_t));
            outputArrayLength += sizeof(uint8_t);
            outputArrayTotalCapacity -= sizeof(uint8_t);
        } else {
            memmove(outputArray + outputArrayLength, &thisCommandApdu->Lc, sizeof(uint16_t));
            outputArrayLength += sizeof(uint16_t);
            outputArrayTotalCapacity -= sizeof(uint16_t);
        }
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0 && thisCommandApdu->Lc > 0) {
        memmove(outputArray + outputArrayLength, &thisCommandApdu->DataIn[0], thisCommandApdu->Lc);
        outputArrayLength += thisCommandApdu->Lc;
        outputArrayTotalCapacity -= thisCommandApdu->Lc;
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    if (outputArrayTotalCapacity > 0 && thisCommandApdu->Le > 0 && (outputArrayTotalCapacity >= (thisCommandApdu->Le <= 0xff ? sizeof(uint8_t) : sizeof(uint16_t)))) {
        if (thisCommandApdu->Le <= 0xff) {
            memmove(outputArray + outputArrayLength, &thisCommandApdu->Le, sizeof(uint8_t));
            outputArrayLength += sizeof(uint8_t);
            outputArrayTotalCapacity -= sizeof(uint8_t);
        } else {
            memmove(outputArray + outputArrayLength, &thisCommandApdu->Le, sizeof(uint16_t));
            outputArrayLength += sizeof(uint16_t);
            outputArrayTotalCapacity -= sizeof(uint16_t);
        }
    } else {
        return outputArrayLength;
    }
    //=========================================================================================================================
    return outputArrayLength;
}
