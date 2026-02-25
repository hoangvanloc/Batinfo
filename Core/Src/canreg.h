#ifndef _CAN_REG_H_
#define _CAN_REG_H_
#include <stdint.h>
/*Order number Name Description Frame format ID Transmit leg Recipient Message cycle
1 BATT_ST1    Battery status 1 Standard frame 0x02F4 BMS Peripheral 20ms
3 CELL_VOLT   Cell voltage Standard frame     0x04F4 BMS Peripheral 100ms
4 CELL_TEMP   Cell temperature Standard frame 0x05F4 BMS Peripheral 500ms
6 ALM_INFO    Alarm message Standard frame 0x07F4 BMS Peripheral 100ms
2 BATT_ST2    Battery status 2 Extended frame 0x18F128F4 BMS Peripheral 100ms
5 ALL_TEMP    All cell temperatures Extended frame 0x18F228F4 BMS Peripheral 500ms
7 BMSERR_INFO BMS fault message Extended frame 0x18F328F4 BMS Peripheral 100ms
8 BMS_INFO    BMS information Extended frame 0x18F428F4 BMS Peripheral 500ms
9 BMSSwSta    BMS switch status Extended frame 0x18F528F4 BMS Peripheral 500ms
10 CELLVOL    Cell voltage Extended frame 0x18E028F4 BMS Peripheral 1000ms
11 BMSChg_INFO BMS charging request Extended frame 0x1806E5F4 BMS Peripheral 500ms
12 Ctrl_INFO Control information Extended frame 0x18F0F428 Peripheral BMS*/
#define BATT_STT1_REG       0x02F4
#define CELL_VOLT_REG       0x04F4
#define CELL_TEMP_REG       0x05F4
#define ALM_INFO_REG        0x07F4
#define BATT_STT_REG        0x18F128F4
#define ALL_TEMP_REG        0x18F228F4;
#define BMSERR_INFO_REG     0x18F328F4
#define BMS_INFO_REG        0x18F428F4
#define BMSSwSta_REG        0x18F528F4
#define CELLVOL1_REG        0x18E028F4
#define CELLVOL2_REG        0x18E128F4
#define CELLVOL3_REG        0x18E228F4
#define CELLVOL4_REG        0x18E328F4
#define CELLVOL5_REG        0x18E428F4
#define CELLVOL6_REG        0x18E528F4
#define BMSChg_INFO_REG     0x1806E5F4
#define Ctrl_INFO_REG       0x18F0F428

#pragma pack(1)

typedef struct
{
	uint16_t BattVolt;   /*Total voltage of battery pack*/
	uint16_t BattCurr;   /*Total current of battery pack*/
	uint8_t SOC;         /*Residual capacity*/
	uint8_t reserve;
	uint16_t reserve1;
}bat_stt1_t;

typedef struct
{
	uint16_t MaxCellVolt;  /*Maximum single voltage*/
	uint8_t MaxCvNO;       /*Top monomer position*/
	uint8_t MinCellVolt_l; /*Minimum single voltage high reg*/
	uint8_t MinCellVolt_h; /*Minimum single voltage low reg*/
	uint8_t MinCvNO;       /*Top monomer position*/
    uint16_t reserve;
}cell_volt_t;

typedef struct
{
	uint8_t MaxCellTemp;     /*Maximum cell temperature*/
	uint8_t MaxCtNO;         /*Maximum temperature position*/
	uint8_t MinCellTemp;     /*Minimum cell temperature*/
	uint8_t MinCtNO;         /*Minimum temperature location*/
	uint8_t AvrgCellTemp;    /*Average cell temperature*/
    uint8_t reserve;
    uint16_t reserve1;
}cell_temp_t;

typedef struct
{
	uint8_t OverPressure:2;
	uint8_t UnderPressure:2;
	uint8_t reserve:4;
	uint8_t OverPressureDiff:2;
	uint8_t OverCurrentDischarge:2;
	uint8_t OverCurrentCharge:2;
	uint8_t Hyperpyrexia:2;
	uint8_t TempTooLow:2;
	uint8_t reserve1:2;
	uint8_t SocTooLow:2;
	uint8_t reserve2:2;
	uint8_t reserve3:4;
	uint8_t InterComFail:2;
	uint8_t reserve4:2;
}alarm_info_t;

typedef struct
{
	uint16_t CapRemain;
	uint16_t FulChargeCap;
	uint16_t CycleCap;
	uint16_t CycleCount;
}bat_stt2_t;

typedef struct
{
	uint8_t TempMaskCode;
	uint8_t CellTemp1;
	uint8_t CellTemp2;
	uint8_t CellTemp3;
	uint8_t CellTemp4;
	uint8_t CellTemp5;
	uint16_t reserve;
}all_temp_t;

typedef struct
{
	uint8_t ExessLineRes:1;
	uint8_t MosOverHeat:1;
	uint8_t NumMonoNotMatch:1;
	uint8_t CurSensorErr:1;
	uint8_t MonoOverPress:1;
	uint8_t BatOverVol:1;
	uint8_t OverChargCur:1;
	uint8_t ShortCircuitChar:1;
	uint8_t ChargeTempTooHigh:1;
	uint8_t ChargeTempTooLow:1;
	uint8_t BmsInterComErr:1;
	uint8_t MonoUnderPress:1;
	uint8_t BatOverUnderVolt:1;
	uint8_t OverCurrDis:1;
	uint8_t ShortCirPro:1;
	uint8_t ExcessDisTemp:1;
	uint8_t ChargMosErr:1;
	uint8_t DisMosErr:1;
	uint16_t reserve:14;
}bmserr_info_t;

typedef struct
{
	uint32_t BMSRunTime; /*BMS performance period*/
	uint16_t HeatCur;    /*Heater current*/
	uint8_t SOH;         /*Battery health*/
	uint8_t reserve;
}bms_info_t;


typedef struct
{
	uint8_t ChgMosSta:1;    /*Charging MOS state 0: Open 1: Closed*/
	uint8_t DchgMosSta:1;   /*Discharge MOS state 0: Open 1: Closed*/
    uint8_t BalanSta:1;     /*Equilibrium state: 0: Unbalanced 1: In equilibrium*/
    uint8_t HeatSta:1;      /*MOS state: 0: Off, 1: On*/
    uint8_t ChgDevPlugSta:1;/*Charger status: 0: Not inserted 1: Inserted*/
    uint8_t ACCSta:1;       /*ACC status, 0: Off 1: On*/
}BmsSwSta_t;

typedef struct
{
	uint16_t cell_1;
	uint16_t cell_2;
	uint16_t cell_3;
	uint16_t cell_4;
}CellVol1_t;

typedef struct
{
	uint16_t cell_5;
	uint16_t cell_6;
	uint16_t cell_7;
	uint16_t cell_8;
}CellVol2_t;

typedef struct
{
	uint16_t cell_9;
	uint16_t cell_10;
	uint16_t cell_11;
	uint16_t cell_12;
}CellVol3_t;

typedef struct
{
	uint16_t cell_13;
	uint16_t cell_14;
	uint16_t cell_15;
	uint16_t cell_16;
}CellVol4_t;

typedef struct
{
	uint16_t cell_17;
	uint16_t cell_18;
	uint16_t cell_19;
	uint16_t cell_20;
}CellVol5_t;

typedef struct
{
	uint8_t MaskCode;     /*1Allow control 0: Prohibit
	                      control bit0: Charging control
	                      bit1: discharge control
	                      bit2: equalization control*/
	uint8_t ChgSw:1;      /*Charge switch, 0: Off 1: On*/
	uint8_t DchgSw:1;     /*Discharge switch, 0: Off 1: On*/
	uint8_t BanlanSw:1;   /*Balanced switch, 0: Off 1: On*/
}Ctrl_Info_t;

typedef struct
{
    uint16_t ChgVol;      /*Charging voltage*/
    uint16_t ChgCur;      /*Charging current*/
    uint8_t ChgDevSw:1;   /*Charger switch: 0: On, 1: Off*/
    uint8_t ChgAndHeat:1; /*Charge and heat mode: 0: Charge 1: Heat*/
}BmsChgInfo_t;



#pragma pack()


#endif


