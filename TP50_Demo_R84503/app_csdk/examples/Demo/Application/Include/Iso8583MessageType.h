#ifndef ISO8583MESAGETYPE_H
#define ISO8583MESAGETYPE_H


enum eIso {
    isoBeg,  ///< start sentinel
    isoGetTerminalInformation,
    isoGetTerminalKey,
    isoBalanceInquiry,
    isoPurchaseFinancial,
    isoPurchaseVerify,
    isoPurchaseReversal,
    isoBillFinancial,
    isoBillVerify,
    isoBillReversal,
    isoNormalCharge,
    isoReversalCharge,
    isoManagement,
    isoVerifyCharge,
    isoDirectCharge,

    isoEnd,  ///< end sentinel
};

#endif