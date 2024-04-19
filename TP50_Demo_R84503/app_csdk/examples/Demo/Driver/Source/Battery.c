//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ���������ص�������
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Language.h"
#include "Battery.h"
#include "power.h"
#include "Ui.h"
#include "Drv.h"
#include "Common.h"
#include "Input.h"
#include "Algorithm.h"

/*******************The following parameters can be modified******************/
#define TIMER_MS_COUNTS                 1000    // timer cycle: 1000ms
#define BATT_MAX_VOL_VALUE              4204          // ��ߵ�ѹ LiJingjing
#define BATT_ZERO_VOL_VALUE             adc_raw_table_bat[0]    // judge whether battery is existing
#define SYS_POWER_OFF_VOL_VALUE         3500            // ��ǩPOS �ػ���ѹ yuxc
#define LOW_PERCENT_VALUE               10   // �͵����ٷֱ�
#define POWER_OFF_PERCENT_VALUE         10   // �ػ������ٷֱ�
#define BATT_NOMAL_VOL_VALUE            3700

// charge rate: increment every hour
#define THRESHOLD_SLOPE_CHG_VERY_FAST   50
#define THRESHOLD_SLOPE_CHG_FAST        21
#define THRESHOLD_SLOPE_CHG_NORMAL      16    // ����ѹ����б��1 LiJingjing
#define THRESHOLD_SLOPE_CHG_SLOW        5       // ����ѹ����б��2 LiJingjing
#define THRESHOLD_SLOPE_CHG_STALL       1      // ����ѹ����б��3 LiJingjing

#define THRESHOLD_SLOPE_FAST            33
#define THRESHOLD_SLOPE_VERY_FAST       50
#define THRESHOLD_SLOPE_HIGH            43     // б��ֵ = ��ѹ���͵��ٶ�
#define THRESHOLD_SLOPE_MID             25    // �ŵ��ѹ����б��1 LiJingjing
#define THRESHOLD_SLOPE_LOW             7       // �ŵ��ѹ����б��1 LiJingjing
#define THRESHOLD_SLOPE_ZERO            0       // �ŵ��ѹ����б��1 LiJingjing


#define THRESHOLD_SLOPE_SUSPEND         1

// capacity change during TIMER_MS_COUNTS
// to be more accuracy, result is enlarged by 10000 times
#define BATT_CHANGE_PERCENT(slope)    ((uint32_t)((uint64_t)slope * 10000 * TIMER_MS_COUNTS / (BATT_ZERO_VOL_VALUE * 1000)))
/*****************************************************************************/

#define BATT_LEVEL_EMPTY    0
#define BATT_PRESENT_TRUE    1
#define BATT_PRESENT_FALSE  0
#define BAT_2V5_VALUE        2500

#define POWER_SUPPLY_STATUS_FULL 1
#define POWER_SUPPLY_STATUS_CHARGING 2
//#define POWER_SUPPLY_STATUS_CHARGING 3
#define POWER_SUPPLY_STATUS_NOT_CHARGING 4
#define POWER_SUPPLY_STATUS_UNKNOWN 5

unsigned long BattFullTimes;


// timeout period in which capacity exceeds 99%
#define BAT_CHARGE_FULL_TIMES   (600 * 1000 / TIMER_MS_COUNTS)

#define BAT_ADC_TABLE_LEN       11

const static unsigned char adc_disp_table[BAT_ADC_TABLE_LEN] =
{
    0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100
};

//TY71251 660mA���õ�����
const static unsigned long adc_raw_table_bat_static[BAT_ADC_TABLE_LEN] =
{
	//tp30lmϵ��
    3574, 3656, 3702, 3741, 3779, 3831, 3910, 4014, 4129, 4190, 4196
};

// �ŵ�����
static unsigned long adc_raw_table_bat[BAT_ADC_TABLE_LEN] =
{
    3450, 3519, 3555, 3581, 3611, 3655, 3727, 3810, 3891, 3975, 4068,
};


unsigned char gBatStatus =  POWER_SUPPLY_STATUS_UNKNOWN;

unsigned char gBatLastCapacity = 100;//��ʾ�ĵ�ص�����ÿ����ˢ��һ��

//unsigned char gChargingStatus = false;
static unsigned char gBatCapacity = 50; //��ʱ����,

// enlarge 10000 times
static unsigned long gLastBatCapacity = 50 * 10000;//��ʱ�����Ŵ�һ��


unsigned char BattWorkInLow = false;

// charge status indicator
unsigned char BatCount = 0;
static unsigned char BattVoltLowCount = 0;




//-------------------------------------------------------------
// ����:  GetBattVoltage
// ����:  ��ȡADC�ɼ���ص�ѹ����λmV
// ����:
// ˵��:
//-------------------------------------------------------------
unsigned long GetBattVoltage(void)
{
    return Lib_GetBatVoltage();
}
//-------------------------------------------------------------
// ����: GetStaticBatCapacity
// ����: ����ȡ���ĵ�ѹֵת��Ϊ����ֵ
// ����:
// ˵��:
//-------------------------------------------------------------
__attribute__((unused)) static unsigned long GetStaticBatCapacity(void)
{
    unsigned char i;
    unsigned long voltage;
    unsigned long capacity = 0;
    unsigned long StartCapacity = 0;
    const unsigned long *p = adc_raw_table_bat_static;

    voltage = GetBattVoltage();

    if(voltage >= p[BAT_ADC_TABLE_LEN - 1])
    {
        // exceed max voltage
        capacity = 100;
    }
    else if(voltage <= p[0])
    {
        // lower than min voltage
        capacity = 0;
    }
    else
    {
        // calculate capacity according to voltage
        for(i = 0; i < BAT_ADC_TABLE_LEN - 1; i++)
        {
            if((p[i] <= voltage) && (voltage < p[i+1]))
            {
                //ʵʱ�����Ŵ�10������߾��ȵ�1%
                StartCapacity = adc_disp_table[i];
                capacity = StartCapacity * 10 + 10 * (voltage - p[i]) * (adc_disp_table[i+1] - adc_disp_table[i]) / (p[i+1] - p[i]);
                break;
            }
        }
    }

    return capacity;
}

//-------------------------------------------------------------
// ����: BatIsCharging
// ����: ��ȡ��ǰ���״̬��1:��磬0:�ŵ�
// ����:
// ˵��:5�붼Ϊ�ߣ���˵��û��磬��ȡû�������ֱ���ж�Ϊδ��硣
//-------------------------------------------------------------
unsigned char BatIsCharging(void)
{
    return Lib_GetBatChargeState();
}

//-------------------------------------------------------------
// ����:  GetBattStatus
// ����:  �ж���صĹ���״̬
// ����:
// ˵��:
//-------------------------------------------------------------
void GetBattStatus(void)
{
    if(ChargerPresence() == 1)
    {
        // plug adapter in and status is full, plug out Then plug in, status is also full
        if (gLastBatCapacity >= 102 * 10000)
        {
            gBatStatus = POWER_SUPPLY_STATUS_FULL;
        }
        else if (!BatIsCharging())
        {
            gBatStatus = POWER_SUPPLY_STATUS_FULL;
            return;
        }
        else if (gBatCapacity >= 99)
        {
            // 10 minutes' charging after 99% ----> Full;
            // or: static bat voltage >= BATT_MAX_VOL_VALUE ----> Full;
            if (BattFullTimes >= BAT_CHARGE_FULL_TIMES || (GetBattVoltage() >= BATT_MAX_VOL_VALUE))
            {
                gBatStatus = POWER_SUPPLY_STATUS_FULL;
            }
            else
            {
                BattFullTimes ++;
                gBatStatus = POWER_SUPPLY_STATUS_CHARGING;
            }
        }
        else
        {
            BattFullTimes = 0;
            gBatStatus = POWER_SUPPLY_STATUS_CHARGING;
        }
    }
    else
    {
        BattFullTimes = 0;
        if (gLastBatCapacity >= 102 * 10000)
        {
            gBatStatus = POWER_SUPPLY_STATUS_FULL;
        }
        else
        {
            gBatStatus = POWER_SUPPLY_STATUS_NOT_CHARGING;
        }
    }
}

//-------------------------------------------------------------
// ����: FreshBatDisCapacity
// ����: ���ת�ŵ�ʱ, ˢ�µ�����ʼֵ
// ����:
// ˵��:
//-------------------------------------------------------------
static void FreshBatDisCapacity(void)
{
    unsigned char i;
    unsigned long voltage;
    unsigned long capacity = 0;
    unsigned long StartCapacity = 0;
    const unsigned long *p = adc_raw_table_bat;

    voltage = Lib_GetBatVoltage();

    if(voltage >= p[BAT_ADC_TABLE_LEN - 1])
    {
        // exceed max voltage
        capacity = 100*10;//�����Ŵ�10��

    }
    else if(voltage <= p[0])
    {
        // lower than min voltage
        capacity = 0;
    }
    else
    {
        // calculate capacity according to voltage
        for(i = 0; i < BAT_ADC_TABLE_LEN - 1; i++)
        {
            if((p[i] <= voltage) && (voltage < p[i+1]))
            {
                //ʵʱ�����Ŵ�10������߾��ȵ�1%
                StartCapacity = adc_disp_table[i];
                capacity = StartCapacity * 10 + 10 * (voltage - p[i]) * (adc_disp_table[i+1] - adc_disp_table[i]) / (p[i+1] - p[i]);
                break;
            }
        }
    }
    gLastBatCapacity = capacity * 1000;
}


//-------------------------------------------------------------
// ����: GetCurrentBatCapacity
// ����: ����ȡ��ʵʱ��ѹֵת��Ϊ10��ʵʱ����ֵ
// ����:
// ˵��:Ϊ����߾��ȵ�1%������10����ʵʱ����
//-------------------------------------------------------------
static unsigned long GetCurrentBatCapacity(unsigned char ChargeMode, unsigned long BatVoltage)
{
    unsigned char i;
    unsigned long voltage = BatVoltage;
    unsigned long capacity = 0;
    unsigned long StartCapacity = 0;
    const unsigned long *p = NULL;

    if(ChargeMode == 1)//����������
    {
        p = adc_raw_table_bat_static;
    }
    else                //�ŵ��������
    {
        p = adc_raw_table_bat;
    }

    if(voltage >= p[BAT_ADC_TABLE_LEN - 1])
    {
        // exceed max voltage
        capacity = 100*10;//�����Ŵ�10��

    }
    else if(voltage <= p[0])
    {
        // lower than min voltage
        capacity = 0;
    }
    else
    {
        // calculate capacity according to voltage
        for(i = 0; i < BAT_ADC_TABLE_LEN - 1; i++)
        {
            if((p[i] <= voltage) && (voltage < p[i+1]))
            {
                //ʵʱ�����Ŵ�10������߾��ȵ�1%
                StartCapacity = adc_disp_table[i];
                capacity = StartCapacity * 10 + 10 * (voltage - p[i]) * (adc_disp_table[i+1] - adc_disp_table[i]) / (p[i+1] - p[i]);
                break;
            }
        }
    }

    return capacity;
}


//-------------------------------------------------------------
// ����:  GetBatAverageCapacity
// ����:��ȡһ��ʱ�����ƽ��ֵ��������ʱ��ʵʱ����
// ����:unsigned long *BatData,ʱ�����ÿs�ĵ�������;unsigned short BatTime,ʱ��Σ���λs
// ˵��:
//-------------------------------------------------------------
unsigned long GetBatAverageCapacity(unsigned long *BatData, unsigned short BatTime)
{
    unsigned char i = 0;
    unsigned long *BatCapitaty = NULL;
    unsigned long CapacityTmp =0;

    //memset(BatCapitaty,0,50);

    BatCapitaty = BatData;

    //����10s����10����������ȥ����������������Сֵ����ƽ��ֵ��ʾ��ǰ10sʵʱ����
    BubbleSort(BatCapitaty, BatTime);
    for (i = 2; i < (BatTime-2); i++)
    {
        CapacityTmp += BatCapitaty[i];
    }
    CapacityTmp = CapacityTmp / 6 * 1000;

    return CapacityTmp;
}


//-------------------------------------------------------------
// ����:  GetCapacityChargeChangeRate
// ����:��ȡһ��ʱ��������仯��
// ����:unsigned long CurBatCap,ʱ�����ƽ������;unsigned long LastBatCap,��һ����ʾ����
// ˵��:
//-------------------------------------------------------------
unsigned short GetCapacityChargeChangeRate(unsigned long CurBatCap, unsigned long LastBatCap)
{
    unsigned short CapacityChangeRate = 0;
    if(CurBatCap > LastBatCap)//�����仯
    {

        CapacityChangeRate = (CurBatCap - LastBatCap)*BATT_ZERO_VOL_VALUE/60/10000;//��ʾ����60��׷��ʵ�ʵ�����б��
    }
    else//�쳣����
    {
        if (LastBatCap - CurBatCap > 5000)
        {
            CapacityChangeRate = THRESHOLD_SLOPE_CHG_STALL;
        }
        else if (LastBatCap - CurBatCap > 3000)
        {
            CapacityChangeRate = THRESHOLD_SLOPE_CHG_SLOW;
        }
        else
        {
            CapacityChangeRate = THRESHOLD_SLOPE_CHG_NORMAL;
        }
    }

    return CapacityChangeRate;
}


//-------------------------------------------------------------
// ����:  GetBatCapacityDischargeChangeRate
// ����:��ȡһ��ʱ������仯��
// ����:unsigned long CurBatCap,ʱ�����ƽ������;unsigned long LastBatCap,��һ����ʾ����
// ˵��:
//-------------------------------------------------------------
unsigned short GetCapacityDischargeChangeRate(unsigned long CurBatCap, unsigned long LastBatCap)
{
    unsigned long LastBatCapacityTmp = 0;
    unsigned short CapacityChangeRate = 0;
    static unsigned short VoltageSlatationCnt = 0;
    static unsigned short VoltageAbnormalSlatationCnt = 0;
    static unsigned long LastDischargeRate = THRESHOLD_SLOPE_MID;

    LastBatCapacityTmp = (LastBatCap / 1000) % 10;
    if(CurBatCap > LastBatCap)//�����仯
    {
        VoltageSlatationCnt = 0;
        VoltageAbnormalSlatationCnt = 0;

        if (CurBatCap - LastBatCap > 5000)
        {
            CapacityChangeRate = THRESHOLD_SLOPE_ZERO;
        }
        else if (CurBatCap - LastBatCap > 2000)
        {
            CapacityChangeRate = THRESHOLD_SLOPE_LOW;
        }
        else
        {
            CapacityChangeRate = THRESHOLD_SLOPE_MID;
        }

        //�½���ÿ1%�����ڵ�0.1%֮��ʱ���ȴ�ʵʱ��ѹ���ͺ��ڱ仯
        if(LastBatCapacityTmp == 0)
        {
            CapacityChangeRate = THRESHOLD_SLOPE_ZERO;
        }
        //TRACE("%d,%d,%d,%d\r\n",BatMidValue,gLastBatCapacity,BatMidValue - gLastBatCapacity,DischargeRate);
    }
    else //��������
    {
        //�ŵ�ʱ��Ҫע�⽻���е�ѹͻȻ�����ͷ��ȳ���1%����Ϊ���䣬���������ɳ�������3��
        if(LastBatCap - CurBatCap > 1*10000)
        {
            //�쳣���䣬��0�����������
            VoltageSlatationCnt = 0;

            VoltageAbnormalSlatationCnt++;

            //����4����Ϊ�����½�����
            if(VoltageAbnormalSlatationCnt >= 4)
            {
                CapacityChangeRate = 2*(LastBatCap - CurBatCap)*BATT_ZERO_VOL_VALUE/60/10000;
            }
            else
            {
                //���������Ϊ��������������
                if(LastBatCapacityTmp < 5)//ÿ1%����ֵ,0.5%�����쳣���䣬�½�б�ʼ���
                {
                    CapacityChangeRate = LastDischargeRate/2;
                }
                else if(LastBatCapacityTmp == 0 )//�ӽ��½�����һ��1%,ά�ֵ�������
                {
                    CapacityChangeRate = THRESHOLD_SLOPE_ZERO;
                }
                else
                {
                    CapacityChangeRate = LastDischargeRate;//ά��ԭ���½�б��
                }
            }
        }
        else//������������
        {
            //�����������쳣���������0
            VoltageAbnormalSlatationCnt = 0;

            //����3��ʵʱ�������½�����һ��1%���������½�����һ��1%����
            if((CurBatCap/10000 + 1) ==  LastBatCap/10000)
            {
                VoltageSlatationCnt++;
                if(VoltageSlatationCnt >= 3)//����3�ε�
                {
                    CapacityChangeRate = (THRESHOLD_SLOPE_MID * 2);//�����½�׷��ʵʱ����
                }
                else
                {
                    if(LastBatCapacityTmp == 0)//ÿ1%�ٽ�㴦��
                    {
                        CapacityChangeRate = THRESHOLD_SLOPE_ZERO;//���ֲ��䣬��3��������֮�����½�
                    }
                    else//��ÿ1%�ٽ�㴦��
                    {
                        CapacityChangeRate = LastDischargeRate;
                    }
                }
            }
            else//��ǰ��1%�����ڵı仯
            {
                VoltageSlatationCnt = 0;

                if(LastBatCapacityTmp == 0)//ÿ1%�ٽ�㴦��
                {
                    CapacityChangeRate = THRESHOLD_SLOPE_ZERO;//���ֲ��䣬��3��������֮�����½�
                }
                else//��ÿ1%�ٽ�㴦��
                {
                    CapacityChangeRate = (LastBatCap - CurBatCap)*BATT_ZERO_VOL_VALUE/60/10000;
                }
            }
        }
   }
   //ˢ����һ�α仯��
   LastDischargeRate = CapacityChangeRate;
//    TRACE("%d,%d,%d,%d,", VoltageSlatationCnt,VoltageAbnormalSlatationCnt,LastDischargeRate,CapacityChangeRate);

    return CapacityChangeRate;
}

//-------------------------------------------------------------
// ����:GetPowerOnCapacity
// ����:  ��ȡ��������
// ����:unsigned long BatCap,��ʵʱ����ֵ
// ˵��:
//-------------------------------------------------------------
unsigned long GetPowerOnCapacity(unsigned char ChargeMode, unsigned long BatCap)
{
    static unsigned char AcCount = 0;
    unsigned long BatCapacity = BatCap;
    static unsigned long capacity_array[10] = {0};

    if (ChargeMode)
    {
        if (AcCount < 3)   // make sure power on with ac
        {
            capacity_array[AcCount++] = BatCap;
            // TRACE("AcCount is %d \r\n", AcCount);
            if (AcCount == 3)
            {
                BatCount = 3;
                BubbleSort(capacity_array, 3);
                BatCapacity = capacity_array[1];
            }

            gLastBatCapacity = BatCapacity * 1000;//Capacity�Ѿ��Ŵ�10����ֻ������Ŵ�1000��

        }
    }
    else
    {
        AcCount = 3;
        if (BatCount < 3)
        {
        // power on with battery
            // TRACE("BatCount is %d \r\n", BatCount);

            capacity_array[BatCount] = BatCap;
            BatCount++;
            if (BatCount == 3)
            {
                BubbleSort(capacity_array, 3);
                BatCapacity = capacity_array[1];
            }

            if(BatCapacity >= 100 * 10)
            {
                BatCapacity = 101 * 10;
            }
            gLastBatCapacity = BatCapacity * 1000;
        }
    }

    return BatCapacity;
}


//-------------------------------------------------------------
// ����:GetChargeCapacity
// ����:  ��ȡ��س��
// ����:unsigned long BatCap,����ʾ����ֵ
// ˵��:������ʾ����
//-------------------------------------------------------------
unsigned long GetChargeCapacity(unsigned long BatCap)
{
    unsigned long BatCapacity = 0;

    if (gBatStatus == POWER_SUPPLY_STATUS_FULL)
    {
        BatCapacity = 100;
        // in order that capacity is also 100% when plug out ac
        gLastBatCapacity = 102 * 10000;
    }
    else
    {
        if (BatCap >= 1000000)
        {
            BatCapacity = 100;
        }
        else if (BatCap <= 10000)
        {
            BatCapacity = 1;
            gLastBatCapacity = BatCapacity * 10000;
        }
        else
        {
            BatCapacity = BatCap / 10000;
        }
    }
    // TRACE(",%d,\r\n",BatCapacity);
    return BatCapacity;
}


//-------------------------------------------------------------
// ����:ProcessDischargeLowCapacity
// ����:  ��طŵ�͵�������
// ����:unsigned long BatCap,����ʾ����ֵ
// ˵��:
//-------------------------------------------------------------
void ProcessDischargeLowCapacity(unsigned long BatVol,unsigned long BatCap)
{
    //��������20%��λ�����ͱ�־λ
    if(BatCap < LOW_PERCENT_VALUE*10000)
    {
        BattWorkInLow = TRUE;
    }
    else
    {
        BattWorkInLow = false;
    }

    if (BatCap < POWER_OFF_PERCENT_VALUE*10000)
    {
        if(BatVol <= SYS_POWER_OFF_VOL_VALUE)
        {
             BattVoltLowCount++;
        }
        else
        {
             BattVoltLowCount=0;
        }

        if(BattVoltLowCount == 5)
        {
            if (!ChargerPresence())
            {
                BattVoltLowCount = 0;
                gLastBatCapacity = 0;
                UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, TIP_BAT_LOW_TO_CHG);      //�͵���ǿ�ƹػ�
                UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, TIP_BAT_LOW_SHUT_DOWN);   //�͵���ǿ�ƹػ�
                Lib_DelayMs(3000);
                PowerOffDevice();
            }
        }
    }
}


void FreshLastBatCapacity(unsigned char ChargeMode,unsigned long BatCap)
{
    unsigned long BatMidValue =0;
    static unsigned short ChangeRate = THRESHOLD_SLOPE_MID;
    static unsigned char ChargeCount = 0;
    static unsigned long ChargeCap[15] = {0};


    //��ȡ����10s��10��ʵʱ����ֵ
    ChargeCap[ChargeCount++] = BatCap;
    if (ChargeCount > 10)//��ֹ����Խ��
    {
        ChargeCount = 0;
        return;
    }
    else if (ChargeCount == 10)
    {
        //��ȡ10s��10�������ľ�ֵ,�Ŵ�Ϊ��ʵʱ����
        BatMidValue = GetBatAverageCapacity(ChargeCap, ChargeCount);
        ChargeCount = 0;

        //������ʵʱ������ֵ������ʾ��������仯��
        if(ChargeMode)
        {
            ChangeRate = GetCapacityChargeChangeRate(BatMidValue,gLastBatCapacity);
        }
        else
        {
            ChangeRate = GetCapacityDischargeChangeRate(BatMidValue,gLastBatCapacity);
        }
    }

    if(ChargeMode)
    {
        gLastBatCapacity += BATT_CHANGE_PERCENT(ChangeRate);
    }
    else
    {
    	if(gLastBatCapacity < 5000)//����0����ʱ��б�ʳ��ָ�ֵ����������Ϊ100%����
		{
			gLastBatCapacity = 0;
		}
		else
		{
    		gLastBatCapacity -= BATT_CHANGE_PERCENT(ChangeRate);
		}
    }

    // TRACE(",%d,%d,%d,",BatMidValue,gLastBatCapacity,ChangeRate);

}


//-------------------------------------------------------------
// ����:  GetDischargeCapacity
// ����:  ��ȡ�ŵ����ʾ����
// ����:
// ˵��:
//-------------------------------------------------------------
unsigned long GetDischargeCapacity(unsigned long BatVol,unsigned long BatCap)
{
    unsigned long Capacity = 0;

    //�͵�������
    ProcessDischargeLowCapacity(BatVol,BatCap);

    //������ʾ����
    if(BatCap <= 5000)
    {
        gLastBatCapacity = 0;
        Capacity = 0;
    }
    else if (BatCap > 1000000)
    {
        Capacity = 100;
    }
    else
    {
        Capacity = BatCap /10000;
    }
    // TRACE(",%d,\r\n",Capacity);
    return Capacity;
}



//-------------------------------------------------------------
// ����:  GetBatCapacityExt
// ����:  ��س�ŵ繤��״̬������
// ����:
// ˵��:
//-------------------------------------------------------------
unsigned long GetBatCapacityExt(void)
{
    unsigned long Capacity = 0;
    unsigned long CapacityTmp = 0;
    unsigned long BatVoltage = 0;
    unsigned char ChargeStatus;

    ChargeStatus = BatIsCharging();
    BatVoltage = GetBattVoltage();
    // TRACE("%d,", BatVoltage);

    //��ȡ10��ʵʱ����
    CapacityTmp = GetCurrentBatCapacity(ChargeStatus,BatVoltage);

    //��ȡ��������
    GetPowerOnCapacity(ChargeStatus,CapacityTmp);

    //ÿ10s��ȡһ�ε����仯б�ʣ�ˢ��һ����ʾ����
    FreshLastBatCapacity(ChargeStatus,CapacityTmp);

    //��ŵ��������ͱ߽紦��
    if (ChargeStatus)//���
    {
        Capacity = GetChargeCapacity(gLastBatCapacity);
    }
    else//�ŵ�
    {
        Capacity = GetDischargeCapacity(BatVoltage,gLastBatCapacity);
    }

    return Capacity;
}
//-------------------------------------------------------------
// ����:  GetBatCapacity
// ����:  ��ȡ��ǰ��ʵ�ʵ�ص���
// ����:
// ˵��:  GetBatCapacityExt()����ֵ�Ѵ���
//-------------------------------------------------------------
static void GetBatCapacity(void)
{
    gBatCapacity = GetBatCapacityExt();
}

//-------------------------------------------------------------
// ����:  BattIconRefresh
// ����:  ���ͼ��ˢ��
// ����:
// ˵��:
//-------------------------------------------------------------
void BattIconRefresh(unsigned short ucX, unsigned short ucY, unsigned char ucMode)
{
    unsigned char ucChargeState;
//    static unsigned char g_ucBattIconIdLast;
	static unsigned long ulStartTime = 0;
    static unsigned char s_uc_charging_cnt = 0;
    static unsigned char s_uc_last_IconId = E_ID_BAT_CHARGING;
	unsigned short usIconIndex = 0;
//    unsigned short usColour;
    unsigned short usForeColor;

    if ((ucX>=LCD_MAX_SEG)||(ucY>4))
    {
    	// FUN_IN;
        return;
    }

    if (Lib_ExtPower())
    {
    	ucChargeState = Lib_GetBatChargeState();
        if (ucChargeState == 0)
        {
            s_uc_charging_cnt = 0;
            usIconIndex = E_ID_BAT_CHARGE_FULL;
            s_uc_last_IconId = usIconIndex;
        }
        else
        {
            if(s_uc_charging_cnt++ > 10)
            {
                usIconIndex = E_ID_BAT_CHARGING;
                s_uc_last_IconId = usIconIndex;
            }
            else
            {
                // s_uc_last_IconId Ŀǰֻ������ ����� ���� ����
                if (E_ID_BAT_CHARGING == s_uc_last_IconId)
                {
					usIconIndex = E_ID_BAT_CHARGING;
                }
                else
                {
					usIconIndex = E_ID_BAT_CHARGE_FULL;
                }
            }
      		ulStartTime = Lib_SysGetTimer();

        }
    }
    else
    {
    	// FUN_IN;
        //�ӳ�絽�ŵ磬��Ҫ�ȴ�����������ʾ����, ����ʵ��ֵ����
        if(!IS_TIME_OUT(ulStartTime, 4000))
        {
            //���³�ʼ����ص����������ӵ�ص�����ȡ����ֵ
            //BatCount = 0;
            // FUN_IN;
            return;
        }

        if (gBatLastCapacity >= 80)
        {
            usIconIndex = E_ID_BAT_DIS_C4;
        }
        else if (gBatLastCapacity >= 60)
        {
            usIconIndex = E_ID_BAT_DIS_C3;
        }
        else if (gBatLastCapacity >= 40)
        {
            usIconIndex = E_ID_BAT_DIS_C2;
        }
        else if (gBatLastCapacity >= 20) //3.6--3.5V��ѹ���ͽ���,�Ż���ظ�����ʾ,�����͵������û�����
        {
             usIconIndex = E_ID_BAT_DIS_C1;
        }
        else
        {
            usIconIndex = E_ID_BAT_DIS_C0;
        }
    }

    if (E_ID_BAT_DIS_C0 == usIconIndex)
    {
//        usColour = COLOR_RED;
    }
    else
    {
//        usColour = COLOR_GREEN_DARK;
    }


    switch (usIconIndex)
    {
    case E_ID_BAT_DIS_C0:
        usForeColor = 0xf800;
        break;
    case E_ID_BAT_DIS_C1:
        usForeColor = BACK565_YELLOW;
        break;
    case E_ID_BAT_DIS_C2:
    case E_ID_BAT_DIS_C3:
    case E_ID_BAT_DIS_C4:
    case E_ID_BAT_CHARGING:
    case E_ID_BAT_CHARGE_FULL:
        usForeColor = 0x07e0;
        break;

    default:
        usForeColor = 0x07e0;
        break;
    }

	// TRACE("UIIcon:x:%d, y:%d", ucX, ucY);
    Lib_LcdDispIcon(usIconIndex, ucX, ucY, usForeColor, DEFAULT_FORG_COLOR);
//    g_ucBattIconIdLast = usIconIndex;
}

//-------------------------------------------------------------
// ����:  BatteryTimerWork
// ����:  ���������߼���ڣ���Ӧ��һ�㲻�ã�
// ����:
// ˵��:
//-------------------------------------------------------------
//extern unsigned char BattRefreshCount;
void BatteryTimerWork(void)
{
    static unsigned long ulBatTimerOut = 0;
    static unsigned long ulChaTimerOut = 0;

    if (Lib_SysGetTimer() < 2000)
    {
        return;
    }
    if (Lib_SysGetTimer() > ulBatTimerOut)
    {
         ulBatTimerOut = Lib_SysGetTimer() + 1000;
        // ���ڳ��
        if (ChargerPresence())
        {
            ulChaTimerOut = Lib_SysGetTimer() + 2000;
            return;
        }
        else if (Lib_SysGetTimer() > ulChaTimerOut)
        {
            // ����2���ˢ�·ŵ������ʼֵ
            if (ulChaTimerOut)
            {
                ulChaTimerOut = 0;
                // ˢ�·ŵ����
                FreshBatDisCapacity();
            }

            GetBattStatus();
            GetBatCapacity();

            // update battery parameter after adc and capacity has been changed
            if (gBatCapacity != gBatLastCapacity)
            {
                gBatLastCapacity = gBatCapacity;
            }

            //BattRefreshCount++;



            
            // TRACE("battery capacity is %d \r\n", gBatLastCapacity);
        }
     }
}

//-----------------------------------------------------------------------------
// ���ƣ�BatteryGetBatCapacity
// ���ܣ���ȡ�������ٷ�ֵ��
// ������
// ���أ�����<1��ʾ������
// ˵����
//-----------------------------------------------------------------------------
unsigned char BatteryGetBatCapacity(void)
{
    return gBatLastCapacity;
}

//-------------------------------------------------------------
// ����:  GetPowerOffVoltage
// ����:  ��ȡ��عػ���ѹ����λmV
// ����:
// ˵��:
//-------------------------------------------------------------
unsigned long GetPowerOffVoltage(void)
{
    return SYS_POWER_OFF_VOL_VALUE;
}

void SetBatteryCurve(void)
{
    unsigned short us_BatteryCurv[BAT_ADC_TABLE_LEN] = {0};
    unsigned long uc_BatteryCurvBufLen = sizeof(us_BatteryCurv);
    int i = 0;

    //������߹���
    if(TY_OK == Lib_GetInfo(E_BATTERY_CURV, us_BatteryCurv, &uc_BatteryCurvBufLen))
    {
        for(i = 0; i < BAT_ADC_TABLE_LEN; i++)
        {
            adc_raw_table_bat[i] = us_BatteryCurv[i];
        }
    }

    return;
}

