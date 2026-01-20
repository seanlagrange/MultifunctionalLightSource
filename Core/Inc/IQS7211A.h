/*
 * IQS7211A.h
 *
 *  Created on: Apr 28, 2023
 *      Author: 23551127
 */

#ifndef INC_IQS7211A_H_
#define INC_IQS7211A_H_

 // Include Files

 // Type Definitions.
 /* Infoflags - address 0x10 - Read Only */


 void initialise();
 void begin();

 void ReadProductNumber();
 void SoftReset();
 int checkReset();
 void AckReset();
 uint8_t getSoftwareMajorNum();
 uint8_t getSoftwareMinorNum();
 void TP_ReATI();
 void Touchpad();
 void setStreamMode();
 void writeMM();
 void disableCommsReqEn();
 void enableGestureEvent();
 void enableTPEvent();
 void FlipY();

 //Device Info
 #define IQS7211A_PRODUCT_NUM            0x02FB
 #define MAJOR_VERSION_NUM	        0x01
 #define MINOR_VERSION_NUM	        0x00
 #define BUILD_NUM			0xC506F297

 // Info Flags Byte Bits.
 #define ATI_ERROR_BIT		        0x08
 #define REATI_OCCURED_BIT		0x10
 #define ALP_ATI_ERROR_BIT               0x20
 #define ALP_REATI_OCCURRED_BIT		0x40
 #define SHOW_RESET_BIT		        0x80

 // Utility Bits
 #define ACK_RESET_BIT		        0x80
 #define SW_RESET_BIT		        0x02
 #define TP_REATI_BIT                    0x20
 #define EVENT_MODE_BIT                  0x01
 #define GESTURE_EVENT_BIT               0x02
 #define TP_EVENT_BIT                    0x04
 #define COMMS_REQ_EN_BIT                0x10


 #define FINGER_1                         1
 #define FINGER_2                         2

#define IQS7211A_MM_PROD_NUM                    0x00
#define IQS7211A_MM_MAJOR_VERSION_NUM           0x01
#define IQS7211A_MM_MINOR_VERSION_NUM           0x02
#define IQS7211A_MM_INFOFLAGS                   0x10
#define IQS7211A_MM_GESTURES                    0x11
#define IQS7211A_MM_RELATIVE_X                  0x12
#define IQS7211A_MM_RELATIVE_Y                  0x13
#define IQS7211A_MM_FINGER_1_X                  0x14
#define IQS7211A_MM_FINGER_1_Y                  0x15
#define IQS7211A_MM_FINGER_1_TOUCH_STRENGTH     0x16
#define IQS7211A_MM_FINGER_1_AREA               0x17
#define IQS7211A_MM_FINGER_2_X                  0x18
#define IQS7211A_MM_FINGER_2_Y                  0x19
#define IQS7211A_MM_FINGER_2_TOUCH_STRENGTH     0x1A
#define IQS7211A_MM_FINGER_2_AREA               0x1B

#define IQS7211A_MM_TOUCH_STATUS_ROW0           0x20
#define IQS7211A_MM_TOUCH_STATUS_ROW1           0x21
#define IQS7211A_MM_TOUCH_STATUS_ROW2           0x22
#define IQS7211A_MM_ALP_CH_COUNT                0x23
#define IQS7211A_MM_ALP_CH_LTA                  0x24
#define IQS7211A_MM_ALP_COUNT_A                 0x25
#define IQS7211A_MM_ALP_COUNT_B                 0x26

/* Trackpad Settings 0x30 - 0x35 */
#define IQS7211A_MM_TP_ATI_MIR                  0x30
#define IQS7211A_MM_TP_PCC_DIV                  0x31
#define IQS7211A_MM_TP_ATI_TARGET               0x32
#define IQS7211A_MM_TP_REF_DRIFT_LIMIT          0x33
#define IQS7211A_MM_TP_MIN_CT_ATI_VALUE         0x34
#define IQS7211A_MM_TP_ATI_RETRY_TIME           0x35

/* ALP Channel Settings 0x36 - 0x3B */
#define IQS7211A_MM_ALP_ATI_MIR                 0x36
#define IQS7211A_MM_ALP_PCC_DIV                 0x37
#define IQS7211A_MM_ALP_ATI_TARGET              0x38
#define IQS7211A_MM_ALP_LTA_DRIFT_LIMIT         0x39
#define IQS7211A_MM_ALP_PCC_A                   0x3A
#define IQS7211A_MM_ALP_PCC_B                   0x3B

/* Report rates and timeouts 0x40 - 0x4A */
#define IQS7211A_MM_ACTIVE_MODE_RR              0x40
#define IQS7211A_MM_IDLE_TOUCH_MODE_RR          0x41
#define IQS7211A_MM_IDLE_MODE_RR                0x42
#define IQS7211A_MM_LP1_MODE_RR                 0x43
#define IQS7211A_MM_LP2_MODE_RR                 0x44
#define IQS7211A_MM_ACTIVE_MODE_TIMEOUT         0x45
#define IQS7211A_MM_IDLE_TOUCH_MODE_TIMEOUT     0x46
#define IQS7211A_MM_IDLE_MODE_TIMEOUT           0x47
#define IQS7211A_MM_LP1_MODE_TIMEOUT            0x48
#define IQS7211A_MM_REF_UPDATE_TIME             0x49
#define IQS7211A_MM_RDY_TIMEOUT                 0x4A

/* System Control and Hardware Settings 0x50 - 0xA0 */
#define IQS7211A_MM_SYSTEM_CONTROL              0x50
#define IQS7211A_MM_CONFIG_SETTINGS             0x51
#define IQS7211A_MM_OTHER_SETTINGS              0x52
#define IQS7211A_MM_TP_TOUCH_THRESHOLD          0x53
#define IQS7211A_MM_ALP_PROX_THRESHOLD          0x54
#define IQS7211A_MM_ALP_TOUCH_THRESHOLD         0x55
#define IQS7211A_MM_ALP_PROX_DEBOUNCE           0x56
#define IQS7211A_MM_ALP_TOUCH_DEBOUNCE          0x57
#define IQS7211A_MM_TP_CONVERSION_FREQ          0x58
#define IQS7211A_MM_ALP_CONVERSION_FREQ         0x59
#define IQS7211A_MM_HW_SETTINGS                 0x5A


#define IQS7211A_MM_TP_SETTINGS_0               0x60
#define IQS7211A_MM_TP_SETTINGS_1               0x61
#define IQS7211A_MM_X_RESOLUTION                0x62
#define IQS7211A_MM_Y_RESOLUTION                0x63
#define IQS7211A_MM_XY_DYN_FILTER_BOTTOM_SPEED  0x64
#define IQS7211A_MM_XY_DYN_FILTER_TOP_SPEED     0x65
#define IQS7211A_MM_XY_DYN_FILTER_BOTSTAT_BETA  0x66
#define IQS7211A_MM_TRAVEL_THRESH_FING_SPLIT    0x67
#define IQS7211A_MM_X_TRIM                      0x68
#define IQS7211A_MM_Y_TRIM                      0x69

#define IQS7211A_MM_ALP_COUNT_FILTER_BETA       0x70
#define IQS7211A_MM_ALP_LTA_LP_BETA             0x71
#define IQS7211A_MM_ALP_SETUP                   0x72
#define IQS7211A_MM_ALP_TX_ENABLE               0x73
#define IQS7211A_MM_SETTINGS_VERSION            0x74

#define IQS7211A_MM_GESTURE_ENABLE              0x80
#define IQS7211A_MM_TAP_TIME                    0x81
#define IQS7211A_MM_TAP_DISTANCE                0x82
#define IQS7211A_MM_HOLD_TIME                   0x83
#define IQS7211A_MM_SWIPE_INIT_TIME             0x84
#define IQS7211A_MM_SWIPE_INIT_X_DISTANCE       0x85
#define IQS7211A_MM_SWIPE_INIT_Y_DISTANCE       0x86
#define IQS7211A_MM_SWIPE_ANGLE                 0x87

#define IQS7211A_MM_RXTX_MAPPING_1_0            0x90
#define IQS7211A_MM_RXTX_MAPPING_3_2            0x91
#define IQS7211A_MM_RXTX_MAPPING_5_4            0x92
#define IQS7211A_MM_RXTX_MAPPING_7_6            0x93
#define IQS7211A_MM_RXTX_MAPPING_9_8            0x94
#define IQS7211A_MM_RXTX_MAPPING_11_10          0x95
#define IQS7211A_MM_RXTX_MAPPING_NA_12          0x96

#define IQS7211A_MM_CYCLE_SETUP_0_9             0xA0
#define IQS7211A_MM_CYCLE_SETUP_10_17           0xB0

/* Extended adressing options 0xE0 - 0xE3 */
#define IQS7211A_MM_TRACKPAD_COUNT_VALUES       0xE0
#define IQS7211A_MM_TRACKPAD_REF_VALUES         0xE1
#define IQS7211A_MM_TRACKPAD_DELTA_VALUES       0xE2
#define IQS7211A_MM_TRACKPAD_PCC_VALUES         0xE3

#define IQS7211A_MM_FORCE_COMMS                 0xFF

#define TP_ATI_MULTIPLIERS_DIVIDERS_0            0xE1
#define TP_ATI_MULTIPLIERS_DIVIDERS_1            0x33
#define TP_COMPENSATION_DIV_0                    0x0C
#define TP_COMPENSATION_DIV_1                    0x00
#define TP_ATI_TARGET_0                          0x2C
#define TP_ATI_TARGET_1                          0x01
#define TP_REF_DRIFT_LIMIT_0                     0x32
#define TP_REF_DRIFT_LIMIT_1                     0x00
#define TP_MIN_COUNT_REATI_0                     0x32
#define TP_MIN_COUNT_REATI_1                     0x00
#define REATI_RETRY_TIME_0                       0x05
#define REATI_RETRY_TIME_1                       0x00
#define ALP_ATI_MULTIPLIERS_DIVIDERS_0           0x23
#define ALP_ATI_MULTIPLIERS_DIVIDERS_1           0x02
#define ALP_COMPENSATION_DIV_0                   0x02
#define ALP_COMPENSATION_DIV_1                   0x00
#define ALP_ATI_TARGET_0                         0xC8
#define ALP_ATI_TARGET_1                         0x00
#define ALP_LTA_DRIFT_LIMIT_0                    0x14
#define ALP_LTA_DRIFT_LIMIT_1                    0x00

/* Change the ALP ATI Compensation */
/* Memory Map Position 0x3A - 0x3B */
#define ALP_COMPENSATION_A_0                     0xE8
#define ALP_COMPENSATION_A_1                     0x01
#define ALP_COMPENSATION_B_0                     0xD3
#define ALP_COMPENSATION_B_1                     0x01

/* Change the Report Rates and Timing */
/* Memory Map Position 0x40 - 0x4A */
#define ACTIVE_MODE_REPORT_RATE_0                0x0A
#define ACTIVE_MODE_REPORT_RATE_1                0x00
#define IDLE_TOUCH_MODE_REPORT_RATE_0            0x32
#define IDLE_TOUCH_MODE_REPORT_RATE_1            0x00
#define IDLE_MODE_REPORT_RATE_0                  0x32
#define IDLE_MODE_REPORT_RATE_1                  0x00
#define LP1_MODE_REPORT_RATE_0                   0x50
#define LP1_MODE_REPORT_RATE_1                   0x00
#define LP2_MODE_REPORT_RATE_0                   0xA0
#define LP2_MODE_REPORT_RATE_1                   0x00
#define ACTIVE_MODE_TIMEOUT_0                    0x0A
#define ACTIVE_MODE_TIMEOUT_1                    0x00
#define IDLE_TOUCH_MODE_TIMEOUT_0                0x3C
#define IDLE_TOUCH_MODE_TIMEOUT_1                0x00
#define IDLE_MODE_TIMEOUT_0                      0x14
#define IDLE_MODE_TIMEOUT_1                      0x00
#define LP1_MODE_TIMEOUT_0                       0x0A
#define LP1_MODE_TIMEOUT_1                       0x00
#define REF_UPDATE_TIME_0                        0x08
#define REF_UPDATE_TIME_1                        0x00
#define I2C_TIMEOUT_0                            0x64
#define I2C_TIMEOUT_1                            0x00

/* Change the System Settings */
/* Memory Map Position 0x50 - 0x5B */
#define SYSTEM_CONTROL_0                         0x00
#define SYSTEM_CONTROL_1                         0x00
#define CONFIG_SETTINGS0                         0x3C
#define CONFIG_SETTINGS1                         0x06
#define OTHER_SETTINGS_0                         0x20
#define OTHER_SETTINGS_1                         0xFF
#define TRACKPAD_TOUCH_SET_THRESHOLD             0x32
#define TRACKPAD_TOUCH_CLEAR_THRESHOLD           0x14
#define ALP_THRESHOLD_0                          0x08
#define ALP_THRESHOLD_1                          0x00
#define OPEN_0_0                                 0xFF
#define OPEN_0_1                                 0xFF
#define ALP_SET_DEBOUNCE                         0x04
#define ALP_CLEAR_DEBOUNCE                       0x04
#define OPEN_1_0                                 0xFF
#define OPEN_1_1                                 0xFF
#define TP_CONVERSION_FREQUENCY_UP_PASS_LENGTH   0x02
#define TP_CONVERSION_FREQUENCY_FRACTION_VALUE   0x1A
#define ALP_CONVERSION_FREQUENCY_UP_PASS_LENGTH  0x02
#define ALP_CONVERSION_FREQUENCY_FRACTION_VALUE  0x1A
#define TRACKPAD_HARDWARE_SETTINGS_0             0x01
#define TRACKPAD_HARDWARE_SETTINGS_1             0x8D
#define ALP_HARDWARE_SETTINGS_0                  0x65
#define ALP_HARDWARE_SETTINGS_1                  0x9D

/* Change the Trackpad Settings */
/* Memory Map Position 0x60 - 0x69 */
#define TRACKPAD_SETTINGS_0_0                    0x28
#define TRACKPAD_SETTINGS_0_1                    0x08
#define TRACKPAD_SETTINGS_1_0                    0x04
#define TRACKPAD_SETTINGS_1_1                    0x02
#define X_RESOLUTION_0                           0x00
#define X_RESOLUTION_1                           0x07
#define Y_RESOLUTION_0                           0x00
#define Y_RESOLUTION_1                           0x03
#define XY_DYNAMIC_FILTER_BOTTOM_SPEED_0         0x06
#define XY_DYNAMIC_FILTER_BOTTOM_SPEED_1         0x00
#define XY_DYNAMIC_FILTER_TOP_SPEED_0            0x7C
#define XY_DYNAMIC_FILTER_TOP_SPEED_1            0x00
#define XY_DYNAMIC_FILTER_BOTTOM_BETA            0x07
#define XY_DYNAMIC_FILTER_STATIC_FILTER_BETA     0x80
#define STATIONARY_TOUCH_MOV_THRESHOLD           0x14
#define FINGER_SPLIT_FACTOR                      0x03
#define X_TRIM_VALUE_0                           0x14
#define X_TRIM_VALUE_1                           0x00
#define Y_TRIM_VALUE_0                           0x14
#define Y_TRIM_VALUE_1                           0x00

/* Change the ALP Settings */
/* Memory Map Position 0x70 - 0x73 */
#define ALP_COUNT_FILTER_BETA_0                  0xB4
#define OPEN_0                                   0x00
#define ALP_LTA_BETA_LP1                         0x06
#define ALP_LTA_BETA_LP2                         0x04
#define ALP_SETUP_0                              0xAA
#define ALP_SETUP_1                              0x03
#define ALP_TX_ENABLE_0                          0x00
#define ALP_TX_ENABLE_1                          0x0F

/* Change the Settings Version Numbers */
/* Memory Map Position 0x74 - 0x74 */
#define MINOR_VERSION                            0x00
#define MAJOR_VERSION                            0x00

/* Change the Gesture Settings */
/* Memory Map Position 0x80 - 0x87 */
#define GESTURE_ENABLE_0                         0x3F
#define GESTURE_ENABLE_1                         0x0F
#define TAP_TIME_0                               0x96
#define TAP_TIME_1                               0x00
#define TAP_DISTANCE_0                           0x32
#define TAP_DISTANCE_1                           0x00
#define HOLD_TIME_0                              0x2C
#define HOLD_TIME_1                              0x01
#define SWIPE_TIME_0                             0x96
#define SWIPE_TIME_1                             0x00
#define SWIPE_X_DISTANCE_0                       0xC8
#define SWIPE_X_DISTANCE_1                       0x00
#define SWIPE_Y_DISTANCE_0                       0xC8
#define SWIPE_Y_DISTANCE_1                       0x00
#define SWIPE_ANGLE_0                            0x17
#define GESTURE_OPEN_0                           0x00

/* Change the RxTx Mapping */
/* Memory Map Position 0x90 - 0x96 */
#define RX_TX_MAP_0                              0x07
#define RX_TX_MAP_1                              0x06
#define RX_TX_MAP_2                              0x05
#define RX_TX_MAP_3                              0x04
#define RX_TX_MAP_4                              0x03
#define RX_TX_MAP_5                              0x02
#define RX_TX_MAP_6                              0x01
#define RX_TX_MAP_7                              0x00
#define RX_TX_MAP_8                              0x08
#define RX_TX_MAP_9                              0x09
#define RX_TX_MAP_10                             0x0A
#define RX_TX_MAP_11                             0x0B
#define RX_TX_MAP_12                             0x00

/* Change the Allocation of channels into cycles 0-9 */
/* Memory Map Position 0xA0 - 0xAE */
#define PLACEHOLDER_0                            0x05
#define CH_1_CYCLE_0                             0x04
#define CH_2_CYCLE_0                             0x00
#define PLACEHOLDER_1                            0x05
#define CH_1_CYCLE_1                             0x05
#define CH_2_CYCLE_1                             0x01
#define PLACEHOLDER_2                            0x05
#define CH_1_CYCLE_2                             0x06
#define CH_2_CYCLE_2                             0x02
#define PLACEHOLDER_3                            0x05
#define CH_1_CYCLE_3                             0x07
#define CH_2_CYCLE_3                             0x03
#define PLACEHOLDER_4                            0x05
#define CH_1_CYCLE_4                             0x0C
#define CH_2_CYCLE_4                             0x08
#define PLACEHOLDER_5                            0x05
#define CH_1_CYCLE_5                             0x0D
#define CH_2_CYCLE_5                             0x09
#define PLACEHOLDER_6                            0x05
#define CH_1_CYCLE_6                             0x0E
#define CH_2_CYCLE_6                             0x0A
#define PLACEHOLDER_7                            0x05
#define CH_1_CYCLE_7                             0x0F
#define CH_2_CYCLE_7                             0x0B
#define PLACEHOLDER_8                            0x05
#define CH_1_CYCLE_8                             0x14
#define CH_2_CYCLE_8                             0x10
#define PLACEHOLDER_9                            0x05
#define CH_1_CYCLE_9                             0x15
#define CH_2_CYCLE_9                             0x11

/* Change the Allocation of channels into cycles 10-17 */
/* Memory Map Position 0xB0 - 0xBB */
#define PLACEHOLDER_10                           0x05
#define CH_1_CYCLE_10                            0x16
#define CH_2_CYCLE_10                            0x12
#define PLACEHOLDER_11                           0x05
#define CH_1_CYCLE_11                            0x17
#define CH_2_CYCLE_11                            0x13
#define PLACEHOLDER_12                           0x05
#define CH_1_CYCLE_12                            0x1C
#define CH_2_CYCLE_12                            0x18
#define PLACEHOLDER_13                           0x05
#define CH_1_CYCLE_13                            0x1D
#define CH_2_CYCLE_13                            0x19
#define PLACEHOLDER_14                           0x05
#define CH_1_CYCLE_14                            0x1E
#define CH_2_CYCLE_14                            0x1A
#define PLACEHOLDER_15                           0x05
#define CH_1_CYCLE_15                            0x1F
#define CH_2_CYCLE_15                            0x1B
#define PLACEHOLDER_16                           0x05
#define CH_1_CYCLE_16                            0xFF
#define CH_2_CYCLE_16                            0xFF
#define PLACEHOLDER_17                           0x05
#define CH_1_CYCLE_17                            0xFF
#define CH_2_CYCLE_17                            0xFF



#endif /* INC_IQS7211A_H_ */
