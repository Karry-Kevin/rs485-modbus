/********************************** (C) COPYRIGHT
 ******************************** File Name          : peripheral.C Author : WCH
 * Version            : V1.0
 * Date               : 2022/03/18
 * Description        :
 *外设从机多连接应用程序，初始化广播连接参数，然后广播，连接主机后，
 *                      请求更新连接参数，通过自定义服务传输数据
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*********************************************************************
 * INCLUDES
 */
#include "CONFIG.h"
#include "devinfoservice.h"
#include "gattprofile.h"
#include "multiPeripheral.h"
#include "ota.h"
#include "OTAprofile.h"
#include "util.h"

/*********************************************************************
 * MACROS
 */

/*********************************************************************
 * CONSTANTS
 */

// How often to perform periodic event
#define SBP_PERIODIC_EVT_PERIOD 1600

// How often to perform read rssi event
#define SBP_READ_RSSI_EVT_PERIOD 3200

// Parameter update delay
#define SBP_PARAM_UPDATE_DELAY 6400

// PHY update delay
#define SBP_PHY_UPDATE_DELAY 3200

// What is the advertising interval when device is discoverable (units of 625us,
// 80=50ms)
#define DEFAULT_ADVERTISING_INTERVAL 80

// Limited discoverable mode advertises for 30.72s, and then stops
// General discoverable mode advertises indefinitely
#define DEFAULT_DISCOVERABLE_MODE GAP_ADTYPE_FLAGS_GENERAL

// Minimum connection interval (units of 1.25ms, 20=25ms)
#define DEFAULT_DESIRED_MIN_CONN_INTERVAL 20

// Maximum connection interval (units of 1.25ms, 100=125ms)
#define DEFAULT_DESIRED_MAX_CONN_INTERVAL 100

// Slave latency to use parameter update
#define DEFAULT_DESIRED_SLAVE_LATENCY 0

// Supervision timeout value (units of 10ms, 100=1s)
#define DEFAULT_DESIRED_CONN_TIMEOUT 100

// Company Identifier: WCH
#define WCH_COMPANY_ID 0x07D7

/*********************************************************************
 * TYPEDEFS
 */

/*********************************************************************
 * GLOBAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL VARIABLES
 */

/*********************************************************************
 * EXTERNAL FUNCTIONS
 */

/*********************************************************************
 * LOCAL VARIABLES
 */
static uint8_t Peripheral_TaskID =
    INVALID_TASK_ID;  // Task ID for internal task/event processing

// GAP - SCAN RSP data (max size = 31 bytes)
static uint8_t scanRspData[] = {

    // complete name
    11,  // length of this data
    GAP_ADTYPE_LOCAL_NAME_COMPLETE, 'A', 'i', 'r', ' ', 'H', 'e', 'a', 't', 'e',
    'r',
    // connection interval range
    0x05,  // length of this data
    GAP_ADTYPE_SLAVE_CONN_INTERVAL_RANGE,
    LO_UINT16(DEFAULT_DESIRED_MIN_CONN_INTERVAL),  // 100ms
    HI_UINT16(DEFAULT_DESIRED_MIN_CONN_INTERVAL),
    LO_UINT16(DEFAULT_DESIRED_MAX_CONN_INTERVAL),  // 1s
    HI_UINT16(DEFAULT_DESIRED_MAX_CONN_INTERVAL),

    // Tx power level
    0x02,  // length of this data
    GAP_ADTYPE_POWER_LEVEL,
    0  // 0dBm
};

// GAP - Advertisement data (max size = 31 bytes, though this is
// best kept short to conserve power while advertising)
static uint8_t advertData[] = {

    // Flags; this sets the device to use limited discoverable
    // mode (advertises for 30 seconds at a time) instead of general
    // discoverable mode (advertises indefinitely)
    0x02,  // length of this data
    GAP_ADTYPE_FLAGS,
    DEFAULT_DISCOVERABLE_MODE | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED,

    // service UUID, to notify central devices what services are included
    // in this peripheral
    0x03,                   // length of this data
    GAP_ADTYPE_16BIT_MORE,  // some of the UUID's, but not all
    LO_UINT16(SIMPLEPROFILE_SERV_UUID), HI_UINT16(SIMPLEPROFILE_SERV_UUID)};

// GAP GATT Attributes
static uint8_t attDeviceName[GAP_DEVICE_NAME_LEN] = "Air Heater123";

// Connection item list
static peripheralConnItem_t peripheralConnList[PERIPHERAL_MAX_CONNECTION];

static uint16_t peripheralMTU = ATT_MTU_SIZE;

extern u8 ble_conn_flag;

/* OTA communication frame */
OTA_IAP_CMD_t iap_rec_data;

/* OTA analysis results */
uint32_t OpParaDataLen = 0;
uint32_t OpAdd = 0;
uint16_t block_buf_len = 0;
uint32_t prom_addr = 0;

/* Flash data temporary storage */
__attribute__((aligned(8))) uint8_t block_buf[512];

/* IMAGE jump function address definition */
typedef int (*pImageTaskFn)(void);
pImageTaskFn user_image_tasks;

/* Flash erase */
uint32_t EraseAdd = 0;       // Removal address
uint32_t EraseBlockNum = 0;  // Number of blocks that need to be erased
uint32_t EraseBlockCnt = 0;  // Scratching block count

/* FLASH verification status */
uint8_t VerifyStatus = 0;
void OTA_IAPReadDataComplete(unsigned char index);
void OTA_IAPWriteData(unsigned char index, unsigned char *p_data,
                      unsigned char w_len);
void Rec_OTA_IAP_DataDeal(void);
void OTA_IAP_SendCMDDealSta(uint8_t deal_status);
// Simple GATT Profile Callbacks
static OTAProfileCBs_t Peripheral_OTA_IAPProfileCBs = {
    OTA_IAPReadDataComplete,  // Charactersitic value change callback
    OTA_IAPWriteData};

/*********************************************************************
 * LOCAL FUNCTIONS
 */
static void Peripheral_ProcessTMOSMsg(tmos_event_hdr_t *pMsg);
static void peripheralStateNotificationCB(gapRole_States_t newState,
                                          gapRoleEvent_t *pEvent);
static void performPeriodicTask(uint16_t connHandle);
static void simpleProfileChangeCB(uint8_t paramID, uint8_t *pValue,
                                  uint16_t len);
static void peripheralParamUpdateCB(uint16_t connHandle, uint16_t connInterval,
                                    uint16_t connSlaveLatency,
                                    uint16_t connTimeout);
static void peripheralInitConnItem(uint8_t task_id,
                                   peripheralConnItem_t *peripheralConnList);
static void peripheralRssiCB(uint16_t connHandle, int8_t rssi);
static void peripheralChar4Notify(uint16_t connHandle, uint8_t *pValue,
                                  uint16_t len);

static uint16_t connect0_ProcessEvent(uint8_t task_id, uint16_t events);
static uint16_t connect1_ProcessEvent(uint8_t task_id, uint16_t events);
static uint16_t connect2_ProcessEvent(uint8_t task_id, uint16_t events);

/*********************************************************************
 * PROFILE CALLBACKS
 */

// GAP Role Callbacks
static gapRolesCBs_t Peripheral_PeripheralCBs = {

    peripheralStateNotificationCB,  // Profile State Change Callbacks
    peripheralRssiCB,  // When a valid RSSI is read from controller (not used by
                       // application)
    peripheralParamUpdateCB};

// Broadcast Callbacks
static gapRolesBroadcasterCBs_t Broadcaster_BroadcasterCBs = {
    NULL,  // Not used in peripheral role
    NULL   // Receive scan request callback
};

// GAP Bond Manager Callbacks
static gapBondCBs_t Peripheral_BondMgrCBs = {
    NULL,  // Passcode callback (not used by application)
    NULL   // Pairing / Bonding state Callback (not used by application)
};

// Simple GATT Profile Callbacks
static simpleProfileCBs_t Peripheral_SimpleProfileCBs = {
    simpleProfileChangeCB  // Characteristic value change callback
};
/*********************************************************************
 * PUBLIC FUNCTIONS
 */
peripheralConnItem_t *get_peripheralConnList(void) {
  return peripheralConnList;
}

/*********************************************************************
 * @fn      Peripheral_Init
 *
 * @brief   Initialization function for the Peripheral App Task.
 *          This is called during initialization and should contain
 *          any application specific initialization (ie. hardware
 *          initialization/setup, table initialization, power up
 *          notificaiton ... ).
 *
 * @param   task_id - the ID assigned by TMOS.  This ID should be
 *                    used to send messages and set timers.
 *
 * @return  none
 */
void Peripheral_Init() {
  Peripheral_TaskID = TMOS_ProcessEventRegister(Peripheral_ProcessEvent);

  // Setup the GAP Peripheral Role Profile
  {
    uint8_t initial_advertising_enable = TRUE;
    uint16_t desired_min_interval = DEFAULT_DESIRED_MIN_CONN_INTERVAL;
    uint16_t desired_max_interval = DEFAULT_DESIRED_MAX_CONN_INTERVAL;

    // Set the GAP Role Parameters
    GAPRole_SetParameter(GAPROLE_ADVERT_ENABLED, sizeof(uint8_t),
                         &initial_advertising_enable);
    GAPRole_SetParameter(GAPROLE_SCAN_RSP_DATA, sizeof(scanRspData),
                         scanRspData);
    GAPRole_SetParameter(GAPROLE_ADVERT_DATA, sizeof(advertData), advertData);
    GAPRole_SetParameter(GAPROLE_MIN_CONN_INTERVAL, sizeof(uint16_t),
                         &desired_min_interval);
    GAPRole_SetParameter(GAPROLE_MAX_CONN_INTERVAL, sizeof(uint16_t),
                         &desired_max_interval);
  }

  {
    uint16_t advInt = DEFAULT_ADVERTISING_INTERVAL;

    // Set advertising interval
    GAP_SetParamValue(TGAP_DISC_ADV_INT_MIN, advInt);
    GAP_SetParamValue(TGAP_DISC_ADV_INT_MAX, advInt);

    // Enable scan req notify
    GAP_SetParamValue(TGAP_ADV_SCAN_REQ_NOTIFY, ENABLE);
  }

  // Setup the GAP Bond Manager
  {
    uint32_t passkey = 0;  // passkey "000000"
    uint8_t pairMode = GAPBOND_PAIRING_MODE_WAIT_FOR_REQ;
    uint8_t mitm = TRUE;
    uint8_t bonding = TRUE;
    uint8_t ioCap = GAPBOND_IO_CAP_DISPLAY_ONLY;
    GAPBondMgr_SetParameter(GAPBOND_PERI_DEFAULT_PASSCODE, sizeof(uint32_t),
                            &passkey);
    GAPBondMgr_SetParameter(GAPBOND_PERI_PAIRING_MODE, sizeof(uint8_t),
                            &pairMode);
    GAPBondMgr_SetParameter(GAPBOND_PERI_MITM_PROTECTION, sizeof(uint8_t),
                            &mitm);
    GAPBondMgr_SetParameter(GAPBOND_PERI_IO_CAPABILITIES, sizeof(uint8_t),
                            &ioCap);
    GAPBondMgr_SetParameter(GAPBOND_PERI_BONDING_ENABLED, sizeof(uint8_t),
                            &bonding);
  }

  // Initialize GATT attributes
  GGS_AddService(GATT_ALL_SERVICES);            // GAP
  GATTServApp_AddService(GATT_ALL_SERVICES);    // GATT attributes
  DevInfo_AddService();                         // Device Information Service
  SimpleProfile_AddService(GATT_ALL_SERVICES);  // Simple GATT Profile
  OTAProfile_AddService(GATT_ALL_SERVICES);

  // Set the GAP Characteristics
  GGS_SetParameter(GGS_DEVICE_NAME_ATT, GAP_DEVICE_NAME_LEN, attDeviceName);

  // Setup the SimpleProfile Characteristic Values
  {
    // uint8_t charValue1[SIMPLEPROFILE_CHAR1_LEN] = {1};
    // uint8_t charValue2[SIMPLEPROFILE_CHAR2_LEN] = {2};
    uint8_t charValue3[SIMPLEPROFILE_CHAR3_LEN] = {3};
    uint8_t charValue4[SIMPLEPROFILE_CHAR4_LEN] = {4};
    // uint8_t charValue5[SIMPLEPROFILE_CHAR5_LEN] = {1, 2, 3, 4, 5};

    // SimpleProfile_SetParameter(SIMPLEPROFILE_CHAR1, SIMPLEPROFILE_CHAR1_LEN,
    //                            charValue1);
    // SimpleProfile_SetParameter(SIMPLEPROFILE_CHAR2, SIMPLEPROFILE_CHAR2_LEN,
    //                            charValue2);
    SimpleProfile_SetParameter(SIMPLEPROFILE_CHAR3, SIMPLEPROFILE_CHAR3_LEN,
                               charValue3);
    SimpleProfile_SetParameter(SIMPLEPROFILE_CHAR4, SIMPLEPROFILE_CHAR4_LEN,
                               charValue4);
    // SimpleProfile_SetParameter(SIMPLEPROFILE_CHAR5, SIMPLEPROFILE_CHAR5_LEN,
    //                            charValue5);
  }

  // Init Connection Item
  peripheralInitConnItem(Peripheral_TaskID, peripheralConnList);

  // Register callback with SimpleGATTprofile
  SimpleProfile_RegisterAppCBs(&Peripheral_SimpleProfileCBs);

  // Register receive scan request callback
  GAPRole_BroadcasterSetCB(&Broadcaster_BroadcasterCBs);

  // OTA
  OTAProfile_RegisterAppCBs(&Peripheral_OTA_IAPProfileCBs);

  // Setup a delayed profile startup
  tmos_set_event(Peripheral_TaskID, SBP_START_DEVICE_EVT);
}

/*********************************************************************
 * @fn      peripheralInitConnItem
 *
 * @brief   Init Connection Item
 *
 * @param   peripheralConnList -
 *
 * @return  NULL
 */
static void peripheralInitConnItem(uint8_t task_id,
                                   peripheralConnItem_t *peripheralConnList) {
  uint8_t connItem;
  for (connItem = 0; connItem < PERIPHERAL_MAX_CONNECTION; connItem++) {
    peripheralConnList[connItem].taskID =
        TMOS_ProcessEventRegister(Peripheral_ProcessEvent);
    peripheralConnList[connItem].connHandle = GAP_CONNHANDLE_INIT;
    peripheralConnList[connItem].connInterval = 0;
    peripheralConnList[connItem].connSlaveLatency = 0;
    peripheralConnList[connItem].connTimeout = 0;
  }
}

/*********************************************************************
 * @fn      Peripheral_ProcessEvent
 *
 * @brief   Peripheral Application Task event processor.  This function
 *          is called to process all events for the task.  Events
 *          include timers, messages and any other user defined events.
 *
 * @param   task_id - The TMOS assigned task ID.
 * @param   events - events to process.  This is a bit map and can
 *                   contain more than one event.
 *
 * @return  events not processed
 */
uint16_t Peripheral_ProcessEvent(uint8_t task_id, uint16_t events) {
  //  VOID task_id; // TMOS required parameter that isn't used in this function

  if (events & SYS_EVENT_MSG) {
    uint8_t *pMsg;

    if ((pMsg = tmos_msg_receive(Peripheral_TaskID)) != NULL) {
      Peripheral_ProcessTMOSMsg((tmos_event_hdr_t *)pMsg);
      // Release the TMOS message
      tmos_msg_deallocate(pMsg);
    }
    // return unprocessed events
    return (events ^ SYS_EVENT_MSG);
  }

  // OTA_FLASH_ERASE_EVT
  if (events & OTA_FLASH_ERASE_EVT) {
    uint8_t status;

    PRINT("ERASE:%08x num:%d\r\n",
          (int)(EraseAdd + EraseBlockCnt * FLASH_BLOCK_SIZE),
          (int)EraseBlockCnt);
    status = FLASH_ROM_ERASE(EraseAdd + EraseBlockCnt * FLASH_BLOCK_SIZE,
                             FLASH_BLOCK_SIZE);

    /* 擦除失败 */
    if (status != SUCCESS) {
      OTA_IAP_SendCMDDealSta(status);
      return (events ^ OTA_FLASH_ERASE_EVT);
    }

    EraseBlockCnt++;

    /* 擦除结束 */
    if (EraseBlockCnt >= EraseBlockNum) {
      PRINT("ERASE Complete\r\n");
      OTA_IAP_SendCMDDealSta(status);
      return (events ^ OTA_FLASH_ERASE_EVT);
    }

    return (events);
  }

  if (events & SBP_START_DEVICE_EVT) {
    // Start the Device
    GAPRole_PeripheralStartDevice(Peripheral_TaskID, &Peripheral_BondMgrCBs,
                                  &Peripheral_PeripheralCBs);
    return (events ^ SBP_START_DEVICE_EVT);
  }

  // 连接0的任务处理
  if (task_id == peripheralConnList[CONNECT0_ITEM].taskID) {
    return connect0_ProcessEvent(task_id, events);
  }
  // 连接1的任务处理
  else if (task_id == peripheralConnList[CONNECT1_ITEM].taskID) {
    return connect1_ProcessEvent(task_id, events);
  }
  // 连接2的任务处理
  else if (task_id == peripheralConnList[CONNECT2_ITEM].taskID) {
    return connect2_ProcessEvent(task_id, events);
  }

  // Discard unknown events
  return 0;
}

/*********************************************************************
 * @fn      connect0_ProcessEvent
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static uint16_t connect0_ProcessEvent(uint8_t task_id, uint16_t events) {
  //  PRINT("peripheral task id 1 :
  //  %#x\n",peripheralConnList[CONNECT0_ITEM].taskID);

  if (events & SBP_PERIODIC_EVT) {
    // Restart timer
    if (SBP_PERIODIC_EVT_PERIOD) {
      tmos_start_task(peripheralConnList[CONNECT0_ITEM].taskID,
                      SBP_PERIODIC_EVT, SBP_PERIODIC_EVT_PERIOD);
    }
    // Perform periodic application task
    performPeriodicTask(peripheralConnList[CONNECT0_ITEM].connHandle);
    return (events ^ SBP_PERIODIC_EVT);
  }

  if (events & SBP_PARAM_UPDATE_EVT) {
    // Send connect param update request
    GAPRole_PeripheralConnParamUpdateReq(
        peripheralConnList[CONNECT0_ITEM].connHandle,
        DEFAULT_DESIRED_MIN_CONN_INTERVAL, DEFAULT_DESIRED_MAX_CONN_INTERVAL,
        DEFAULT_DESIRED_SLAVE_LATENCY, DEFAULT_DESIRED_CONN_TIMEOUT,
        peripheralConnList[CONNECT0_ITEM].taskID);

    return (events ^ SBP_PARAM_UPDATE_EVT);
  }

  if (events & SBP_PHY_UPDATE_EVT) {
    // start phy update
    PRINT("PHY Update %x...\n",
          GAPRole_UpdatePHY(peripheralConnList[CONNECT0_ITEM].connHandle, 0,
                            GAP_PHY_BIT_LE_2M, GAP_PHY_BIT_LE_2M, 0));

    return (events ^ SBP_PHY_UPDATE_EVT);
  }

  if (events & SBP_READ_RSSI_EVT) {
    GAPRole_ReadRssiCmd(peripheralConnList[CONNECT0_ITEM].connHandle);
    tmos_start_task(peripheralConnList[CONNECT0_ITEM].taskID, SBP_READ_RSSI_EVT,
                    SBP_READ_RSSI_EVT_PERIOD);
    return (events ^ SBP_READ_RSSI_EVT);
  }

  // Discard unknown events
  return 0;
}

/*********************************************************************
 * @fn      connect1_ProcessEvent
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static uint16_t connect1_ProcessEvent(uint8_t task_id, uint16_t events) {
  //  PRINT("peripheral task id 2 :
  //  %#x\n",peripheralConnList[CONNECT1_ITEM].taskID);
  if (events & SBP_PERIODIC_EVT) {
    // Restart timer
    if (SBP_PERIODIC_EVT_PERIOD) {
      tmos_start_task(peripheralConnList[CONNECT1_ITEM].taskID,
                      SBP_PERIODIC_EVT, SBP_PERIODIC_EVT_PERIOD);
    }
    // Perform periodic application task
    performPeriodicTask(peripheralConnList[CONNECT1_ITEM].connHandle);
    return (events ^ SBP_PERIODIC_EVT);
  }

  if (events & SBP_PARAM_UPDATE_EVT) {
    // Send connect param update request
    GAPRole_PeripheralConnParamUpdateReq(
        peripheralConnList[CONNECT1_ITEM].connHandle,
        DEFAULT_DESIRED_MIN_CONN_INTERVAL, DEFAULT_DESIRED_MAX_CONN_INTERVAL,
        DEFAULT_DESIRED_SLAVE_LATENCY, DEFAULT_DESIRED_CONN_TIMEOUT,
        peripheralConnList[CONNECT1_ITEM].taskID);

    return (events ^ SBP_PARAM_UPDATE_EVT);
  }

  if (events & SBP_PHY_UPDATE_EVT) {
    // start phy update
    PRINT("PHY Update %x...\n",
          GAPRole_UpdatePHY(peripheralConnList[CONNECT1_ITEM].connHandle, 0,
                            GAP_PHY_BIT_LE_2M, GAP_PHY_BIT_LE_2M, 0));

    return (events ^ SBP_PHY_UPDATE_EVT);
  }

  if (events & SBP_READ_RSSI_EVT) {
    GAPRole_ReadRssiCmd(peripheralConnList[CONNECT1_ITEM].connHandle);
    tmos_start_task(peripheralConnList[CONNECT1_ITEM].taskID, SBP_READ_RSSI_EVT,
                    SBP_READ_RSSI_EVT_PERIOD);
    return (events ^ SBP_READ_RSSI_EVT);
  }
  // Discard unknown events
  return 0;
}

/*********************************************************************
 * @fn      connect2_ProcessEvent
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static uint16_t connect2_ProcessEvent(uint8_t task_id, uint16_t events) {
  //  PRINT("peripheral task id 3 :
  //  %#x\n",peripheralConnList[CONNECT2_ITEM].taskID);
  if (events & SBP_PERIODIC_EVT) {
    // Restart timer
    if (SBP_PERIODIC_EVT_PERIOD) {
      tmos_start_task(peripheralConnList[CONNECT2_ITEM].taskID,
                      SBP_PERIODIC_EVT, SBP_PERIODIC_EVT_PERIOD);
    }
    // Perform periodic application task
    performPeriodicTask(peripheralConnList[CONNECT2_ITEM].connHandle);
    return (events ^ SBP_PERIODIC_EVT);
  }

  if (events & SBP_PARAM_UPDATE_EVT) {
    // Send connect param update request
    GAPRole_PeripheralConnParamUpdateReq(
        peripheralConnList[CONNECT2_ITEM].connHandle,
        DEFAULT_DESIRED_MIN_CONN_INTERVAL, DEFAULT_DESIRED_MAX_CONN_INTERVAL,
        DEFAULT_DESIRED_SLAVE_LATENCY, DEFAULT_DESIRED_CONN_TIMEOUT,
        peripheralConnList[CONNECT2_ITEM].taskID);

    return (events ^ SBP_PARAM_UPDATE_EVT);
  }

  if (events & SBP_PHY_UPDATE_EVT) {
    // start phy update
    PRINT("PHY Update %x...\n",
          GAPRole_UpdatePHY(peripheralConnList[CONNECT2_ITEM].connHandle, 0,
                            GAP_PHY_BIT_LE_2M, GAP_PHY_BIT_LE_2M, 0));

    return (events ^ SBP_PHY_UPDATE_EVT);
  }

  if (events & SBP_READ_RSSI_EVT) {
    GAPRole_ReadRssiCmd(peripheralConnList[CONNECT2_ITEM].connHandle);
    tmos_start_task(peripheralConnList[CONNECT2_ITEM].taskID, SBP_READ_RSSI_EVT,
                    SBP_READ_RSSI_EVT_PERIOD);
    return (events ^ SBP_READ_RSSI_EVT);
  }
  // Discard unknown events
  return 0;
}

/*********************************************************************
 * @fn      Peripheral_ProcessGAPMsg
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static void Peripheral_ProcessGAPMsg(gapRoleEvent_t *pEvent) {
  switch (pEvent->gap.opcode) {
    case GAP_SCAN_REQUEST_EVENT: {
      PRINT(
          "Receive scan req from %x %x %x %x %x %x  ..\n",
          pEvent->scanReqEvt.scannerAddr[0], pEvent->scanReqEvt.scannerAddr[1],
          pEvent->scanReqEvt.scannerAddr[2], pEvent->scanReqEvt.scannerAddr[3],
          pEvent->scanReqEvt.scannerAddr[4], pEvent->scanReqEvt.scannerAddr[5]);
      break;
    }

    case GAP_PHY_UPDATE_EVENT: {
      PRINT("Phy update Rx:%x Tx:%x ..\n", pEvent->linkPhyUpdate.connRxPHYS,
            pEvent->linkPhyUpdate.connTxPHYS);
      break;
    }

    default:
      break;
  }
}

/*********************************************************************
 * @fn      Peripheral_ProcessTMOSMsg
 *
 * @brief   Process an incoming task message.
 *
 * @param   pMsg - message to process
 *
 * @return  none
 */
static void Peripheral_ProcessTMOSMsg(tmos_event_hdr_t *pMsg) {
  switch (pMsg->event) {
      // case GAP_MSG_EVENT: {
      //   Peripheral_ProcessGAPMsg((gapRoleEvent_t *)pMsg);
      //   break;
      // }

    case GATT_MSG_EVENT: {
      gattMsgEvent_t *pMsgEvent;

      pMsgEvent = (gattMsgEvent_t *)pMsg;
      if (pMsgEvent->method == ATT_MTU_UPDATED_EVENT) {
        peripheralMTU = pMsgEvent->msg.exchangeMTUReq.clientRxMTU;
        PRINT("mtu exchange: %d\n", pMsgEvent->msg.exchangeMTUReq.clientRxMTU);
      }
      break;
    }

    default:
      break;
  }
}

/*********************************************************************
 * @fn      Peripheral_LinkEstablished
 *
 * @brief   Process link established.
 *
 * @param   pEvent - event to process
 *
 * @return  none
 */
static void Peripheral_LinkEstablished(gapRoleEvent_t *pEvent) {
  gapEstLinkReqEvent_t *event = (gapEstLinkReqEvent_t *)pEvent;
  // See if already connected
  uint8_t connItem;
  // 查询是否有空余连接条目
  for (connItem = 0; connItem < PERIPHERAL_MAX_CONNECTION; connItem++) {
    if (peripheralConnList[connItem].connHandle == GAP_CONNHANDLE_INIT) break;
  }
  if (connItem == PERIPHERAL_MAX_CONNECTION) {
    GAPRole_TerminateLink(pEvent->linkCmpl.connectionHandle);
    PRINT("Connection max...\n");
  } else {
    PRINT("connItem : %#x\n", connItem);
    peripheralConnList[connItem].connHandle = event->connectionHandle;
    peripheralConnList[connItem].connInterval = event->connInterval;
    peripheralConnList[connItem].connSlaveLatency = event->connLatency;
    peripheralConnList[connItem].connTimeout = event->connTimeout;
    peripheralMTU = ATT_MTU_SIZE;

    // Set timer for periodic event
    tmos_start_task(peripheralConnList[connItem].taskID, SBP_PERIODIC_EVT,
                    SBP_PERIODIC_EVT_PERIOD);

    // Set timer for param update event
    tmos_start_task(peripheralConnList[connItem].taskID, SBP_PARAM_UPDATE_EVT,
                    SBP_PARAM_UPDATE_DELAY);

    // Set timer for phy update event
    tmos_start_task(peripheralConnList[connItem].taskID, SBP_PHY_UPDATE_EVT,
                    SBP_PHY_UPDATE_DELAY);

    // Start read rssi
    tmos_start_task(peripheralConnList[connItem].taskID, SBP_READ_RSSI_EVT,
                    SBP_READ_RSSI_EVT_PERIOD);

    PRINT("Conn %x - Int %x \n", event->connectionHandle, event->connInterval);

    // 查询是否有空余连接条目
    for (connItem = 0; connItem < PERIPHERAL_MAX_CONNECTION; connItem++) {
      PRINT("connItem check: %#x\n", connItem);
      PRINT("connHandle : %#x\n", peripheralConnList[connItem].connHandle);
      if (peripheralConnList[connItem].connHandle == GAP_CONNHANDLE_INIT) {
        break;
      }
    }
    if (connItem < PERIPHERAL_MAX_CONNECTION) {
      // Restart advertising
      {
        PRINT("Advertising.. \n");
        uint8_t advertising_enable = TRUE;
        GAPRole_SetParameter(GAPROLE_ADVERT_ENABLED, sizeof(uint8_t),
                             &advertising_enable);
      }
    }
  }
}

/*********************************************************************
 * @fn      Peripheral_LinkTerminated
 *
 * @brief   Process link terminated.
 *
 * @param   pEvent - event to process
 *
 * @return  none
 */
static void Peripheral_LinkTerminated(gapRoleEvent_t *pEvent) {
  gapTerminateLinkEvent_t *event = (gapTerminateLinkEvent_t *)pEvent;

  uint8_t connItem;
  for (connItem = 0; connItem < PERIPHERAL_MAX_CONNECTION; connItem++) {
    if (peripheralConnList[connItem].connHandle == event->connectionHandle)
      break;
  }
  if (connItem == PERIPHERAL_MAX_CONNECTION) {
    // 不会执行到此处
  }
  peripheralConnList[connItem].connHandle = GAP_CONNHANDLE_INIT;
  peripheralConnList[connItem].connInterval = 0;
  peripheralConnList[connItem].connSlaveLatency = 0;
  peripheralConnList[connItem].connTimeout = 0;
  tmos_stop_task(peripheralConnList[connItem].taskID, SBP_PERIODIC_EVT);
  tmos_stop_task(peripheralConnList[connItem].taskID, SBP_READ_RSSI_EVT);

  u8 idle_conn_cnt = 0;
  for (connItem = 0; connItem < PERIPHERAL_MAX_CONNECTION; connItem++) {
    PRINT("connItem check: %#x\n", connItem);
    PRINT("connHandle : %#x\n", peripheralConnList[connItem].connHandle);
    if (peripheralConnList[connItem].connHandle == GAP_CONNHANDLE_INIT) {
      idle_conn_cnt++;
    }
  }
  if (idle_conn_cnt == PERIPHERAL_MAX_CONNECTION) ble_conn_flag = 0;

  // Restart advertising
  {
    PRINT("Advertising.. \n");
    uint8_t advertising_enable = TRUE;
    GAPRole_SetParameter(GAPROLE_ADVERT_ENABLED, sizeof(uint8_t),
                         &advertising_enable);
  }
  // ble_mode_centPeri_init();
}

/*********************************************************************
 * @fn      peripheralRssiCB
 *
 * @brief   RSSI callback.
 *
 * @param   connHandle - connection handle
 * @param   rssi - RSSI
 *
 * @return  none
 */
static void peripheralRssiCB(uint16_t connHandle, int8_t rssi) {
  // PRINT("RSSI -%d dB Conn  %x \n", -rssi, connHandle);
}

/*********************************************************************
 * @fn      peripheralParamUpdateCB
 *
 * @brief   Parameter update complete callback
 *
 * @param   connHandle - connect handle
 *          connInterval - connect interval
 *          connSlaveLatency - connect slave latency
 *          connTimeout - connect timeout
 *
 * @return  none
 */
static void peripheralParamUpdateCB(uint16_t connHandle, uint16_t connInterval,
                                    uint16_t connSlaveLatency,
                                    uint16_t connTimeout) {
  uint8_t connItem;
  for (connItem = 0; connItem < PERIPHERAL_MAX_CONNECTION; connItem++) {
    if (connHandle == peripheralConnList[connItem].connHandle) {
      peripheralConnList[connItem].connInterval = connInterval;
      peripheralConnList[connItem].connSlaveLatency = connSlaveLatency;
      peripheralConnList[connItem].connTimeout = connTimeout;

      // PRINT("Update %x - Int %d \n", connHandle, connInterval);
      if (connInterval < DEFAULT_DESIRED_MIN_CONN_INTERVAL ||
          connInterval > DEFAULT_DESIRED_MAX_CONN_INTERVAL) {
        // if connect interval not between with the define scope ,  Set timer
        // for param update event
        tmos_start_task(peripheralConnList[connItem].taskID,
                        SBP_PARAM_UPDATE_EVT, SBP_PARAM_UPDATE_DELAY);
      }
      break;
    }
  }
}

/*********************************************************************
 * @fn      peripheralStateNotificationCB
 *
 * @brief   Notification from the profile of a state change.
 *
 * @param   newState - new state
 *
 * @return  none
 */
static void peripheralStateNotificationCB(gapRole_States_t newState,
                                          gapRoleEvent_t *pEvent) {
  switch (newState & GAPROLE_STATE_ADV_MASK) {
    case GAPROLE_STARTED:
      PRINT("Initialized..\n");
      break;

    case GAPROLE_ADVERTISING:
      if (pEvent->gap.opcode == GAP_LINK_TERMINATED_EVENT) {
        Peripheral_LinkTerminated(pEvent);
        PRINT("Disconnected.. Reason:%x\n", pEvent->linkTerminate.reason);
        PRINT("Advertising..\n");
      } else if (pEvent->gap.opcode == GAP_MAKE_DISCOVERABLE_DONE_EVENT) {
        PRINT("Advertising..\n");
      }
      break;

    case GAPROLE_CONNECTED:
      if (pEvent->gap.opcode == GAP_LINK_ESTABLISHED_EVENT) {
        ble_conn_flag = 1;
        extern void reset_standby_time(void);
        reset_standby_time();
        
        Peripheral_LinkEstablished(pEvent);
        PRINT("Connected..\n");
      }
      break;

    case GAPROLE_CONNECTED_ADV:
      if (pEvent->gap.opcode == GAP_MAKE_DISCOVERABLE_DONE_EVENT) {
        PRINT("Connected Advertising..\n");
      }
      break;

    case GAPROLE_WAITING:
      if (pEvent->gap.opcode == GAP_END_DISCOVERABLE_DONE_EVENT) {
        PRINT("Waiting for advertising..\n");
      } else if (pEvent->gap.opcode == GAP_LINK_TERMINATED_EVENT) {
        Peripheral_LinkTerminated(pEvent);
        PRINT("Disconnected.. Reason:%x\n", pEvent->linkTerminate.reason);
      } else if (pEvent->gap.opcode == GAP_LINK_ESTABLISHED_EVENT) {
        if (pEvent->gap.hdr.status != SUCCESS) {
          PRINT("Waiting for advertising..\n");
        } else {
          PRINT("Error..\n");
        }
      } else {
        PRINT("Error..%x\n", pEvent->gap.opcode);
      }
      break;

    case GAPROLE_ERROR:
      PRINT("Error..\n");
      break;

    default:
      break;
  }
}

/*********************************************************************
 * @fn      performPeriodicTask
 *
 * @brief   Perform a periodic application task. This function gets
 *          called every five seconds as a result of the SBP_PERIODIC_EVT
 *          TMOS event. In this example, the value of the third
 *          characteristic in the SimpleGATTProfile service is retrieved
 *          from the profile, and then copied into the value of the
 *          the fourth characteristic.
 *
 * @param   none
 *
 * @return  none
 */
static void performPeriodicTask(uint16_t connHandle) {
  // uint8_t notiData[SIMPLEPROFILE_CHAR4_LEN] = {0x88};
  // peripheralChar4Notify(connHandle, notiData, SIMPLEPROFILE_CHAR4_LEN);
}

/*********************************************************************
 * @fn      peripheralChar4Notify
 *
 * @brief   Prepare and send simpleProfileChar4 notification
 *
 * @param   pValue - data to notify
 *          len - length of data
 *
 * @return  none
 */
static void peripheralChar4Notify(uint16_t connHandle, uint8_t *pValue,
                                  uint16_t len) {
  attHandleValueNoti_t noti;
  if (len > (peripheralMTU - 3)) {
    PRINT("Too large noti\n");
    return;
  }
  noti.len = len;
  noti.pValue =
      GATT_bm_alloc(connHandle, ATT_HANDLE_VALUE_NOTI, noti.len, NULL, 0);
  tmos_memcpy(noti.pValue, pValue, noti.len);
  if (simpleProfile_Notify(connHandle, &noti) != SUCCESS) {
    GATT_bm_free((gattMsg_t *)&noti, ATT_HANDLE_VALUE_NOTI);
  }
}

/*********************************************************************
 * @fn      simpleProfileChangeCB
 *
 * @brief   Callback from SimpleBLEProfile indicating a value change
 *
 * @param   paramID - parameter ID of the value that was changed.
 *          pValue - pointer to data that was changed
 *          len - length of data
 *
 * @return  none
 */
static void simpleProfileChangeCB(uint8_t paramID, uint8_t *pValue,
                                  uint16_t len) {
  ble_recevived(pValue, len);
  // switch (paramID) {
  //   case SIMPLEPROFILE_CHAR1: {
  //     uint8_t newValue[SIMPLEPROFILE_CHAR1_LEN];
  //     tmos_memcpy(newValue, pValue, len);
  //     PRINT("profile ChangeCB CHAR1..  len : %d\n ", len);
  //     break;
  //   }

  //   case SIMPLEPROFILE_CHAR2: {
  //     uint8_t newValue[SIMPLEPROFILE_CHAR2_LEN];
  //     tmos_memcpy(newValue, pValue, len);
  //     PRINT("profile ChangeCB CHAR2.. \n");
  //     break;
  //   }

  //   default:
  //     // should not reach here!
  //     break;
  // }
}

/*********************************************************************
 * @fn      OTA_IAP_SendData
 *
 * @brief   OTA IAP发送数据，使用时限制20字节以内
 *
 * @param   p_send_data - 发送数据的指针
 * @param   send_len    - 发送数据的长度
 *
 * @return  none
 */
void OTA_IAP_SendData(uint8_t *p_send_data, uint8_t send_len) {
  OTAProfile_SendData(OTAPROFILE_CHAR, p_send_data, send_len);
}

/*********************************************************************
 * @fn      OTA_IAP_SendCMDDealSta
 *
 * @brief   OTA IAP执行的状态返回
 *
 * @param   deal_status - 返回的状态
 *
 * @return  none
 */
void OTA_IAP_SendCMDDealSta(uint8_t deal_status) {
  uint8_t send_buf[2];

  send_buf[0] = deal_status;
  send_buf[1] = 0;
  OTA_IAP_SendData(send_buf, 2);
}

/*********************************************************************
 * @fn      OTA_IAP_CMDErrDeal
 *
 * @brief   OTA IAP异常命令码处理
 *
 * @return  none
 */
void OTA_IAP_CMDErrDeal(void) { OTA_IAP_SendCMDDealSta(0xfe); }

/*********************************************************************
 * @fn      SwitchImageFlag
 *
 * @brief   切换dataflash里的ImageFlag
 *
 * @param   new_flag    - 切换的ImageFlag
 *
 * @return  none
 */
void SwitchImageFlag(uint8_t new_flag) {
  uint16_t i;
  uint32_t ver_flag;

  /* 读取第一块 */
  EEPROM_READ(OTA_DATAFLASH_ADD, (uint32_t *)&block_buf[0], 4);

  /* 擦除第一块 */
  EEPROM_ERASE(OTA_DATAFLASH_ADD, EEPROM_PAGE_SIZE);

  /* 更新Image信息 */
  block_buf[0] = new_flag;

  /* 编程DataFlash */
  EEPROM_WRITE(OTA_DATAFLASH_ADD, (uint32_t *)&block_buf[0], 4);
}

/*********************************************************************
 * @fn      DisableAllIRQ
 *
 * @brief   关闭所有的中断
 *
 * @return  none
 */
void DisableAllIRQ(void) { SYS_DisableAllIrq(NULL); }
u8 flag_ota_voice_data = 0;
/*********************************************************************
 * @fn      Rec_OTA_IAP_DataDeal
 *
 * @brief   接收到OTA数据包处理
 *
 * @return  none
 */
void Rec_OTA_IAP_DataDeal(void) {
  switch (iap_rec_data.other.buf[0]) {
    /* 编程 */
    case CMD_IAP_PROM: {
      uint32_t i;
      uint8_t status;

      OpParaDataLen = iap_rec_data.program.len;
      OpAdd = (uint32_t)(iap_rec_data.program.addr[0]);
      OpAdd |= ((uint32_t)(iap_rec_data.program.addr[1]) << 8);
      OpAdd = OpAdd * 16;

      OpAdd += IMAGE_A_SIZE;

      // PRINT("IAP_PROM: %08x len:%d \r\n", (int)OpAdd, (int)OpParaDataLen);
      // if (get_ota_type() == OTA_VOICE) {
      //   tmos_memcpy(&block_buf[block_buf_len], iap_rec_data.program.buf,
      //               OpParaDataLen);
      //   block_buf_len += OpParaDataLen;
      //   if (block_buf_len >= WT588E_DATA_UNIT) {
      //     if (flag_ota_voice_data) {
      //       flag_ota_voice_data = 0x00;
      //       wt588e.change_all_data_start(&wt588e);
      //       wt588e.delay_ms(30);
      //     }
      //     wt588e.delay_ms(16);
      //     if (wt588e.change_pack_start(
      //             &wt588e))  // 语音数据更换一个包的开始命令
      //     {
      //       wt588e.delay_ms(1);
      //       wt588e.change_pack_send(&wt588e, block_buf, WT588E_DATA_UNIT);
      //     }
      //     tmos_memcpy(block_buf, &block_buf[WT588E_DATA_UNIT],
      //                 block_buf_len - WT588E_DATA_UNIT);
      //     block_buf_len -= WT588E_DATA_UNIT;
      //     prom_addr += WT588E_DATA_UNIT;
      //   }

      //   OTA_IAP_SendCMDDealSta(SUCCESS);
      // } else 
      if (get_ota_type() == OTA_CODE){
        /* 当前是ImageA，直接编程 */
        status = FLASH_ROM_WRITE(OpAdd, iap_rec_data.program.buf,
                                 (uint16_t)OpParaDataLen);
        if (status) PRINT("IAP_PROM err \r\n");
        OTA_IAP_SendCMDDealSta(status);
      }
      else
      {
        OTA_IAP_SendCMDDealSta(FAILURE);
      }

      break;
    }
    /* 擦除 -- 蓝牙擦除由主机控制 */
    case CMD_IAP_ERASE: {
      OpAdd = (uint32_t)(iap_rec_data.erase.addr[0]);
      OpAdd |= ((uint32_t)(iap_rec_data.erase.addr[1]) << 8);
      OpAdd = OpAdd * 16;

      OpAdd += IMAGE_A_SIZE;

      EraseBlockNum = (uint32_t)(iap_rec_data.erase.block_num[0]);
      EraseBlockNum |= ((uint32_t)(iap_rec_data.erase.block_num[1]) << 8);
      EraseAdd = OpAdd;
      EraseBlockCnt = 0;

      /* 检验就放在擦除里清0 */
      VerifyStatus = 0;

      tmos_memset(block_buf, 0, sizeof(block_buf));
      block_buf_len = 0;

      // PRINT("IAP_ERASE start:%08x num:%d\r\n", (int)OpAdd,
      // (int)EraseBlockNum);
      if (get_ota_type() == OTA_VOICE) {
        flag_ota_voice_data = 0x01;
        OTA_IAP_SendCMDDealSta(SUCCESS);
      } else if (EraseAdd < IMAGE_B_START_ADD ||
                 (EraseAdd + (EraseBlockNum - 1) * FLASH_BLOCK_SIZE) >
                     IMAGE_IAP_START_ADD) {
        OTA_IAP_SendCMDDealSta(0xFF);
      } else {
        /* 启动擦除 */
        tmos_set_event(Peripheral_TaskID, OTA_FLASH_ERASE_EVT);
      }
      break;
    }
    /* 校验 */
    case CMD_IAP_VERIFY: {
      uint32_t i;
      uint8_t status = 0;

      OpParaDataLen = iap_rec_data.verify.len;

      OpAdd = (uint32_t)(iap_rec_data.verify.addr[0]);
      OpAdd |= ((uint32_t)(iap_rec_data.verify.addr[1]) << 8);
      OpAdd = OpAdd * 16;

      OpAdd += IMAGE_A_SIZE;
      // PRINT("IAP_VERIFY: %08x len:%d \r\n", (int)OpAdd, (int)OpParaDataLen);

      if (block_buf_len > 0) {
        if (get_ota_type() == OTA_VOICE) {
          wt588e.change_pack_send(&wt588e, block_buf, WT588E_DATA_UNIT);
          wt588e.change_data_end(&wt588e);
        }
        block_buf_len = 0;
        prom_addr = 0;
      }

      /* 当前是ImageA，直接读取ImageB校验 */
      if (get_ota_type() == OTA_CODE) {
        status =
            FLASH_ROM_VERIFY(OpAdd, iap_rec_data.verify.buf, OpParaDataLen);
        if (status) {
          PRINT("IAP_VERIFY err \r\n");
        }
        VerifyStatus |= status;
        OTA_IAP_SendCMDDealSta(VerifyStatus);
      } else {
        OTA_IAP_SendCMDDealSta(SUCCESS);
      }
      break;
    }
    /* 编程结束 */
    case CMD_IAP_END: {
      PRINT("IAP_END \r\n");

      /* 当前的是ImageA */
      /* 关闭当前所有使用中断，或者方便一点直接全部关闭 */
      DisableAllIRQ();

      if (get_ota_type() == OTA_CODE) {
        /* 修改DataFlash，切换至ImageIAP */
        SwitchImageFlag(IMAGE_IAP_FLAG);
      }

      /* 等待打印完成 ，复位*/
      mDelaymS(10);
      SYS_ResetExecute();

      break;
    }
    case CMD_IAP_INFO: {
      uint8_t send_buf[20];

      PRINT("IAP_INFO \r\n");

      /* IMAGE FLAG */
      send_buf[0] = IMAGE_B_FLAG;

      /* IMAGE_SIZE */
      send_buf[1] = (uint8_t)(IMAGE_SIZE & 0xff);
      send_buf[2] = (uint8_t)((IMAGE_SIZE >> 8) & 0xff);
      send_buf[3] = (uint8_t)((IMAGE_SIZE >> 16) & 0xff);
      send_buf[4] = (uint8_t)((IMAGE_SIZE >> 24) & 0xff);

      /* BLOCK SIZE */
      send_buf[5] = (uint8_t)(FLASH_BLOCK_SIZE & 0xff);
      send_buf[6] = (uint8_t)((FLASH_BLOCK_SIZE >> 8) & 0xff);

      send_buf[7] = CHIP_ID & 0xFF;
      send_buf[8] = (CHIP_ID >> 8) & 0xFF;

      /* 有需要再增加 */
      send_buf[ 9] = 0x16;
      send_buf[10] = 0x00;
      send_buf[11] = 0x00;
      send_buf[12] = 0x00;  //SPI_Flash_Read_JEDEC_ID
      /* 有需要再增加 */
      // if (iap_rec_data.info.buf[0] == 2) {
      //   set_ota_type(2);
      //   PRINT("set img update");
      // } else
      // if (iap_rec_data.info.buf[0] == 3) {
      //   set_ota_type(3);
      //   // PRINT("set voice update");
      // } else {
      //   set_ota_type(1);
      //   // PRINT("set code update");
      // }
      if (iap_rec_data.info.buf[0] == OTA_CODE) {
        set_ota_type(1);
        // PRINT("set code update");
      }
      /* 发送信息 */
      OTA_IAP_SendData(send_buf, 20);

      break;
    }

    default: {
      OTA_IAP_CMDErrDeal();
      break;
    }
  }
}

/*********************************************************************
 * @fn      OTA_IAPReadDataComplete
 *
 * @brief   OTA 数据读取完成处理
 *
 * @param   index   - OTA 通道序号
 *
 * @return  none
 */
void OTA_IAPReadDataComplete(unsigned char index) {
  PRINT("OTA Send Comp \r\n");
}

/*********************************************************************
 * @fn      OTA_IAPWriteData
 *
 * @brief   OTA 通道数据接收完成处理
 *
 * @param   index   - OTA 通道序号
 * @param   p_data  - 写入的数据
 * @param   w_len   - 写入的长度
 *
 * @return  none
 */
void OTA_IAPWriteData(unsigned char index, unsigned char *p_data,
                      unsigned char w_len) {
  unsigned char rec_len;
  unsigned char *rec_data;

  rec_len = w_len;
  rec_data = p_data;
  tmos_memcpy((unsigned char *)&iap_rec_data, rec_data, rec_len);
  Rec_OTA_IAP_DataDeal();
}

/*********************************************************************
*********************************************************************/
