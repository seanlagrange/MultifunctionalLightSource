/*
 * IQS7211A.c
 *
 *  Created on: 29 Apr 2023
 *      Author: 23551127
 */


#include "main.h"
#include "IQS7211A.h"
#include <stdio.h>

extern int ReadyFlag;
extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart2;
extern uint8_t middle_button;
extern uint8_t right_button;
extern int mode;
extern char SystemState[19];
extern char SystemStateMood[19];
extern char SystemStateTemp[19];
uint8_t DeviceAddress = 0x56;
int reset;
uint16_t ProductNum;
uint8_t SoftwareMajorNum;
uint8_t SoftwareMinorNum;
extern uint8_t OnState;
extern void waitForReady();
int StateSlide = 0;
int slideIncrement = 0;
int slideIncrementTemp = 0;
int slideIncrementRemainder = 0;
int slideIncrementTemp2 = 0;
int IncrementCounter = 0;
int xPrev = -10;
uint32_t LastTapHold = 0;
extern uint8_t sliderChanged;
extern int sliderPrev;
/*Slider init BEGIN*/
void initialise(){

    waitForReady();

	disableCommsReqEn();

	reset = checkReset();

	while(reset == 0){
		SoftReset();
		reset = checkReset();
	}

	AckReset();


	ReadProductNumber();

	writeMM();

	disableCommsReqEn();

	TP_ReATI();
	FlipY();

	enableGestureEvent();
	enableTPEvent();
	setStreamMode();
}
/*Slider init END*/


void FlipY(){
	uint8_t transferBytes[2];
	uint8_t FlipYLow = 0;
	uint8_t FlipYHigh = 0;

	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), 0x60, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	FlipYLow = transferBytes[0];
	FlipYHigh = transferBytes[1];
	FlipYLow |= 1<<1;
	transferBytes[0] = FlipYLow;
	transferBytes[1] = FlipYHigh;
	waitForReady();
	HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), 0x60, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
}





void disableCommsReqEn(){
	  uint8_t transferBytes[2];


	  waitForReady();
	  HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;

	  transferBytes[0] &= ~(COMMS_REQ_EN_BIT);

	  waitForReady();
	  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;
}



void ReadProductNumber(){
	  uint8_t transferBytes[2];
	  uint8_t prodNumLow = 0;
	  uint8_t prodNumHigh = 0;
	  uint16_t prodNumReturn = 0;
	  waitForReady();
	  HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_PROD_NUM, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;
	  prodNumLow = transferBytes[0];
	  prodNumHigh = transferBytes[1];
	  prodNumReturn = (uint16_t)(prodNumLow);
	  prodNumReturn |= (uint16_t)(prodNumHigh<<8);


}

int checkReset(void)
{
	uint8_t transferBytes[2];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_INFOFLAGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	uint8_t InfoFlagLow = 0;
	InfoFlagLow = transferBytes[0];
	InfoFlagLow &= SHOW_RESET_BIT;
	if(InfoFlagLow != 0){
		return 1;
	}
	else{
		return 0;
	}
}

void SoftReset(){
	uint8_t transferBytes[2];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	transferBytes[1] |= SW_RESET_BIT;
	waitForReady();
	HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
}

void AckReset(){
	uint8_t transferBytes[2];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	transferBytes[0] |= ACK_RESET_BIT;
	waitForReady();
	HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
}

uint8_t getSoftwareMajorNum()
{
	uint8_t transferBytes[1];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_MAJOR_VERSION_NUM, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	return transferBytes[0];
}

uint8_t getSoftwareMinorNum()
{
	uint8_t transferBytes[1];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_MINOR_VERSION_NUM, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	return transferBytes[0];
}

void TP_ReATI(){
	uint8_t transferBytes[1];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 1, HAL_MAX_DELAY);
	ReadyFlag = 0;
	transferBytes[0] |= TP_REATI_BIT;
	waitForReady();
	HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 1, HAL_MAX_DELAY);
	ReadyFlag = 0;
}

void enableGestureEvent(){
	  uint8_t transferBytes[2];


	  waitForReady();
	  HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;

	  transferBytes[1] |= GESTURE_EVENT_BIT;

	  waitForReady();
	  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;
}

void enableTPEvent(){
	  uint8_t transferBytes[2];


	  waitForReady();
	  HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;

	  transferBytes[1] |= TP_EVENT_BIT;

	  waitForReady();
	  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	  ReadyFlag = 0;
}

void writeMM()
{
	uint8_t transferBytes[30];

  /* Change the ATI Settings */
  /* Memory Map Position 0x30 - 0x3D */
  transferBytes[0] = TP_ATI_MULTIPLIERS_DIVIDERS_0;
  transferBytes[1] = TP_ATI_MULTIPLIERS_DIVIDERS_1;
  transferBytes[2] = TP_COMPENSATION_DIV_0;
  transferBytes[3] = TP_COMPENSATION_DIV_1;
  transferBytes[4] = TP_ATI_TARGET_0;
  transferBytes[5] = TP_ATI_TARGET_1;
  transferBytes[6] = TP_REF_DRIFT_LIMIT_0;
  transferBytes[7] = TP_REF_DRIFT_LIMIT_1;
  transferBytes[8] = TP_MIN_COUNT_REATI_0;
  transferBytes[9] = TP_MIN_COUNT_REATI_1;
  transferBytes[10] = REATI_RETRY_TIME_0;
  transferBytes[11] = REATI_RETRY_TIME_1;
  transferBytes[12] = ALP_ATI_MULTIPLIERS_DIVIDERS_0;
  transferBytes[13] = ALP_ATI_MULTIPLIERS_DIVIDERS_1;
  transferBytes[14] = ALP_COMPENSATION_DIV_0;
  transferBytes[15] = ALP_COMPENSATION_DIV_1;
  transferBytes[16] = ALP_ATI_TARGET_0;
  transferBytes[17] = ALP_ATI_TARGET_1;
  transferBytes[18] = ALP_LTA_DRIFT_LIMIT_0;
  transferBytes[19] = ALP_LTA_DRIFT_LIMIT_1;

  /* Change the ALP ATI Compensation */
  /* Memory Map Position 0x3A - 0x3D */
  transferBytes[20] = ALP_COMPENSATION_A_0;
  transferBytes[21] = ALP_COMPENSATION_A_1;
  transferBytes[22] = ALP_COMPENSATION_B_0;
  transferBytes[23] = ALP_COMPENSATION_B_1;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_TP_ATI_MIR, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 24, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the Report Rates and Timing */
  /* Memory Map Position 0x40 - 0x4A */
  transferBytes[0] = ACTIVE_MODE_REPORT_RATE_0;
  transferBytes[1] = ACTIVE_MODE_REPORT_RATE_1;
  transferBytes[2] = IDLE_TOUCH_MODE_REPORT_RATE_0;
  transferBytes[3] = IDLE_TOUCH_MODE_REPORT_RATE_1;
  transferBytes[4] = IDLE_MODE_REPORT_RATE_0;
  transferBytes[5] = IDLE_MODE_REPORT_RATE_1;
  transferBytes[6] = LP1_MODE_REPORT_RATE_0;
  transferBytes[7] = LP1_MODE_REPORT_RATE_1;
  transferBytes[8] = LP2_MODE_REPORT_RATE_0;
  transferBytes[9] = LP2_MODE_REPORT_RATE_1;
  transferBytes[10] = ACTIVE_MODE_TIMEOUT_0;
  transferBytes[11] = ACTIVE_MODE_TIMEOUT_1;
  transferBytes[12] = IDLE_TOUCH_MODE_TIMEOUT_0;
  transferBytes[13] = IDLE_TOUCH_MODE_TIMEOUT_1;
  transferBytes[14] = IDLE_MODE_TIMEOUT_0;
  transferBytes[15] = IDLE_MODE_TIMEOUT_1;
  transferBytes[16] = LP1_MODE_TIMEOUT_0;
  transferBytes[17] = LP1_MODE_TIMEOUT_1;
  transferBytes[18] = REF_UPDATE_TIME_0;
  transferBytes[19] = REF_UPDATE_TIME_1;
  transferBytes[20] = I2C_TIMEOUT_0;
  transferBytes[21] = I2C_TIMEOUT_1;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_ACTIVE_MODE_RR, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 22, HAL_MAX_DELAY);
  ReadyFlag = 0;

  /* Change the System Settings */
  /* Memory Map Position 0x50 - 0x5B */
  transferBytes[0] = SYSTEM_CONTROL_0;
  transferBytes[1] = SYSTEM_CONTROL_1;
  transferBytes[2] = CONFIG_SETTINGS0;
  transferBytes[3] = CONFIG_SETTINGS1;
  transferBytes[4] = OTHER_SETTINGS_0;
  transferBytes[5] = OTHER_SETTINGS_1;
  transferBytes[6] = TRACKPAD_TOUCH_SET_THRESHOLD;
  transferBytes[7] = TRACKPAD_TOUCH_CLEAR_THRESHOLD;
  transferBytes[8] = ALP_THRESHOLD_0;
  transferBytes[9] = ALP_THRESHOLD_1;
  transferBytes[10] = OPEN_0_0;
  transferBytes[11] = OPEN_0_1;
  transferBytes[12] = ALP_SET_DEBOUNCE;
  transferBytes[13] = ALP_CLEAR_DEBOUNCE;
  transferBytes[14] = OPEN_1_0;
  transferBytes[15] = OPEN_1_1;
  transferBytes[16] = TP_CONVERSION_FREQUENCY_UP_PASS_LENGTH;
  transferBytes[17] = TP_CONVERSION_FREQUENCY_FRACTION_VALUE;
  transferBytes[18] = ALP_CONVERSION_FREQUENCY_UP_PASS_LENGTH;
  transferBytes[19] = ALP_CONVERSION_FREQUENCY_FRACTION_VALUE;
  transferBytes[20] = TRACKPAD_HARDWARE_SETTINGS_0;
  transferBytes[21] = TRACKPAD_HARDWARE_SETTINGS_1;
  transferBytes[22] = ALP_HARDWARE_SETTINGS_0;
  transferBytes[23] = ALP_HARDWARE_SETTINGS_1;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_SYSTEM_CONTROL, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 24, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the Trackpad Settings */
  /* Memory Map Position 0x60 - 0x69 */
  transferBytes[0] = TRACKPAD_SETTINGS_0_0;
  transferBytes[1] = TRACKPAD_SETTINGS_0_1;
  transferBytes[2] = TRACKPAD_SETTINGS_1_0;
  transferBytes[3] = TRACKPAD_SETTINGS_1_1;
  transferBytes[4] = X_RESOLUTION_0;
  transferBytes[5] = X_RESOLUTION_1;
  transferBytes[6] = Y_RESOLUTION_0;
  transferBytes[7] = Y_RESOLUTION_1;
  transferBytes[8] = XY_DYNAMIC_FILTER_BOTTOM_SPEED_0;
  transferBytes[9] = XY_DYNAMIC_FILTER_BOTTOM_SPEED_1;
  transferBytes[10] = XY_DYNAMIC_FILTER_TOP_SPEED_0;
  transferBytes[11] = XY_DYNAMIC_FILTER_TOP_SPEED_1;
  transferBytes[12] = XY_DYNAMIC_FILTER_BOTTOM_BETA;
  transferBytes[13] = XY_DYNAMIC_FILTER_STATIC_FILTER_BETA;
  transferBytes[14] = STATIONARY_TOUCH_MOV_THRESHOLD;
  transferBytes[15] = FINGER_SPLIT_FACTOR;
  transferBytes[16] = X_TRIM_VALUE_0;
  transferBytes[17] = X_TRIM_VALUE_1;
  transferBytes[18] = Y_TRIM_VALUE_0;
  transferBytes[19] = Y_TRIM_VALUE_1;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_TP_SETTINGS_0, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 20, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the ALP Settings */
  /* Memory Map Position 0x70 - 0x74 */
  transferBytes[0] = ALP_COUNT_FILTER_BETA_0;
  transferBytes[1] = OPEN_0;
  transferBytes[2] = ALP_LTA_BETA_LP1;
  transferBytes[3] = ALP_LTA_BETA_LP2;
  transferBytes[4] = ALP_SETUP_0;
  transferBytes[5] = ALP_SETUP_1;
  transferBytes[6] = ALP_TX_ENABLE_0;
  transferBytes[7] = ALP_TX_ENABLE_1;

  /* Change the Settings Version Numbers */
  /* Memory Map Position 0x74 - 0x75 */
  transferBytes[8] = MINOR_VERSION;
  transferBytes[9] = MAJOR_VERSION;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_ALP_COUNT_FILTER_BETA, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 10, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the Gesture Settings */
  /* Memory Map Position 0x80 - 0x8F */
  transferBytes[0] = GESTURE_ENABLE_0;
  transferBytes[1] = GESTURE_ENABLE_1;
  transferBytes[2] = TAP_TIME_0;
  transferBytes[3] = TAP_TIME_1;
  transferBytes[4] = TAP_DISTANCE_0;
  transferBytes[5] = TAP_DISTANCE_1;
  transferBytes[6] = HOLD_TIME_0;
  transferBytes[7] = HOLD_TIME_1;
  transferBytes[8] = SWIPE_TIME_0;
  transferBytes[9] = SWIPE_TIME_1;
  transferBytes[10] = SWIPE_X_DISTANCE_0;
  transferBytes[11] = SWIPE_X_DISTANCE_1;
  transferBytes[12] = SWIPE_Y_DISTANCE_0;
  transferBytes[13] = SWIPE_Y_DISTANCE_1;
  transferBytes[14] = SWIPE_ANGLE_0;
  transferBytes[15] = GESTURE_OPEN_0;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_GESTURE_ENABLE, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 16, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the RxTx Mapping */
  /* Memory Map Position 0x90 - 0x9C */
  transferBytes[0] = RX_TX_MAP_0;
  transferBytes[1] = RX_TX_MAP_1;
  transferBytes[2] = RX_TX_MAP_2;
  transferBytes[3] = RX_TX_MAP_3;
  transferBytes[4] = RX_TX_MAP_4;
  transferBytes[5] = RX_TX_MAP_5;
  transferBytes[6] = RX_TX_MAP_6;
  transferBytes[7] = RX_TX_MAP_7;
  transferBytes[8] = RX_TX_MAP_8;
  transferBytes[9] = RX_TX_MAP_9;
  transferBytes[10] = RX_TX_MAP_10;
  transferBytes[11] = RX_TX_MAP_11;
  transferBytes[12] = RX_TX_MAP_12;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_RXTX_MAPPING_1_0, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 13, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the Allocation of channels into cycles 0-9 */
  /* Memory Map Position 0xA0 - 0xBD */
  transferBytes[0] = PLACEHOLDER_0;
  transferBytes[1] = CH_1_CYCLE_0;
  transferBytes[2] = CH_2_CYCLE_0;
  transferBytes[3] = PLACEHOLDER_1;
  transferBytes[4] = CH_1_CYCLE_1;
  transferBytes[5] = CH_2_CYCLE_1;
  transferBytes[6] = PLACEHOLDER_2;
  transferBytes[7] = CH_1_CYCLE_2;
  transferBytes[8] = CH_2_CYCLE_2;
  transferBytes[9] = PLACEHOLDER_3;
  transferBytes[10] = CH_1_CYCLE_3;
  transferBytes[11] = CH_2_CYCLE_3;
  transferBytes[12] = PLACEHOLDER_4;
  transferBytes[13] = CH_1_CYCLE_4;
  transferBytes[14] = CH_2_CYCLE_4;
  transferBytes[15] = PLACEHOLDER_5;
  transferBytes[16] = CH_1_CYCLE_5;
  transferBytes[17] = CH_2_CYCLE_5;
  transferBytes[18] = PLACEHOLDER_6;
  transferBytes[19] = CH_1_CYCLE_6;
  transferBytes[20] = CH_2_CYCLE_6;
  transferBytes[21] = PLACEHOLDER_7;
  transferBytes[22] = CH_1_CYCLE_7;
  transferBytes[23] = CH_2_CYCLE_7;
  transferBytes[24] = PLACEHOLDER_8;
  transferBytes[25] = CH_1_CYCLE_8;
  transferBytes[26] = CH_2_CYCLE_8;
  transferBytes[27] = PLACEHOLDER_9;
  transferBytes[28] = CH_1_CYCLE_9;
  transferBytes[29] = CH_2_CYCLE_9;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_CYCLE_SETUP_0_9, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 30, HAL_MAX_DELAY);
  ReadyFlag = 0;
  /* Change the Allocation of channels into cycles 10-17 */
  /* Memory Map Position 0xB0 - 0xCA */
  transferBytes[0] = PLACEHOLDER_10;
  transferBytes[1] = CH_1_CYCLE_10;
  transferBytes[2] = CH_2_CYCLE_10;
  transferBytes[3] = PLACEHOLDER_11;
  transferBytes[4] = CH_1_CYCLE_11;
  transferBytes[5] = CH_2_CYCLE_11;
  transferBytes[6] = PLACEHOLDER_12;
  transferBytes[7] = CH_1_CYCLE_12;
  transferBytes[8] = CH_2_CYCLE_12;
  transferBytes[9] = PLACEHOLDER_13;
  transferBytes[10] = CH_1_CYCLE_13;
  transferBytes[11] = CH_2_CYCLE_13;
  transferBytes[12] = PLACEHOLDER_14;
  transferBytes[13] = CH_1_CYCLE_14;
  transferBytes[14] = CH_2_CYCLE_14;
  transferBytes[15] = PLACEHOLDER_15;
  transferBytes[16] = CH_1_CYCLE_15;
  transferBytes[17] = CH_2_CYCLE_15;
  transferBytes[18] = PLACEHOLDER_16;
  transferBytes[19] = CH_1_CYCLE_16;
  transferBytes[20] = CH_2_CYCLE_16;
  transferBytes[21] = PLACEHOLDER_17;
  transferBytes[22] = CH_1_CYCLE_17;
  transferBytes[23] = CH_2_CYCLE_17;
  waitForReady();
  HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1),IQS7211A_MM_CYCLE_SETUP_10_17, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 24, HAL_MAX_DELAY);
  ReadyFlag = 0;
}

void setStreamMode()
{
	uint8_t transferBytes[2];
	waitForReady();
	HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
	transferBytes[1] &= ~(EVENT_MODE_BIT);
	waitForReady();
	HAL_I2C_Mem_Write(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_CONFIG_SETTINGS, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 2, HAL_MAX_DELAY);
	ReadyFlag = 0;
}



void Touchpad(){
	if(ReadyFlag == 1){
		ReadyFlag = 0;
		uint8_t Gesture = 0;
		uint8_t xCoordLow = 0;
		uint8_t xCoordHigh = 0;
		uint8_t yCoordLow = 0;
		uint8_t yCoordHigh = 0;
		uint8_t RelativeXLow = 0;
		uint8_t RelativeXHigh = 0;
		uint8_t RelativeYLow = 0;
		uint8_t RelativeYHigh = 0;

		// Max X roughly 1780, max Y roughly 727
		uint16_t xCoord = 0;
		uint16_t yCoord = 0;
		uint16_t relativeX = 0;
		uint16_t relativeY = 0;


		uint8_t transferBytes[10];
		HAL_I2C_Mem_Read(&hi2c1, (DeviceAddress<<1), IQS7211A_MM_GESTURES, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&transferBytes, 10, HAL_MAX_DELAY);
		Gesture = transferBytes[0];
		RelativeXLow = transferBytes[2];
		RelativeXHigh = transferBytes[3];
		RelativeYLow = transferBytes[4];
		RelativeYHigh = transferBytes[5];
		xCoordLow = transferBytes[6];
		xCoordHigh = transferBytes[7];
		yCoordLow = transferBytes[8];
		yCoordHigh = transferBytes[9];


		xCoord = (uint16_t)(xCoordLow);
		xCoord |= (uint16_t)(xCoordHigh<<8);
		yCoord = (uint16_t)(yCoordLow);
		yCoord |= (uint16_t)(yCoordHigh<<8);
		relativeX = (uint16_t)(RelativeXLow);
		relativeX |= (uint16_t)(RelativeXHigh<<8);
		relativeY = (uint16_t)(RelativeYLow);
		relativeY |= (uint16_t)(RelativeYHigh<<8);


		yCoord = yCoord *512/723;
		if (yCoord > 512){
			yCoord = 512;
		}


		if ((xCoord != 65535) && (yCoord!= 65535)){
			if (mode == 0){
				if(OnState == 1){
				if (((relativeX < 50) && (relativeX > 0)) || ((relativeX > 65485) && (relativeX < 65535))){
					StateSlide = 0;
					StateSlide = (((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + ((SystemState[7] - 48)));
					if (relativeX > 65485){
						if(((65535-relativeX)/3) < 1){
							if((xPrev - (xCoord/4)) < 4){
								StateSlide = StateSlide - (xPrev - (xCoord/4));
								xPrev = (xCoord*512)/1500;
							}
						}

						else{
						StateSlide = StateSlide - ((65535-relativeX)*512)/1500;
						xPrev = (xCoord*512)/1500;
						}
					}
					else{
						if((relativeX/3) < 1){
							if(((xCoord/3)- xPrev) < 3){
								StateSlide = StateSlide + ((xCoord/3) - xPrev);
								xPrev = (xCoord*512)/1550;
						}
							}


						else{
							StateSlide = StateSlide + (relativeX*512)/1500;
							xPrev = (xCoord*512)/1550;
						}
					}

					if(StateSlide > 512){
						StateSlide = 512;
					}
					if(StateSlide < 1){
						StateSlide = 1;
					}

					if(OnState == 1){
						SystemState[5] = 48 + (StateSlide / 100);
						SystemState[6] = 48 + ((StateSlide % 100) / 10);
						SystemState[7] = 48 + (((StateSlide % 100) % 10));


						SystemStateTemp[5] = 48 + (StateSlide / 100);
						SystemStateTemp[6] = 48 + ((StateSlide % 100) / 10);
						SystemStateTemp[7] = 48 + (((StateSlide % 100) % 10));
					}

				}
				}
				if (Gesture & 1<<1){
					if((HAL_GetTick() - LastTapHold) > 2000){
						middle_button = 1;
						LastTapHold = HAL_GetTick();
					}

				}
			}

			if(mode == 1){
				if(OnState == 1){
					if (((relativeX < 50) && (relativeX > 0)) || ((relativeX > 65485) && (relativeX < 65535))){
						StateSlide = 0;
						StateSlide = (((SystemState[5] - 48) * 100) + ((SystemState[6] - 48) * 10) + ((SystemState[7] - 48)));
						if (relativeX > 65485){
							if(((65535-relativeX)/3) < 1){
								if((xPrev - (xCoord/4)) < 4){
									StateSlide = StateSlide - (xPrev - (xCoord/4));
									xPrev = (xCoord*512)/1500;
								}
							}

							else{
							StateSlide = StateSlide - ((65535-relativeX)*512)/1500;
							xPrev = (xCoord*512)/1500;
							}
						}
						else{
							if((relativeX/3) < 1){
								if(((xCoord/3)- xPrev) < 3){
									StateSlide = StateSlide + ((xCoord/3) - xPrev);
									xPrev = (xCoord*512)/1550;
							}
								}


							else{
								StateSlide = StateSlide + (relativeX*512)/1500;
								xPrev = (xCoord*512)/1550;
							}
						}

						if(StateSlide > 512){
							StateSlide = 512;
						}
						if(StateSlide < 1){
							StateSlide = 1;
						}

						if(OnState == 1){
							SystemState[5] = 48 + (StateSlide / 100);
							SystemState[6] = 48 + ((StateSlide % 100) / 10);
							SystemState[7] = 48 + (((StateSlide % 100) % 10));


							SystemStateTemp[5] = 48 + (StateSlide / 100);
							SystemStateTemp[6] = 48 + ((StateSlide % 100) / 10);
							SystemStateTemp[7] = 48 + (((StateSlide % 100) % 10));
						}

					}
				}
				if (Gesture & 1){
					right_button = 1;
				}
				if (Gesture & 1<<1){
					if((HAL_GetTick() - LastTapHold) > 2000){
						middle_button = 1;
						LastTapHold = HAL_GetTick();
					}
				}
			}
			if(mode == 2){
				if (Gesture & 1<<1){
					if((HAL_GetTick() - LastTapHold) > 2000){
						middle_button = 1;
						LastTapHold = HAL_GetTick();
					}
				}

					if(xCoord < 593){
						uint16_t RedIntensity = yCoord;
						if(OnState == 1){
							SystemState[5] = 48 + (RedIntensity / 100);
							SystemState[6] = 48 + ((RedIntensity % 100) / 10);
							SystemState[7] = 48 + (((RedIntensity % 100) % 10));


							SystemStateMood[5] = 48 + (RedIntensity / 100);
							SystemStateMood[6] = 48 + ((RedIntensity % 100) / 10);
							SystemStateMood[7] = 48 + (((RedIntensity % 100) % 10));
						}
					}
					if((xCoord >= 593) && (xCoord < 1187)){
						uint16_t GreenIntensity = yCoord;
						if(OnState == 1){
							SystemState[9] = 48 + (GreenIntensity / 100);
							SystemState[10] = 48 + ((GreenIntensity % 100) / 10);
							SystemState[11] = 48 + (((GreenIntensity % 100) % 10));

							SystemStateMood[9] = 48 + (GreenIntensity / 100);
							SystemStateMood[10] = 48 + ((GreenIntensity % 100) / 10);
							SystemStateMood[11] = 48 + (((GreenIntensity % 100) % 10));
						}
					}
					if(xCoord >= 1187){
						uint16_t BlueIntensity = yCoord;
						if(OnState == 1){
							SystemState[13] = 48 + (BlueIntensity / 100);
							SystemState[14] = 48 + ((BlueIntensity % 100) / 10);
							SystemState[15] = 48 + (((BlueIntensity % 100) % 10));

							SystemStateMood[13] = 48 + (BlueIntensity / 100);
							SystemStateMood[14] = 48 + ((BlueIntensity % 100) / 10);
							SystemStateMood[15] = 48 + (((BlueIntensity % 100) % 10));
						}
					}


			}

		}

	}

}


