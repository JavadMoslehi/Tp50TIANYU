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
    isoVoucherFinancial,
    isoVoucherVerify,
    isoVoucherReversal,
    isoTopupFinancial,
    isoTopupVerify,
    isoTopupReversal,
    isoThe10LastTransactions,
    isoPinConfirmation,
    isoEnd,  ///< end sentinel
};

#endif