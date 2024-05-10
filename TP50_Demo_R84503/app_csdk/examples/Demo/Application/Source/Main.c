//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������main.c
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Main.h"
const char SWVerStr[] = {"VER:" INFO_DEV_SVER};  // Ϊ���������ű���ȡ�汾��������ַ���

int main(void) {
#ifndef __NOTRACE
    SetTraceLogConfig(true);
#endif
    DeviceParaInit();
    ResourceInit();
    Lib_AppInit();
    PowerInit();
    // UIWireNetInit();
    network_initialize();
    ApiInitRecord();
    DevFactoryCheck();
    Lib_LcdClrScreen();
    //=========================================================================================
    //terminalConfig_initialize(terminalConfig_delete);
    terminalConfig_initialize(NULL);
    //=========================================================================================
    timer_initialize();
    //=========================================================================================
    uint8_t slot = ICC_SLOT_EMV_IC;
    cardReader_open(&slot, sizeof(slot), iccReader_open);
    cardReader_open(NULL, 0, piccReader_open);
    cardReader_open(NULL, 0, magneticCardReader_open);
    //=========================================================================================

#if defined(EMV_KERNEL)
    CardDemoInit();
#endif
//=========================================================================================
#if defined(LAYER_FUN)
    // Enable layer function
    Lib_LcdCreatLayer(0, 0, "backimg2.zip");
    Lib_LcdCtrlLayerEn(1);
    // Refresh status bar immediately
    UiRefreshNow();
#endif
    //=========================================================================================
    int16_t sRC = TY_OK;
    int32_t timeout = 5 TIMER_MINUTES;
    //=========================================================================================
    while (true) {
        // // // UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        // // DeviceSleepEnDisableSet(true);
        // // sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
        // // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        // // // sRC = UIOnlineTrade(timeout, TT_CONSUMPTION);
        // // if (sRC == UI_INPUT_MENU || sRC == UI_INPUT_ENTER_NULL) {
        // //     DeviceSleepEnDisableSet(false);
        // //     UIICCardPayMenu(timeout);
        // //     DeviceSleepEnDisableSet(true);
        // //     continue;
        // // }

        // DeviceSleepEnDisableSet(true);
        // sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAIN_VALUE, "sRC: %hd", sRC);
        // switch (sRC) {
        //     case UI_INPUT_MENU:
        //     case UI_INPUT_ENTER_NULL:
        //         DeviceSleepEnDisableSet(false);
        //         UIICCardPayMenu(timeout);
        //         DeviceSleepEnDisableSet(true);
        //         break;
        //     default:
        //         break;
        // }
        // dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __func__, __LINE__, "CurrentDateTime: ", NULL);

        sRC = userinterface_eventManagement_detectKeyPressed(NULL, 0, NULL, 0, timeout);
        if ((UI_INPUT_TIMEOUT == sRC) || (UI_INPUT_CANCEL == sRC)) {
        }
        // dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __func__, __LINE__, "CurrentDateTime: ", NULL);



userinterface_eventManagement_detectTimeToSynchronizedDateTime(timeout);
    }
    //=========================================================================================

    return 0;
}

int appimg_enter(void *argv) {  // by jhbang 0820
    // ����Ϊos api
    Lib_OsApiInit(argv);
#ifndef __NOTRACE
#else
    Lib_ComClose(2);  // release�汾�ر�δʹ�õ�UART3
#endif

    main();

    return 0;
}

void appimg_exit(void) {
    // TRACE("External MAINAPP exit");
}
