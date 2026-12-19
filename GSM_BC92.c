// #############################################################################
// #### Copyright ##############################################################
// #############################################################################

/*
 * Copyright 2024 BaSSeM
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

// #############################################################################
// #### Description ############################################################
// #############################################################################

// #############################################################################
// #### Control Include(s) #####################################################
// #############################################################################

#include "Platform.h"

// #############################################################################
// #### Control Macro(s) #######################################################
// #############################################################################

#ifndef DEBUG
    #define DEBUG
#endif

#ifdef DEBUG
// #undef DEBUG
#endif

// #############################################################################
// #### File Guard #############################################################
// #############################################################################

// #############################################################################
// #### Include(s) #############################################################
// #############################################################################

#include "../../GSM_Internal.h"
#include "GSM_BC92.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// #############################################################################
// #### Private Macro(s) #######################################################
// #############################################################################

#define GSM_BC92_TE_B                 1

#define GSM_BC92_TRANSMIT_BUFFER_SIZE ( 1024 ) // In bytes
#define GSM_BC92_RECEIVE_BUFFER_SIZE  ( 1024 ) // In bytes

#define GSM_BC92_COMMAND_LENGTH_MAX   ( 1024 ) // In bytes
#define GSM_BC92_RESPONSE_LENGTH_MAX  ( 1024 ) // In bytes

// #############################################################################
// #### Private Type(s) ########################################################
// #############################################################################

typedef enum GSM_BC92_CommandType
{
    GSM_BC92_CommandType_None = 0,

    // Custom Command
    GSM_BC92_CommandType_Custom,

    // General Command(s)
    GSM_BC92_CommandType_Ping,
    GSM_BC92_CommandType_Display_Product_Identification_Information,
    GSM_BC92_CommandType_Set_Command_Echo_Mode,
    GSM_BC92_CommandType_Store_Current_Parameters_To_User_Defined_Profile,
    GSM_BC92_CommandType_Set_All_Parameters_To_Manufacturer_Defaults,
    GSM_BC92_CommandType_Request_Manufacturer_Identification,
    GSM_BC92_CommandType_Request_Model_Identification,
    GSM_BC92_CommandType_Request_Manufacturer_Revision,
    GSM_BC92_CommandType_Request_Product_Serial_Number,
    GSM_BC92_CommandType_Report_Mobile_Termination_Error,
    GSM_BC92_CommandType_Extended_Error_Report,

    // Serial Interface Related Command(s)
    GSM_BC92_CommandType_Set_TE_TA_Fixed_Local_Rate,
    GSM_BC92_CommandType_Set_TE_TA_Control_Character_Framing,
    GSM_BC92_CommandType_Set_TE_TA_Local_Data_Flow_Control,

    // (U)SIM Card Related Command(s)
    GSM_BC92_CommandType_Enter_Pin,
    GSM_BC92_CommandType_Request_International_Mobile_Subscriber_Identity,
    GSM_BC92_CommandType_USIM_Card_Identification,

    // Network Service Command(s)
    GSM_BC92_CommandType_Signal_Quality_Report,
    GSM_BC92_CommandType_Get_Cell_Information,
    GSM_BC92_CommandType_Extended_Signal_Quality,
    GSM_BC92_CommandType_GSM_Network_Registration_Status,
    GSM_BC92_CommandType_GPRS_Network_Registration_Status,
    GSM_BC92_CommandType_EPS_Network_Registration_Status,
    GSM_BC92_CommandType_PS_Attach_Or_Detach,
    GSM_BC92_CommandType_Set_Default_PSD_Connection_Settings,
    GSM_BC92_CommandType_Define_A_PDP_Context,
    GSM_BC92_CommandType_PDP_Context_Activation_Or_Deactivation,
    GSM_BC92_CommandType_Show_PDP_Addresses,
    GSM_BC92_CommandType_Define_A_Tcp_Ip_Context,
    GSM_BC92_CommandType_Signaling_Connection_Status,
    GSM_BC92_CommandType_Operator_Selection,
    GSM_BC92_CommandType_Power_Saving_Mode_Setting,
    GSM_BC92_CommandType_Edrx_Setting,
    GSM_BC92_CommandType_Edrx_Read_Dynamic_Parameters,
    GSM_BC92_CommandType_Get_And_Set_Mobile_Operation_Band,
    GSM_BC92_CommandType_Lock_Nb_Iot_Frequency,
    GSM_BC92_CommandType_Engineering_Mode,
    GSM_BC92_CommandType_Enable_Disable_Nb_Iot_Related_Event_Report,
    GSM_BC92_CommandType_Clear_Stored_Nb_Iot_GSM_Earfcn_List,
    GSM_BC92_CommandType_Extended_Configuration_Setting,
    GSM_BC92_CommandType_Clot_Optimization_Configuration,
    GSM_BC92_CommandType_Time_Zone_Reporting,
    GSM_BC92_CommandType_Query_Apn_Rate_Control,
    GSM_BC92_CommandType_Set_Scrambling_Algorithm,
    GSM_BC92_CommandType_Configure_Networking_Mode,
    GSM_BC92_CommandType_OperatorSelection,

    // Hardware Related Command(s)
    GSM_BC92_CommandType_Set_UE_Functionality,
    GSM_BC92_CommandType_Configure_Sleep_Mode,
    GSM_BC92_CommandType_Reset_The_Module,
    GSM_BC92_CommandType_Power_Off_The_Module,
    GSM_BC92_CommandType_Return_Current_Date_And_Time,
    GSM_BC92_CommandType_Query_Power_Supply_Voltage,
    GSM_BC92_CommandType_Enable_Disable_Deep_Sleep_Wakeup_Indication,
    GSM_BC92_CommandType_Configure_Network_Status_Indication_Light,
    GSM_BC92_CommandType_Read_Adc,

    // TCP/IP Related Command(s)
    GSM_BC92_CommandType_Open_A_Socket,
    GSM_BC92_CommandType_Close_A_Socket,
    GSM_BC92_CommandType_Querying_Socket_Status,
    GSM_BC92_CommandType_Send_Text_String_Data,
    GSM_BC92_CommandType_Retrieve_The_Received_Tcp_Ip_Data,
    GSM_BC92_CommandType_Send_Hex_String_Data,
    GSM_BC92_CommandType_Switch_Data_Access_Modes,
    GSM_BC92_CommandType_Ping_A_Remote_Server,
    GSM_BC92_CommandType_Synchronize_Local_Time_With_Ntp_Server,
    GSM_BC92_CommandType_Get_Ip_Address_By_Domain_Name,
    GSM_BC92_CommandType_Configure_Optional_Parameters,
    GSM_BC92_CommandType_Query_The_Last_Error_Code,
    GSM_BC92_CommandType_Configure_Tcp_Socket_Keep_Alive,
    GSM_BC92_CommandType_Configure_Dns_Server_Function,

    // DFOTA Related Command(s)
    GSM_BC92_CommandType_Dfota_Via_Http_Server,

    // MQTT Related Command(s)
    GSM_BC92_CommandType_Configure_Parameters_Of_Mqtt,
    GSM_BC92_CommandType_Open_A_Network_For_Mqtt_Client,
    GSM_BC92_CommandType_Close_A_Network_For_Mqtt_Client,
    GSM_BC92_CommandType_Connect_A_Client_To_Mqtt_Server,
    GSM_BC92_CommandType_Disconnect_A_Client_From_Mqtt_Server,
    GSM_BC92_CommandType_Subscribe_To_Topics,
    GSM_BC92_CommandType_Unsubscribe_From_Topics,
    GSM_BC92_CommandType_Publish_Messages,

    // FS Related Command(s)
    GSM_BC92_CommandType_List_Files,
    GSM_BC92_CommandType_Get_Data_Storage_Size,
    GSM_BC92_CommandType_Upload_File_To_Storage,
    GSM_BC92_CommandType_Download_File_From_Storage,
    GSM_BC92_CommandType_Delete_File_From_Storage,
    GSM_BC92_CommandType_Move_The_File_From_Ram_To_Ufs,
    GSM_BC92_CommandType_Open_The_File,
    GSM_BC92_CommandType_Read_The_Content_From_File,
    GSM_BC92_CommandType_Write_The_Content_To_File,
    GSM_BC92_CommandType_The_Current_Offset_Of_File,
    GSM_BC92_CommandType_Close_The_File,
    GSM_BC92_CommandType_Get_Offset_Of_The_File_Pointer,
    GSM_BC92_CommandType_Force_To_Write_Data_Remaining_In_The_File_Buffer,
    GSM_BC92_CommandType_Truncate_The_Specified_File_From_The_File_Pointer,
    GSM_BC92_CommandType_Rename_The_File,

    // SMS Related Command(s)
    GSM_BC92_CommandType_Select_SMS_Message_Format,
    GSM_BC92_CommandType_Delete_SMS_Message,
    GSM_BC92_CommandType_List_SMS_Messages_From_Preferred_Store,
    GSM_BC92_CommandType_Read_SMS_Message,
    GSM_BC92_CommandType_Send_SMS_Message,
    GSM_BC92_CommandType_Write_SMS_Message_To_Memory,
    GSM_BC92_CommandType_Send_SMS_Message_From_Storage,
    GSM_BC92_CommandType_Send_SMS_Command,
    GSM_BC92_CommandType_New_SMS_Message_Indications,
} GSM_BC92_CommandType_t;

typedef uint8_t GSM_BC92_CommandValue_t[ GSM_BC92_COMMAND_LENGTH_MAX ];

typedef struct GSM_BC92_Command
{
    GSM_BC92_CommandType_t Type;
    GSM_BC92_CommandValue_t Value;
} GSM_BC92_Command_t;

typedef enum GSM_BC92_ResponseType
{
    GSM_BC92_ResponseType_None = 0,

    // Any Response
    GSM_BC92_ResponseType_Unknown,

    // Powering On Response(s)
    GSM_BC92_ResponseType_Ready,

    // General Response(s)
    GSM_BC92_ResponseType_Ok,
    GSM_BC92_ResponseType_Timeout,
    GSM_BC92_ResponseType_Error,
    GSM_BC92_ResponseType_Echo,
    GSM_BC92_ResponseType_Report_Error,

    // Device Related Response(s)
    GSM_BC92_ResponseType_Device_Functionality,
    GSM_BC92_ResponseType_Device_Provider,
    GSM_BC92_ResponseType_Device_Type,
    GSM_BC92_ResponseType_Device_Manufacturer,
    GSM_BC92_ResponseType_Device_Software,
    GSM_BC92_ResponseType_Device_Serial,

    // Serial Related Response(s)
    GSM_BC92_ResponseType_Serial_Rate,
    GSM_BC92_ResponseType_Serial_Framing,
    GSM_BC92_ResponseType_Serial_Control,

    // SIM Related Response(s)
    GSM_BC92_ResponseType_SIM_Status,
    GSM_BC92_ResponseType_SIM_International_Mobile_Subscriber_Identity,
    GSM_BC92_ResponseType_SIM_Integrated_Circuit_Card_Identification,

    // Network Service Response(s)
    GSM_BC92_ResponseType_Signal_Quality_Report,
    GSM_BC92_ResponseType_GSM_Network_Registration_Status,
    GSM_BC92_ResponseType_GPRS_Network_Registration_Status,
    GSM_BC92_ResponseType_PS_Attach_or_Detach,
    GSM_BC92_ResponseType_Set_Default_PSD_Connection_Settings,
    GSM_BC92_ResponseType_Define_A_PDP_Context,
    GSM_BC92_ResponseType_PDP_Context_Activation_Or_Deactivation,
    GSM_BC92_ResponseType_Show_PDP_Addresses,

    // Socket Response(s)
    GSM_BC92_ResponseType_Open_Socket,
    GSM_BC92_ResponseType_Send_Text_String_Data,
    GSM_BC92_ResponseType_Retrieve_The_Received_Tcp_Ip_Data,
    GSM_BC92_ResponseType_Socket_UnsolicitedResultCode,

    // SMS Related Response(s)
    GSM_BC92_ResponseType_SMS_Received,
    GSM_BC92_ResponseType_SMS_Start,
    GSM_BC92_ResponseType_SMS_Sent,

    // Hardware Related Response(s)
    GSM_BC92_ResponseType_Normal_Power_Down,
    GSM_BC92_ResponseType_Current_Date_And_Time,
    GSM_BC92_ResponseType_Power_Supply_Voltage,
} GSM_BC92_ResponseType_t;

typedef uint8_t GSM_BC92_ResponseValue_t[ GSM_BC92_RESPONSE_LENGTH_MAX ];

typedef GSM_BC92_Status_t ( *GSM_BC92_ResponseHandler_t )( GSM_BC92_t BC92x );

typedef struct GSM_BC92_Response
{
    GSM_BC92_ResponseType_t Type;
    GSM_BC92_ResponseValue_t Value;
} GSM_BC92_Response_t;

typedef enum GSM_BC92_OperationType
{
    GSM_BC92_OperationType_None = 0,

    // Process Pre-Operation
    GSM_BC92_OperationType_Pending,

    // Basic Operation(s)
    GSM_BC92_OperationType_PowerOff,
    GSM_BC92_OperationType_PowerOn,
    GSM_BC92_OperationType_PowerOnWait,
    GSM_BC92_OperationType_ResetEnable,
    GSM_BC92_OperationType_ResetDisable,
    GSM_BC92_OperationType_PowerKeyEnable,
    GSM_BC92_OperationType_PowerKeyDisable,
    GSM_BC92_OperationType_InterruptKeyEnable,
    GSM_BC92_OperationType_InterruptKeyDisable,

    // General Operation(s)
    GSM_BC92_OperationType_Ping,
    GSM_BC92_OperationType_Display_Product_Identification_Information,
    GSM_BC92_OperationType_Set_Command_Echo_Mode,
    GSM_BC92_OperationType_Store_Current_Parameters_To_User_Defined_Profile,
    GSM_BC92_OperationType_Set_All_Parameters_To_Manufacturer_Defaults,
    GSM_BC92_OperationType_Request_Manufacturer_Identification,
    GSM_BC92_OperationType_Request_Model_Identification,
    GSM_BC92_OperationType_Request_Manufacturer_Revision,
    GSM_BC92_OperationType_Request_Product_Serial_Number,
    GSM_BC92_OperationType_Report_Mobile_Termination_Error,
    GSM_BC92_OperationType_Extended_Error_Report,
    GSM_BC92_OperationType_OperatorSelection,

    // Serial Interface Related Operation(s)
    GSM_BC92_OperationType_Set_TE_TA_Fixed_Local_Rate,
    GSM_BC92_OperationType_Set_TE_TA_Control_Character_Framing,
    GSM_BC92_OperationType_Set_TE_TA_Local_Data_Flow_Control,

    // SIM Related Operation(s)
    GSM_BC92_OperationType_Enter_Pin,
    GSM_BC92_OperationType_Request_International_Mobile_Subscriber_Identity,
    GSM_BC92_OperationType_USIM_Card_Identification,

    // Network Service Operation(s)
    GSM_BC92_OperationType_Signal_Quality_Report,
    GSM_BC92_OperationType_GSM_Network_Registration_Status,
    GSM_BC92_OperationType_GPRS_Network_Registration_Status,
    GSM_BC92_OperationType_PS_Attach_Or_Detach,
    GSM_BC92_OperationType_Set_Default_PSD_Connection_Settings,
    GSM_BC92_OperationType_Define_A_PDP_Context,
    GSM_BC92_OperationType_PDP_Context_Activation_Or_Deactivation,
    GSM_BC92_OperationType_Show_PDP_Addresses,

    // Socket Operation(s)
    GSM_BC92_OperationType_Open_A_Socket,
    GSM_BC92_OperationType_Send_Text_String_Data,
    GSM_BC92_OperationType_Retrieve_The_Received_Tcp_Ip_Data,

    // Hardware Related Operation(s)
    GSM_BC92_OperationType_Set_UE_Functionality,
    GSM_BC92_OperationType_Reset_The_Module,
    GSM_BC92_OperationType_Power_Off_The_Module,
    GSM_BC92_OperationType_Return_Current_Date_And_Time,
    GSM_BC92_OperationType_Query_Power_Supply_Voltage,

    // SMS Related Operation(s)
    GSM_BC92_OperationType_Select_SMS_Message_Format,
    GSM_BC92_OperationType_Send_SMS_Message,
} GSM_BC92_OperationType_t;

typedef GSM_BC92_Status_t ( *GSM_BC92_OperationHandler_t )( GSM_BC92_t BC92x );

/**
 * @brief GSM BC92 Operation Context
 *
 * @struct GSM_BC92_OperationContext_t
 */
typedef struct GSM_BC92_OperationContext
{
    union
    {
        struct
        {
            bool IsPGood;
        };

        struct
        {
            GSM_Address_t Address;
            GSM_Port_t Port;
        };
    };
} GSM_BC92_OperationContext_t;

typedef struct GSM_BC92_Operation
{
    GSM_BC92_OperationType_t Type;       ///< Type
    GSM_BC92_OperationHandler_t Handler; ///< Handler
    GSM_BC92_Status_t Status;            ///< Status
    TIM_Timestamp_t Timeout;             ///< Timeout
    GSM_BC92_OperationContext_t Context; ///< Context
} GSM_BC92_Operation_t;

typedef enum GSM_BC92_ProcessType
{
    GSM_BC92_ProcessType_None = 0,
    GSM_BC92_ProcessType_Command,
    GSM_BC92_ProcessType_Initialize,
    GSM_BC92_ProcessType_SocketOpen,
    GSM_BC92_ProcessType_SocketWrite,
    GSM_BC92_ProcessType_DeInitialize,
} GSM_BC92_ProcessType_t;

typedef GSM_BC92_Status_t ( *GSM_BC92_ProcessHandler_t )( GSM_BC92_t BC92x );

/**
 * @brief GSM BC92 Process Context
 *
 * @struct GSM_BC92_ProcessContext_t
 */
typedef struct GSM_BC92_ProcessContext
{
    GSM_BC92_Operation_t Operation; ///< Operation

    struct
    {
        GSM_Address_t Address;
        GSM_Port_t Port;
    } Argument;
} GSM_BC92_ProcessContext_t;

typedef struct GSM_BC92_Process
{
    GSM_BC92_ProcessType_t Type;       ///< Type
    GSM_BC92_ProcessHandler_t Handler; ///< Handler
    GSM_BC92_Status_t Status;          ///< Status
    GSM_BC92_ProcessContext_t Context; ///< Context
} GSM_BC92_Process_t;

typedef enum GSM_BC92_Event
{
    GSM_BC92_Event_None = 0,
    GSM_BC92_Event_UART_Success = UTIL_BIT( 0 ),
    GSM_BC92_Event_UART_Error = UTIL_BIT( 1 ),
} GSM_BC92_Event_t;

typedef struct GSM_BC92_Instance
{
    UART_t UARTx;

    GPIO_t PowerEnable;
    GPIO_t PowerGood;
    GPIO_t PowerKey;
    GPIO_t Reset;
    GPIO_t Interrupt;
    GPIO_t Indication;

    BUFFER_t Transmit;
    uint8_t TransmitContent[ GSM_BC92_TRANSMIT_BUFFER_SIZE ];

    BUFFER_t Receive;
    uint8_t ReceiveContent[ GSM_BC92_RECEIVE_BUFFER_SIZE ];

    GSM_BC92_Command_t Command;
    GSM_BC92_Response_t Response;

    GSM_BC92_Event_t Event;

    GSM_BC92_Process_t Process;

    GSM_BC92_OnComplete_t OnComplete;
    GSM_BC92_OnTime_t OnTime;
    GSM_BC92_OnVoltage_t OnVoltage;
    GSM_BC92_OnRSSI_t OnRSSI;
    GSM_BC92_OnSocketOpen_t OnSocketOpen;
    GSM_BC92_OnSocketClose_t OnSocketClose;

} GSM_BC92_Instance_t;

typedef struct GSM_BC92_Context
{
    TIM_Timestamp_t Timestamp;
    GSM_BC92_Instance_t Instance[ GSM_BC92_Count ];
} GSM_BC92_Context_t;

// #############################################################################
// #### Private Method(s) Prototype ############################################
// #############################################################################

static GSM_BC92_Status_t GSM_BC92_SetProcess( GSM_BC92_t BC92x, GSM_BC92_ProcessType_t ProcessType );

static GSM_BC92_Status_t GSM_BC92_ProcessCommand( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_ProcessInitialize( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_ProcessSocketOpen( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_ProcessDeInitialize( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationPowerOffExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationPowerOffResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationPowerOnExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationPowerOnResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationPowerOnWaitExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationPowerOnWaitResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationResetEnableExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationResetEnableResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationResetDisableExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationResetDisableResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyEnableExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyEnableResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyDisableExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyDisableResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyEnableExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyEnableResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyDisableExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyDisableResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Ping_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Ping_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_OperationOperatorSelectionExecute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_OperationOperatorSelectionResolve( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Display_Product_Identification_Information_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Display_Product_Identification_Information_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Set_Command_Echo_Mode_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_Command_Echo_Mode_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_Command_Echo_Mode_t GSM_BC92_Argument_Set_Command_Echo_Mode );

static GSM_BC92_Status_t GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile_t GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile );

static GSM_BC92_Status_t GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults_t GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults );

static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Identification_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Identification_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Request_Model_Identification_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Request_Model_Identification_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Revision_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Revision_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Request_Product_Serial_Number_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Request_Product_Serial_Number_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Request_Product_Serial_Number_t GSM_BC92_Argument_Request_Product_Serial_Number );

static GSM_BC92_Status_t GSM_BC92_Report_Mobile_Termination_Error_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Report_Mobile_Termination_Error_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error_t GSM_BC92_Argument_Report_Mobile_Termination_Error );

static GSM_BC92_Status_t GSM_BC92_Extended_Error_Report_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Extended_Error_Report_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate_t GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate );

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Control_Character_Framing_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Control_Character_Framing_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing_t GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing );

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control_t GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control );

static GSM_BC92_Status_t GSM_BC92_Enter_PIN_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Enter_PIN_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Enter_PIN_t GSM_BC92_Argument_Enter_PIN );

static GSM_BC92_Status_t GSM_BC92_Request_International_Mobile_Subscriber_Identity_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Request_International_Mobile_Subscriber_Identity_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_USIM_Card_Identification_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_USIM_Card_Identification_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Signal_Quality_Report_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Signal_Quality_Report_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_GSM_Network_Registration_Status_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_GSM_Network_Registration_Status_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status_t GSM_BC92_Argument_GSM_Network_Registration_Status );

static GSM_BC92_Status_t GSM_BC92_GPRS_Network_Registration_Status_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_GPRS_Network_Registration_Status_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status_t GSM_BC92_Argument_GPRS_Network_Registration_Status );

static GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PacketSwitched_t GSM_BC92_Argument_PacketSwitched );

static GSM_BC92_Status_t GSM_BC92_Set_Default_PSD_Connection_Settings_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_Default_PSD_Connection_Settings_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Define_A_PDP_Context_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Define_A_PDP_Context_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_t GSM_BC92_Argument_PDP_Context );

static GSM_BC92_Status_t GSM_BC92_PDP_Context_Activation_or_Deactivation_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_PDP_Context_Activation_or_Deactivation_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_State_t State );

static GSM_BC92_Status_t GSM_BC92_Show_PDP_Addresses_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Show_PDP_Addresses_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_t GSM_BC92_Argument_PDP_Context );

static GSM_BC92_Status_t GSM_BC92_Socket_Open_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Socket_Open_Execute( GSM_BC92_t BC92x, GSM_BC92_Socket_Address_t * Address, GSM_BC92_Socket_Port_t Port );

static GSM_BC92_Status_t GSM_BC92_Socket_Write_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Socket_Write_Execute( GSM_BC92_t BC92x, GSM_BC92_Data_t * Data, GSM_BC92_DataLength_t DataLength );

static GSM_BC92_Status_t GSM_BC92_Socket_Read_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Socket_Read_Execute( GSM_BC92_t BC92x, GSM_BC92_Data_t * Data, GSM_BC92_DataLength_t * DataLength );

static GSM_BC92_Status_t GSM_BC92_Set_UE_Functionality_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Set_UE_Functionality_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_UE_Functionality_t GSM_BC92_Argument_Set_UE_Functionality );

static GSM_BC92_Status_t GSM_BC92_Reset_The_Module_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Reset_The_Module_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Reset_The_Module_t GSM_BC92_Argument_Reset_The_Module );

static GSM_BC92_Status_t GSM_BC92_Power_Off_The_Module_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Power_Off_The_Module_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Power_Off_The_Module_t GSM_BC92_Argument_Power_Off_The_Module );

static GSM_BC92_Status_t GSM_BC92_Return_Current_Date_and_Time_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Return_Current_Date_and_Time_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Query_Power_Supply_Voltage_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Query_Power_Supply_Voltage_Execute( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Select_SMS_Message_Format_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Select_SMS_Message_Format_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Select_SMS_Message_Format_t GSM_BC92_Argument_Select_SMS_Message_Format );

static GSM_BC92_Status_t GSM_BC92_Send_SMS_Message_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Send_SMS_Message_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Send_SMS_Message_t GSM_BC92_Argument_Send_SMS_Message );

static GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach_Status_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_GSM_Registration_Status_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_GPRS_Registration_Status_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Result_Code_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_SMS_Received_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_SIM_Status_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Device_Functionality_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Device_Reset_Handler( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_UnSolicited_Handler( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Delay( GSM_BC92_t BC92x, uint32_t time_sec );

static GSM_BC92_Status_t GSM_BC92_IsReady( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Parse( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Read( GSM_BC92_t BC92x );

static GSM_BC92_Status_t GSM_BC92_Execute( GSM_BC92_t BC92x );
static GSM_BC92_Status_t GSM_BC92_Write( GSM_BC92_t BC92x );

// #############################################################################
// #### Private Variable(s) ####################################################
// #############################################################################

static GSM_BC92_Context_t GSM_BC92_Context;

// #############################################################################
// #### Private Method(s) ######################################################
// #############################################################################

static GSM_BC92_Status_t GSM_BC92_SetProcess( GSM_BC92_t BC92x, GSM_BC92_ProcessType_t ProcessType )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Process_Type=%d )", __FUNCTION__, BC92x, ProcessType );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( ProcessType )
        {
            case GSM_BC92_ProcessType_None:
                Process->Handler = NULL;
                break;

            case GSM_BC92_ProcessType_Command:
                Process->Handler = GSM_BC92_ProcessCommand;
                break;

            case GSM_BC92_ProcessType_Initialize:
                Process->Handler = GSM_BC92_ProcessInitialize;
                break;

            case GSM_BC92_ProcessType_SocketOpen:
                Process->Handler = GSM_BC92_ProcessSocketOpen;
                break;

            case GSM_BC92_ProcessType_DeInitialize:
                Process->Handler = GSM_BC92_ProcessDeInitialize;
                break;

            default:
                GSM_Warning( "%s Not Handled Type %d", __FUNCTION__, ProcessType );
                Status = GSM_BC92_Status_NotSupported;
                break;
        }
        if ( Status != GSM_BC92_Status_Success )
        {
            break;
        }

        Process->Type = ProcessType;
        Process->Status = GSM_BC92_Status_Success;

        Operation->Handler = NULL;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;

        switch ( ProcessType )
        {
            case GSM_BC92_ProcessType_Command:
                // Externally Handled Operation
                break;

            case GSM_BC92_ProcessType_None:
                Operation->Type = GSM_BC92_OperationType_None;
                break;

            default:
                Operation->Type = GSM_BC92_OperationType_Pending;
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_ProcessCommand( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Process->Type != GSM_BC92_ProcessType_Command )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Process->Type, GSM_BC92_ProcessType_Command );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( Operation->Handler != NULL )
        {
            // Operation In-progress
            break;
        }

        if ( Operation->Status != GSM_BC92_Status_Success )
        {
            Process->Status = Operation->Status;
            Operation->Type = GSM_BC92_OperationType_None;
        }

        switch ( Operation->Type )
        {
            case GSM_BC92_OperationType_Pending:
            case GSM_BC92_OperationType_None:
            default:
                if ( Instance->OnComplete.Callback != NULL )
                {
                    Instance->OnComplete.Callback( BC92x, Process->Status, Instance->OnComplete.Context );
                }
                Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_None );
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_ProcessInitialize( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Process->Type != GSM_BC92_ProcessType_Initialize )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Process->Type, GSM_BC92_ProcessType_Initialize );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( Operation->Handler != NULL )
        {
            // Operation In-progress
            break;
        }

        if ( Operation->Status != GSM_BC92_Status_Success )
        {
            Process->Status = Operation->Status;
            Operation->Type = GSM_BC92_OperationType_None;
        }

        switch ( Operation->Type )
        {
            case GSM_BC92_OperationType_Pending:
                Operation->Status = GSM_BC92_OperationPowerOffExecute( BC92x );
                break;

            case GSM_BC92_OperationType_PowerOff:
                Operation->Status = GSM_BC92_OperationResetEnableExecute( BC92x );
                break;

            case GSM_BC92_OperationType_ResetEnable:
                Operation->Status = GSM_BC92_OperationPowerOnExecute( BC92x );
                break;

            case GSM_BC92_OperationType_PowerOn:
                Operation->Status = GSM_BC92_OperationPowerOnWaitExecute( BC92x );
                break;

            case GSM_BC92_OperationType_PowerOnWait:
                Operation->Status = GSM_BC92_OperationResetDisableExecute( BC92x );
                break;

            case GSM_BC92_OperationType_ResetDisable:
                //                Operation->Status = GSM_BC92_OperationInterruptKeyEnableExecute( BC92x );
                //                break;
                //
                //            case GSM_BC92_OperationType_InterruptKeyEnable:
                //                Operation->Status = GSM_BC92_OperationPowerKeyEnableExecute( BC92x );
                //                break;
                //
                //            case GSM_BC92_OperationType_PowerKeyEnable:
                //                Operation->Status = GSM_BC92_OperationPowerKeyDisableExecute( BC92x );
                //                break;
                //
                //            case GSM_BC92_OperationType_PowerKeyDisable:
                // TODO On power on, active baud-rate shall be detected dynamically then reconfigured to a desired baud-rate
                //      Then perform a second reset and continue by the desired baud-rate
                //        Operation->Status = GSM_BC92_Ping_Execute( BC92x );
                //        break;
                //      case GSM_BC92_OperationType_Ping:
                switch ( Instance->Response.Type )
                {
                    case GSM_BC92_ResponseType_Ready:
                        // If First Power On, Skip Reset
                        Operation->Type = GSM_BC92_OperationType_Reset_The_Module;
                        break;
                    default:
                        // Otherwise, Reset
                        Operation->Status = GSM_BC92_Reset_The_Module_Execute( BC92x, GSM_BC92_Argument_Reset_The_Module_Immediate );
                        break;
                }
                break;

            case GSM_BC92_OperationType_Reset_The_Module:
                Operation->Status = GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Execute( BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults_0 );
                break;

            case GSM_BC92_OperationType_Set_All_Parameters_To_Manufacturer_Defaults:
                Operation->Status = GSM_BC92_Set_Command_Echo_Mode_Execute( BC92x, GSM_BC92_Argument_Set_Command_Echo_Mode_Off );
                break;

            case GSM_BC92_OperationType_Set_Command_Echo_Mode:
                Operation->Status = GSM_BC92_GSM_Network_Registration_Status_Execute( BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status_Enable_With_Location );
                break;

            case GSM_BC92_OperationType_GSM_Network_Registration_Status:
                Operation->Status = GSM_BC92_GPRS_Network_Registration_Status_Execute( BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status_Enable_With_Location );
                break;

            case GSM_BC92_OperationType_GPRS_Network_Registration_Status:
                //        Operation->Status = GSM_BC92_Set_TE_TA_Control_Character_Framing_Execute( BC92x, ( GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing_t ){ GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing_Format_8_Data_0_Parity_1_Stop, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing_Parity_Space } );
                //        break;
                //      case GSM_BC92_OperationType_Set_TE_TA_Control_Character_Framing:
                Operation->Status = GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Execute( BC92x, ( GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control_t ) { GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control_TE_None, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control_TA_None } );
                break;

            case GSM_BC92_OperationType_Set_TE_TA_Local_Data_Flow_Control:
                //        Operation->Status = GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Execute( BC92x, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate_57600 );
                //        break;
                //      case GSM_BC92_OperationType_Set_TE_TA_Fixed_Local_Rate:
                //        Operation->Status = GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Execute( BC92x, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile_0 );
                //        break;
                //      case GSM_BC92_OperationType_Store_Current_Parameters_To_User_Defined_Profile:
                Operation->Status = GSM_BC92_Display_Product_Identification_Information_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Display_Product_Identification_Information:
                Operation->Status = GSM_BC92_Request_Manufacturer_Identification_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Request_Manufacturer_Identification:
                Operation->Status = GSM_BC92_Request_Model_Identification_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Request_Model_Identification:
                Operation->Status = GSM_BC92_Request_Manufacturer_Revision_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Request_Manufacturer_Revision:
                Operation->Status = GSM_BC92_Request_Product_Serial_Number_Execute( BC92x, GSM_BC92_Argument_Request_Product_Serial_Number_IMEI );
                break;

            case GSM_BC92_OperationType_Request_Product_Serial_Number:
                Operation->Status = GSM_BC92_Request_International_Mobile_Subscriber_Identity_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Request_International_Mobile_Subscriber_Identity:
                Operation->Status = GSM_BC92_USIM_Card_Identification_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_USIM_Card_Identification:
                Operation->Status = GSM_BC92_Report_Mobile_Termination_Error_Execute( BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error_Disable );
                break;

            case GSM_BC92_OperationType_Report_Mobile_Termination_Error:
                Operation->Status = GSM_BC92_Extended_Error_Report_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Extended_Error_Report:
                Operation->Status = GSM_BC92_Set_UE_Functionality_Execute( BC92x, ( GSM_BC92_Argument_Set_UE_Functionality_t ) { GSM_BC92_Argument_Set_UE_Functionality_Level_Full, GSM_BC92_Argument_Set_UE_Functionality_Reset_Disable } );
                break;

            case GSM_BC92_OperationType_Set_UE_Functionality:
                Operation->Status = GSM_BC92_Signal_Quality_Report_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Signal_Quality_Report:
                Operation->Status = GSM_BC92_Return_Current_Date_and_Time_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Return_Current_Date_And_Time:
                Operation->Status = GSM_BC92_Query_Power_Supply_Voltage_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Query_Power_Supply_Voltage:
                Operation->Status = GSM_BC92_Select_SMS_Message_Format_Execute( BC92x, GSM_BC92_Argument_Select_SMS_Message_Format_Text );
                break;

            case GSM_BC92_OperationType_Select_SMS_Message_Format:
                Operation->Status = GSM_BC92_Set_Default_PSD_Connection_Settings_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Set_Default_PSD_Connection_Settings:
                Operation->Status = GSM_BC92_Define_A_PDP_Context_Execute( BC92x, GSM_BC92_Argument_PDP_Context_1 );
                break;

            case GSM_BC92_OperationType_Define_A_PDP_Context:
                //        Operation->Status = GSM_BC92_Show_PDP_Addresses_Execute( BC92x, GSM_BC92_Argument_PDP_Context_1 );
                //        break;
                //      case GSM_BC92_OperationType_Show_PDP_Addresses:
                //        Operation->Status = GSM_BC92_PS_Attach_or_Detach_Execute( BC92x, GSM_BC92_Argument_PacketSwitched_Attach );
                //        break;
                //      case GSM_BC92_OperationType_PS_Attach_Or_Detach:
            case GSM_BC92_OperationType_None:
            default:
                if ( Instance->OnComplete.Callback != NULL )
                {
                    Instance->OnComplete.Callback( BC92x, Process->Status, Instance->OnComplete.Context );
                }
                Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_None );
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_ProcessSocketOpen( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Process->Type != GSM_BC92_ProcessType_SocketOpen )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Process->Type, GSM_BC92_ProcessType_SocketOpen );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( Operation->Handler != NULL )
        {
            // Operation In-progress
            break;
        }

        if ( Operation->Status != GSM_BC92_Status_Success )
        {
            Process->Status = Operation->Status;
            Operation->Type = GSM_BC92_OperationType_None;
        }

        switch ( Operation->Type )
        {
            case GSM_BC92_OperationType_Pending:
                Operation->Status = GSM_BC92_PDP_Context_Activation_or_Deactivation_Execute( BC92x, GSM_BC92_Argument_PDP_Context_State_Activate );
                break;

            case GSM_BC92_OperationType_PDP_Context_Activation_Or_Deactivation:
                Operation->Status = GSM_BC92_Signal_Quality_Report_Execute( BC92x );
                break;

            case GSM_BC92_OperationType_Signal_Quality_Report:
                Operation->Status = GSM_BC92_Socket_Open_Execute( BC92x, Process->Context.Argument.Address, Process->Context.Argument.Port );
                break;

            case GSM_BC92_OperationType_Open_A_Socket:
            case GSM_BC92_OperationType_None:
            default:
                if ( Instance->OnComplete.Callback != NULL )
                {
                    Instance->OnComplete.Callback( BC92x, Process->Status, Instance->OnComplete.Context );
                }
                Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_None );
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_ProcessDeInitialize( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Process->Type != GSM_BC92_ProcessType_DeInitialize )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Process->Type, GSM_BC92_ProcessType_DeInitialize );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( Operation->Handler != NULL )
        {
            // Operation In-progress
            break;
        }

        if ( Operation->Status != GSM_BC92_Status_Success )
        {
            Process->Status = Operation->Status;
            Operation->Type = GSM_BC92_OperationType_None;
        }

        switch ( Operation->Type )
        {
            case GSM_BC92_OperationType_Pending:
                Operation->Status = GSM_BC92_OperationPowerOffExecute( BC92x );
                break;

            case GSM_BC92_OperationType_PowerOff:
            case GSM_BC92_OperationType_None:
            default:
                if ( Instance->OnComplete.Callback != NULL )
                {
                    Instance->OnComplete.Callback( BC92x, Process->Status, Instance->OnComplete.Context );
                }
                Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_None );
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerOffExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        Operation->Context.IsPGood = true;
        if ( GPIO_Write( Instance->PowerEnable, GPIO_Value_Low ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_PowerOff;
        Operation->Handler = GSM_BC92_OperationPowerOffResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerOffResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PowerOff )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PowerOff );
            Status = GSM_BC92_Status_Error;
            break;
        }

        GPIO_Value_t GPIO_Value = GPIO_Value_High;
        if ( GPIO_Read( Instance->PowerGood, &GPIO_Value ) == GPIO_Status_Success )
        {
            switch ( GPIO_Value )
            {
                case GPIO_Value_Low:
                    if ( Operation->Context.IsPGood )
                    {
                        Operation->Context.IsPGood = false;
                        GSM_Debug( "PGOOD Down" );
                    }
                    break;

                case GPIO_Value_High:
                    break;

                default:
                    break;
            }
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );
    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerOnExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        Operation->Context.IsPGood = false;
        if ( GPIO_Write( Instance->PowerEnable, GPIO_Value_High ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_PowerOn;
        Operation->Handler = GSM_BC92_OperationPowerOnResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerOnResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PowerOn )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PowerOn );
            Status = GSM_BC92_Status_Error;
            break;
        }

        GPIO_Value_t GPIO_Value = GPIO_Value_Low;
        if ( GPIO_Read( Instance->PowerGood, &GPIO_Value ) == GPIO_Status_Success )
        {
            switch ( GPIO_Value )
            {
                case GPIO_Value_Low:
                    break;

                case GPIO_Value_High:
                    if ( !Operation->Context.IsPGood )
                    {
                        Operation->Context.IsPGood = true;
                        GSM_Debug( "PGOOD Up" );
                    }
                    break;

                default:
                    break;
            }
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "RDY", UTIL_SizeOfWithoutNull( "RDY" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ready;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerOnWaitExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        // @note nothing to be executed, just waiting a bit after power on

        Operation->Type = GSM_BC92_OperationType_PowerOnWait;
        Operation->Handler = GSM_BC92_OperationPowerOnWaitResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 1 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerOnWaitResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PowerOnWait )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PowerOnWait );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationResetEnableExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( GPIO_Write( Instance->Reset, GSM_BC92_TE_B ? GPIO_Value_High : GPIO_Value_Low ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_ResetEnable;
        Operation->Handler = GSM_BC92_OperationResetEnableResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationResetEnableResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_ResetEnable )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_ResetEnable );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationResetDisableExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( GPIO_Write( Instance->Reset, GSM_BC92_TE_B ? GPIO_Value_Low : GPIO_Value_High ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_ResetDisable;
        Operation->Handler = GSM_BC92_OperationResetDisableResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationResetDisableResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_ResetDisable )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_ResetDisable );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "RDY", UTIL_SizeOfWithoutNull( "RDY" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ready;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyEnableExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( GPIO_Write( Instance->PowerKey, GPIO_Value_Low ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_PowerKeyEnable;
        Operation->Handler = GSM_BC92_OperationPowerKeyEnableResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyEnableResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PowerKeyEnable )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PowerKeyEnable );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyDisableExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( GPIO_Write( Instance->PowerKey, GPIO_Value_High ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_PowerKeyDisable;
        Operation->Handler = GSM_BC92_OperationPowerKeyDisableResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 1 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationPowerKeyDisableResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PowerKeyDisable )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PowerKeyDisable );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyEnableExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( GPIO_Write( Instance->Interrupt, GPIO_Value_Low ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_InterruptKeyEnable;
        Operation->Handler = GSM_BC92_OperationInterruptKeyEnableResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyEnableResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_InterruptKeyEnable )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_InterruptKeyEnable );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyDisableExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( GPIO_Write( Instance->Interrupt, GPIO_Value_High ) != GPIO_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Operation->Type = GSM_BC92_OperationType_InterruptKeyDisable;
        Operation->Handler = GSM_BC92_OperationInterruptKeyDisableResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationInterruptKeyDisableResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_InterruptKeyDisable )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_InterruptKeyDisable );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Success; // Considered as `GSM_BC92_Status_Success` not as `GSM_BC92_Status_Timeout` intentionally as this operation is GPIO operation
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Ping_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Ping )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Ping );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT", UTIL_SizeOfWithoutNull( "AT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Ping_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Ping;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Ping;
        Operation->Handler = GSM_BC92_Ping_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationOperatorSelectionExecute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+COPS";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=?", command );
        Instance->Command.Type = GSM_BC92_CommandType_OperatorSelection;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_OperatorSelection;
        Operation->Handler = GSM_BC92_OperationOperatorSelectionResolve;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 30 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_OperationOperatorSelectionResolve( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_OperatorSelection )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_OperatorSelection );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+COPS", UTIL_SizeOfWithoutNull( "AT+COPS" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Display_Product_Identification_Information_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Display_Product_Identification_Information )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Display_Product_Identification_Information );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "Quectel_Ltd", UTIL_SizeOfWithoutNull( "Quectel_Ltd" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Provider;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "Quectel_BC92", UTIL_SizeOfWithoutNull( "Quectel_BC92" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Type;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "Revision", UTIL_SizeOfWithoutNull( "Revision" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Software;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ATI", UTIL_SizeOfWithoutNull( "ATI" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Display_Product_Identification_Information_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "I";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Display_Product_Identification_Information;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Display_Product_Identification_Information;
        Operation->Handler = GSM_BC92_Display_Product_Identification_Information_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_Command_Echo_Mode_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_Command_Echo_Mode )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_Command_Echo_Mode );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "ATE", UTIL_SizeOfWithoutNull( "ATE" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;
                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_Command_Echo_Mode_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_Command_Echo_Mode_t GSM_BC92_Argument_Set_Command_Echo_Mode )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "E";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s%d", command, GSM_BC92_Argument_Set_Command_Echo_Mode );
        Instance->Command.Type = GSM_BC92_CommandType_Set_Command_Echo_Mode;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Set_Command_Echo_Mode;
        Operation->Handler = GSM_BC92_Set_Command_Echo_Mode_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Store_Current_Parameters_To_User_Defined_Profile )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Store_Current_Parameters_To_User_Defined_Profile );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT&W", UTIL_SizeOfWithoutNull( "AT&W" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile_t GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, User_Defined_Profile=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "&W";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s%d", command, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile );
        Instance->Command.Type = GSM_BC92_CommandType_Store_Current_Parameters_To_User_Defined_Profile;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Store_Current_Parameters_To_User_Defined_Profile;
        Operation->Handler = GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_All_Parameters_To_Manufacturer_Defaults )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_All_Parameters_To_Manufacturer_Defaults );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT&F", UTIL_SizeOfWithoutNull( "AT&F" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;
                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults_t GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Manufacturer_Profile=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "&F";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s%d", command, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults );
        Instance->Command.Type = GSM_BC92_CommandType_Set_All_Parameters_To_Manufacturer_Defaults;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
        Operation->Type = GSM_BC92_OperationType_Set_All_Parameters_To_Manufacturer_Defaults;
        Operation->Handler = GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Identification_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Request_Manufacturer_Identification )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Request_Manufacturer_Identification );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "Quectel_Ltd", UTIL_SizeOfWithoutNull( "Quectel_Ltd" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Provider;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "Quectel_BC92", UTIL_SizeOfWithoutNull( "Quectel_BC92" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Type;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "Revision", UTIL_SizeOfWithoutNull( "Revision" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Manufacturer;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGMI", UTIL_SizeOfWithoutNull( "AT+CGMI" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Identification_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGMI";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Request_Manufacturer_Identification;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Request_Manufacturer_Identification;
        Operation->Handler = GSM_BC92_Request_Manufacturer_Identification_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 5 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Model_Identification_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Request_Model_Identification )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Request_Model_Identification );

            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "Quectel_BC92", UTIL_SizeOfWithoutNull( "Quectel_BC92" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Type;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGMM", UTIL_SizeOfWithoutNull( "AT+CGMM" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Model_Identification_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGMM";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Request_Model_Identification;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Request_Model_Identification;
        Operation->Handler = GSM_BC92_Request_Model_Identification_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Revision_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Request_Manufacturer_Revision )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Request_Manufacturer_Revision );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "Revision", UTIL_SizeOfWithoutNull( "Revision" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Software;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGMR", UTIL_SizeOfWithoutNull( "AT+CGMR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Revision_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGMR";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Request_Manufacturer_Revision;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Request_Manufacturer_Revision;
        Operation->Handler = GSM_BC92_Request_Manufacturer_Revision_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );
    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Product_Serial_Number_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Request_Product_Serial_Number )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Request_Product_Serial_Number );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "+CGSN", UTIL_SizeOfWithoutNull( "+CGSN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Serial;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGSN", UTIL_SizeOfWithoutNull( "AT+CGSN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;
                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_Product_Serial_Number_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Request_Product_Serial_Number_t GSM_BC92_Argument_Request_Product_Serial_Number )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Product_Serial_Number=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Request_Product_Serial_Number );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGSN";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_Request_Product_Serial_Number );
        Instance->Command.Type = GSM_BC92_CommandType_Request_Product_Serial_Number;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Request_Product_Serial_Number;
        Operation->Handler = GSM_BC92_Request_Product_Serial_Number_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Report_Mobile_Termination_Error_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Report_Mobile_Termination_Error )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Report_Mobile_Termination_Error );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CMEE", UTIL_SizeOfWithoutNull( "AT+CMEE" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Report_Mobile_Termination_Error_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error_t GSM_BC92_Argument_Report_Mobile_Termination_Error )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Report_Mobile_Termination_Error=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CMEE";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_Report_Mobile_Termination_Error );
        Instance->Command.Type = GSM_BC92_CommandType_Report_Mobile_Termination_Error;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Report_Mobile_Termination_Error;
        Operation->Handler = GSM_BC92_Report_Mobile_Termination_Error_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Extended_Error_Report_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Extended_Error_Report )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Extended_Error_Report );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CEER", UTIL_SizeOfWithoutNull( "AT+CEER" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CEER", UTIL_SizeOfWithoutNull( "+CEER" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Report_Error;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Extended_Error_Report_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CEER";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Extended_Error_Report;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Extended_Error_Report;
        Operation->Handler = GSM_BC92_Extended_Error_Report_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 3 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_TE_TA_Fixed_Local_Rate )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_TE_TA_Fixed_Local_Rate );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+IPR", UTIL_SizeOfWithoutNull( "AT+IPR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+IPR", UTIL_SizeOfWithoutNull( "+IPR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Serial_Rate;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate_t GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+IPR";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate );
        Instance->Command.Type = GSM_BC92_CommandType_Set_TE_TA_Fixed_Local_Rate;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Set_TE_TA_Fixed_Local_Rate;
        Operation->Handler = GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Control_Character_Framing_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_TE_TA_Control_Character_Framing )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_TE_TA_Control_Character_Framing );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+ICF", UTIL_SizeOfWithoutNull( "AT+ICF" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+ICF", UTIL_SizeOfWithoutNull( "+ICF" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Serial_Framing;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Control_Character_Framing_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing_t GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Format=%d, Parity=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing.Format, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing.Parity );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+ICF";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d,%d", command, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing.Format, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing.Parity );
        Instance->Command.Type = GSM_BC92_CommandType_Set_TE_TA_Control_Character_Framing;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Set_TE_TA_Control_Character_Framing;
        Operation->Handler = GSM_BC92_Set_TE_TA_Control_Character_Framing_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_TE_TA_Local_Data_Flow_Control )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_TE_TA_Local_Data_Flow_Control );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+IFC", UTIL_SizeOfWithoutNull( "AT+IFC" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+IFC", UTIL_SizeOfWithoutNull( "+IFC" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Serial_Control;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control_t GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Flow_Control_TE=%d, Flow_Control_TA=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control.TE, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control.TA );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+IFC";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d,%d", command, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control.TE, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control.TA );
        Instance->Command.Type = GSM_BC92_CommandType_Set_TE_TA_Local_Data_Flow_Control;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Set_TE_TA_Local_Data_Flow_Control;
        Operation->Handler = GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Enter_PIN_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Enter_Pin )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Enter_Pin );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CPIN", UTIL_SizeOfWithoutNull( "AT+CPIN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CPIN", UTIL_SizeOfWithoutNull( "+CPIN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_SIM_Status;
                        Operation->Status = GSM_BC92_Status_Success;
                        GSM_BC92_SIM_Status_Handler( BC92x );
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Enter_PIN_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Enter_PIN_t GSM_BC92_Argument_Enter_PIN )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PIN=%s )", __FUNCTION__, BC92x, GSM_BC92_Argument_Enter_PIN );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CPIN";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%s", command, GSM_BC92_Argument_Enter_PIN );
        Instance->Command.Type = GSM_BC92_CommandType_Enter_Pin;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Enter_Pin;
        Operation->Handler = GSM_BC92_Enter_PIN_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_International_Mobile_Subscriber_Identity_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Request_International_Mobile_Subscriber_Identity )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Request_International_Mobile_Subscriber_Identity );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                        break;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                        break;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CIMI", UTIL_SizeOfWithoutNull( "AT+CIMI" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                        break;
                    }
                    if ( memcmp( Instance->Response.Value, "", UTIL_SizeOfWithoutNull( "" ) ) == 0 )
                    {
                        // FIXME Matches Any String
                        Instance->Response.Type = GSM_BC92_ResponseType_SIM_International_Mobile_Subscriber_Identity;
                        Operation->Status = GSM_BC92_Status_Success;
                        // TODO Could it be useful to report Mobile Country Codes (MCC), Mobile Network Codes (MNC), and others ?
                        if ( memcmp( Instance->Response.Value, "60201", UTIL_SizeOfWithoutNull( "60201" ) ) == 0 )
                        {
                            GSM_Debug( "SIM Operator: Orange" );
                        }
                        else if ( memcmp( Instance->Response.Value, "60202", UTIL_SizeOfWithoutNull( "60202" ) ) == 0 )
                        {
                            GSM_Debug( "SIM Operator: Vodafone" );
                        }
                        else if ( memcmp( Instance->Response.Value, "60203", UTIL_SizeOfWithoutNull( "60203" ) ) == 0 )
                        {
                            GSM_Debug( "SIM Operator: E&" );
                        }
                        else if ( memcmp( Instance->Response.Value, "60204", UTIL_SizeOfWithoutNull( "60204" ) ) == 0 )
                        {
                            GSM_Debug( "SIM Operator: WE" );
                        }
                        else
                        {
                            GSM_Debug( "SIM Operator: Unknown" );
                        }
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Request_International_Mobile_Subscriber_Identity_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CIMI";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Request_International_Mobile_Subscriber_Identity;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Request_International_Mobile_Subscriber_Identity;
        Operation->Handler = GSM_BC92_Request_International_Mobile_Subscriber_Identity_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_USIM_Card_Identification_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_USIM_Card_Identification )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_USIM_Card_Identification );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QCCID", UTIL_SizeOfWithoutNull( "AT+QCCID" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+QCCID", UTIL_SizeOfWithoutNull( "+QCCID" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_SIM_Integrated_Circuit_Card_Identification;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;
                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_USIM_Card_Identification_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QCCID";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_USIM_Card_Identification;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_USIM_Card_Identification;
        Operation->Handler = GSM_BC92_USIM_Card_Identification_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Signal_Quality_Report_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Signal_Quality_Report )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Signal_Quality_Report );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CSQ", UTIL_SizeOfWithoutNull( "AT+CSQ" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CSQ", UTIL_SizeOfWithoutNull( "+CSQ" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Signal_Quality_Report;
                        Operation->Status = GSM_BC92_Status_Success;

                        int rssi;
                        sscanf( ( char * ) Instance->Response.Value, "+CSQ: %d", &rssi );

                        if ( Instance->OnRSSI.Callback != NULL )
                        {
                            Instance->OnRSSI.Callback( BC92x, rssi, Instance->OnRSSI.Context );
                        }
                    }
                    // Unsolicited Response(s)
                    break;
                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Signal_Quality_Report_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CSQ";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Signal_Quality_Report;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Signal_Quality_Report;
        Operation->Handler = GSM_BC92_Signal_Quality_Report_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );
    return Status;
}

static GSM_BC92_Status_t GSM_BC92_GSM_Network_Registration_Status_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_GSM_Network_Registration_Status )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_GSM_Network_Registration_Status );

            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CREG", UTIL_SizeOfWithoutNull( "AT+CREG" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CREG", UTIL_SizeOfWithoutNull( "+CREG" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_GSM_Network_Registration_Status;
                        Operation->Status = GSM_BC92_Status_Success;
                        GSM_BC92_GSM_Registration_Status_Handler( BC92x );
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_GSM_Network_Registration_Status_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status_t GSM_BC92_Argument_GSM_Network_Registration_Status )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Registration_Status=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CREG";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_GSM_Network_Registration_Status );
        Instance->Command.Type = GSM_BC92_CommandType_GSM_Network_Registration_Status;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_GSM_Network_Registration_Status;
        Operation->Handler = GSM_BC92_GSM_Network_Registration_Status_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_GPRS_Network_Registration_Status_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_GPRS_Network_Registration_Status )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_GPRS_Network_Registration_Status );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGREG", UTIL_SizeOfWithoutNull( "AT+CGREG" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CGREG", UTIL_SizeOfWithoutNull( "+GCREG" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_GPRS_Network_Registration_Status;
                        Operation->Status = GSM_BC92_Status_Success;
                        GSM_BC92_GPRS_Registration_Status_Handler( BC92x );
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_GPRS_Network_Registration_Status_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status_t GSM_BC92_Argument_GPRS_Network_Registration_Status )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Registration_Status=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGREG";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_GPRS_Network_Registration_Status );
        Instance->Command.Type = GSM_BC92_CommandType_GPRS_Network_Registration_Status;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_GPRS_Network_Registration_Status;
        Operation->Handler = GSM_BC92_GPRS_Network_Registration_Status_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );
    return Status;
}

static GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PS_Attach_Or_Detach )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PS_Attach_Or_Detach );

            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGATT", UTIL_SizeOfWithoutNull( "AT+CGATT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CGATT", UTIL_SizeOfWithoutNull( "+CGATT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_PS_Attach_or_Detach;
                        Operation->Status = GSM_BC92_Status_Success;
                        GSM_BC92_PS_Attach_or_Detach_Status_Handler( BC92x );
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PacketSwitched_t GSM_BC92_Argument_PacketSwitched )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PacketSwitched=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_PacketSwitched );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGATT";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_PacketSwitched );
        Instance->Command.Type = GSM_BC92_CommandType_PS_Attach_Or_Detach;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_PS_Attach_Or_Detach;
        Operation->Handler = GSM_BC92_PS_Attach_or_Detach_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 120 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_Default_PSD_Connection_Settings_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_Default_PSD_Connection_Settings )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_Default_PSD_Connection_Settings );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QCGDEFCONT", UTIL_SizeOfWithoutNull( "AT+QCGDEFCONT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+QCGDEFCONT", UTIL_SizeOfWithoutNull( "+QCGDEFCONT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Set_Default_PSD_Connection_Settings;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_Default_PSD_Connection_Settings_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QCGDEFCONT";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=\"%s\"", command, "IPV4V6" );
        Instance->Command.Type = GSM_BC92_CommandType_Set_Default_PSD_Connection_Settings;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Set_Default_PSD_Connection_Settings;
        Operation->Handler = GSM_BC92_Set_Default_PSD_Connection_Settings_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Define_A_PDP_Context_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Define_A_PDP_Context )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Define_A_PDP_Context );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGDCONT", UTIL_SizeOfWithoutNull( "AT+CGDCONT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CGDCONT", UTIL_SizeOfWithoutNull( "+CGDCONT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Define_A_PDP_Context;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Define_A_PDP_Context_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_t GSM_BC92_Argument_PDP_Context )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PDP_Context=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_PDP_Context );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGDCONT";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d,\"IP\"", command, GSM_BC92_Argument_PDP_Context );
        Instance->Command.Type = GSM_BC92_CommandType_Define_A_PDP_Context;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Define_A_PDP_Context;
        Operation->Handler = GSM_BC92_Define_A_PDP_Context_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_PDP_Context_Activation_or_Deactivation_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_PDP_Context_Activation_Or_Deactivation )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_PDP_Context_Activation_Or_Deactivation );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGACT", UTIL_SizeOfWithoutNull( "AT+CGACT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CGACT", UTIL_SizeOfWithoutNull( "+CGACT" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_PDP_Context_Activation_Or_Deactivation;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_PDP_Context_Activation_or_Deactivation_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_State_t State )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, State=%d )", __FUNCTION__, BC92x, State );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGACT";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, State );
        Instance->Command.Type = GSM_BC92_CommandType_PDP_Context_Activation_Or_Deactivation;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_PDP_Context_Activation_Or_Deactivation;
        Operation->Handler = GSM_BC92_PDP_Context_Activation_or_Deactivation_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 30 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Show_PDP_Addresses_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Show_PDP_Addresses )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Show_PDP_Addresses );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CGPADDR", UTIL_SizeOfWithoutNull( "AT+CGPADDR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CGPADDR", UTIL_SizeOfWithoutNull( "+CGPADDR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Show_PDP_Addresses;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Show_PDP_Addresses_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_t GSM_BC92_Argument_PDP_Context )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PDP_Address=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_PDP_Context );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CGPADDR";
        // FIXME Use the following
        //    UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_PDP_Context );
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Show_PDP_Addresses;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Show_PDP_Addresses;
        Operation->Handler = GSM_BC92_Show_PDP_Addresses_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Socket_Open_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Open_A_Socket )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Open_A_Socket );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QIOPEN", UTIL_SizeOfWithoutNull( "AT+QIOPEN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+QIOPEN", UTIL_SizeOfWithoutNull( "+QIOPEN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Open_Socket;
                        Operation->Handler = NULL;

                        int32_t socket_id = 0;
                        int32_t result = 0;
                        sscanf( Instance->Response.Value, "+QIOPEN: %ld,%ld", &socket_id, &result );

                        switch ( result )
                        {
                            case 0:
                            case 563:
                                Operation->Status = GSM_BC92_Status_Success;
                                break;
                            default:
                                Operation->Status = GSM_BC92_Status_Error;
                                break;
                        }

                        // FIXME Determine when to report socket open or not, and how to indicate errors
                        if ( Instance->OnSocketOpen.Callback != NULL )
                        {
                            Instance->OnSocketOpen.Callback( BC92x, Instance->OnSocketOpen.Context );
                        }
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Socket_Open_Execute( GSM_BC92_t BC92x, GSM_BC92_Socket_Address_t * Address, GSM_BC92_Socket_Port_t Port )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Address=%s, Port=%d )", __FUNCTION__, BC92x, Address, Port );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QIOPEN";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=1,0,\"TCP\",\"%s\",%d", command, Address, Port );
        Instance->Command.Type = GSM_BC92_CommandType_Open_A_Socket;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Open_A_Socket;
        Operation->Handler = GSM_BC92_Socket_Open_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Socket_Write_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Send_Text_String_Data )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Send_Text_String_Data );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QISEND", UTIL_SizeOfWithoutNull( "AT+QISEND" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "SEND OK", UTIL_SizeOfWithoutNull( "SEND OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Send_Text_String_Data;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                        // TODO Data Send Success Callback
                    }
                    if ( memcmp( Instance->Response.Value, "SEND FAIL", UTIL_SizeOfWithoutNull( "SEND FAIL" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Send_Text_String_Data;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                        // TODO Data Send Fail Callback
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Socket_Write_Execute( GSM_BC92_t BC92x, GSM_BC92_Data_t * Data, GSM_BC92_DataLength_t DataLength )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Data[%d]=%s )", __FUNCTION__, BC92x, DataLength, Data );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QISEND";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=0,%d,\"%s\"", command, DataLength, Data );
        Instance->Command.Type = GSM_BC92_CommandType_Send_Text_String_Data;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Send_Text_String_Data;
        Operation->Handler = GSM_BC92_Socket_Write_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Socket_Read_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Retrieve_The_Received_Tcp_Ip_Data )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Retrieve_The_Received_Tcp_Ip_Data );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QIRD", UTIL_SizeOfWithoutNull( "AT+QIRD" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+QIRD", UTIL_SizeOfWithoutNull( "+QIRD" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Retrieve_The_Received_Tcp_Ip_Data;
                        Operation->Status = GSM_BC92_Status_Success;

                        int32_t read_length = 0;
                        sscanf( ( char * ) Instance->Response.Value, "+QIRD: %ld", &read_length );
                        for ( int32_t i = 0; i < read_length; ++i )
                        {
                            GSM_BC92_Read( BC92x );
                        }

                        GSM_Debug( "Received Data[%d]=%s", read_length, Instance->Response.Value + UTIL_StringLength( Instance->Response.Value ) - read_length );

                        // TODO Does pulling buffer here is correct ?!
                        if ( ( BUFFER_Status = BUFFER_PullMemoryFront( &Instance->Receive, NULL, read_length ) ) != BUFFER_Status_Success )
                        {
                            Status = GSM_BC92_Status_Error;
                            break;
                        }

                        // TODO Data Read Callback
                    }
                    // Unsolicited Response(s)
                    break;
                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Socket_Read_Execute( GSM_BC92_t BC92x, GSM_BC92_Data_t * Data, GSM_BC92_DataLength_t * DataLength )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Data[%d]=%p )", __FUNCTION__, BC92x, *DataLength, Data );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QIRD";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=0,%d", command, *DataLength );
        Instance->Command.Type = GSM_BC92_CommandType_Retrieve_The_Received_Tcp_Ip_Data;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Retrieve_The_Received_Tcp_Ip_Data;
        Operation->Handler = GSM_BC92_Socket_Read_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_UE_Functionality_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Set_UE_Functionality )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Set_UE_Functionality );

            Status = GSM_BC92_Status_Error;
            break;
        }
        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CFUN", UTIL_SizeOfWithoutNull( "AT+CSQ" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CFUN", UTIL_SizeOfWithoutNull( "+CFUN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Device_Functionality;
                        Operation->Status = GSM_BC92_Status_Success;
                        GSM_BC92_Device_Functionality_Handler( BC92x );
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Set_UE_Functionality_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_UE_Functionality_t GSM_BC92_Argument_Set_UE_Functionality )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, UE_Functionality_Level=%d, UE_Functionality_Reset=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_UE_Functionality.Level, GSM_BC92_Argument_Set_UE_Functionality.Reset );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CFUN";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d,%d", command, GSM_BC92_Argument_Set_UE_Functionality.Level, GSM_BC92_Argument_Set_UE_Functionality.Reset );
        Instance->Command.Type = GSM_BC92_CommandType_Set_UE_Functionality;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Set_UE_Functionality;
        Operation->Handler = GSM_BC92_Set_UE_Functionality_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Reset_The_Module_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Reset_The_Module )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Reset_The_Module );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "RDY", UTIL_SizeOfWithoutNull( "RDY" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ready;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QRST", UTIL_SizeOfWithoutNull( "AT+QRST" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Reset_The_Module_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Reset_The_Module_t GSM_BC92_Argument_Reset_The_Module )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Reset=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Reset_The_Module );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QRST";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_Reset_The_Module );
        Instance->Command.Type = GSM_BC92_CommandType_Reset_The_Module;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Reset_The_Module;
        Operation->Handler = GSM_BC92_Reset_The_Module_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Power_Off_The_Module_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Power_Off_The_Module )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Power_Off_The_Module );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "NORMAL POWER DOWN", UTIL_SizeOfWithoutNull( "NORMAL POWER DOWN" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Normal_Power_Down;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+QPOWD", UTIL_SizeOfWithoutNull( "AT+QPOWD" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Power_Off_The_Module_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Power_Off_The_Module_t GSM_BC92_Argument_Power_Off_The_Module )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Mode=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Power_Off_The_Module );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+QPOWD";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_Power_Off_The_Module );
        Instance->Command.Type = GSM_BC92_CommandType_Power_Off_The_Module;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Power_Off_The_Module;
        Operation->Handler = GSM_BC92_Power_Off_The_Module_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Return_Current_Date_and_Time_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Return_Current_Date_And_Time )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Return_Current_Date_And_Time );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CCLK", UTIL_SizeOfWithoutNull( "AT+CCLK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CCLK", UTIL_SizeOfWithoutNull( "+CCLK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Current_Date_And_Time;
                        Operation->Status = GSM_BC92_Status_Success;

                        GSM_BC92_Timestamp_t Timestamp;
                        sscanf( ( char * ) Instance->Response.Value, "+CCLK: \"%lu/%lu/%lu,%lu:%lu:%lu\"", &Timestamp.Year, &Timestamp.Month, &Timestamp.Day, &Timestamp.Hour, &Timestamp.Minute, &Timestamp.Second );
                        Timestamp.Year += 2000;

                        if ( Instance->OnTime.Callback != NULL )
                        {
                            Instance->OnTime.Callback( BC92x, Timestamp, Instance->OnTime.Context );
                        }
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Return_Current_Date_and_Time_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CCLK";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s?", command );
        Instance->Command.Type = GSM_BC92_CommandType_Return_Current_Date_And_Time;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Return_Current_Date_And_Time;
        Operation->Handler = GSM_BC92_Return_Current_Date_and_Time_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Query_Power_Supply_Voltage_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Query_Power_Supply_Voltage )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Query_Power_Supply_Voltage );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CBC", UTIL_SizeOfWithoutNull( "AT+CBC" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CBC", UTIL_SizeOfWithoutNull( "+CBC" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Power_Supply_Voltage;
                        Operation->Status = GSM_BC92_Status_Success;
                        int32_t voltage = 0;
                        sscanf( Instance->Response.Value, "+CBC: %*d,%*d,%ld", &voltage );
                        if ( Instance->OnVoltage.Callback != NULL )
                        {
                            Instance->OnVoltage.Callback( BC92x, voltage, Instance->OnVoltage.Context );
                        }
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Query_Power_Supply_Voltage_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CBC";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s", command );
        Instance->Command.Type = GSM_BC92_CommandType_Query_Power_Supply_Voltage;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
        Operation->Type = GSM_BC92_OperationType_Query_Power_Supply_Voltage;
        Operation->Handler = GSM_BC92_Query_Power_Supply_Voltage_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
        Status = GSM_BC92_Status_Success;
    }
    while ( 0 );
    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Select_SMS_Message_Format_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Select_SMS_Message_Format )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Select_SMS_Message_Format );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CMGF", UTIL_SizeOfWithoutNull( "AT+CMGF" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Select_SMS_Message_Format_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Select_SMS_Message_Format_t GSM_BC92_Argument_Select_SMS_Message_Format )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Format=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Select_SMS_Message_Format );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CMGF";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%d", command, GSM_BC92_Argument_Select_SMS_Message_Format );
        Instance->Command.Type = GSM_BC92_CommandType_Select_SMS_Message_Format;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Operation->Type = GSM_BC92_OperationType_Select_SMS_Message_Format;
        Operation->Handler = GSM_BC92_Select_SMS_Message_Format_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Send_SMS_Message_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_Send_SMS_Message )
        {
            GSM_Error( "%s Got %d Expected %d", __FUNCTION__, Operation->Type, GSM_BC92_OperationType_Send_SMS_Message );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( TIM_Status = TIM_IsExpiredTimestamp( GSM_TIM, &Operation->Timeout ) ) == TIM_Status_Success )
        {
            Operation->Handler = NULL;
            Operation->Status = GSM_BC92_Status_Timeout;
        }
        else
        {
            switch ( Instance->Response.Type )
            {
                case GSM_BC92_ResponseType_Unknown:
                    // Solicited Response(s)
                    if ( memcmp( Instance->Response.Value, "OK", UTIL_SizeOfWithoutNull( "OK" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Ok;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, ">", UTIL_SizeOfWithoutNull( ">" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_SMS_Start;
                        Operation->Status = GSM_BC92_Write( BC92x );
                    }
                    if ( memcmp( Instance->Response.Value, "ERROR", UTIL_SizeOfWithoutNull( "ERROR" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Error;
                        Operation->Handler = NULL;
                        Operation->Status = GSM_BC92_Status_Error;
                    }
                    if ( memcmp( Instance->Response.Value, "AT+CMGS", UTIL_SizeOfWithoutNull( "AT+CMGS" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_Echo;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    if ( memcmp( Instance->Response.Value, "+CMGS", UTIL_SizeOfWithoutNull( "+CMGS" ) ) == 0 )
                    {
                        Instance->Response.Type = GSM_BC92_ResponseType_SMS_Sent;
                        Operation->Status = GSM_BC92_Status_Success;
                    }
                    // Unsolicited Response(s)
                    break;

                case GSM_BC92_ResponseType_None:
                default:
                    // No or Unsolicited Response(s)
                    break;
            }
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Send_SMS_Message_Execute( GSM_BC92_t BC92x, GSM_BC92_Argument_Send_SMS_Message_t GSM_BC92_Argument_Send_SMS_Message )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Number=%s, Content=%s )", __FUNCTION__, BC92x, GSM_BC92_Argument_Send_SMS_Message.Number, GSM_BC92_Argument_Send_SMS_Message.Content );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        const char command[] = "+CMGS";
        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s=%s", command, GSM_BC92_Argument_Send_SMS_Message.Number );
        Instance->Command.Type = GSM_BC92_CommandType_Send_SMS_Message;
        if ( ( Status = GSM_BC92_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        UTIL_StringFormatBufferAppend( Instance->Command.Value, 0, UTIL_SizeOfWithoutNull( Instance->Command.Value ), "%s\x1A", GSM_BC92_Argument_Send_SMS_Message.Content );
        Operation->Type = GSM_BC92_OperationType_Send_SMS_Message;
        Operation->Handler = GSM_BC92_Send_SMS_Message_Handler;
        Operation->Status = GSM_BC92_Status_Success;
        Operation->Timeout = GSM_BC92_Context.Timestamp;
        GSM_BC92_Delay( BC92x, 10 );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach_Status_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+CGATT", UTIL_SizeOfWithoutNull( "+CGATT" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_PS_Attach_or_Detach;
                // no break

            case GSM_BC92_ResponseType_PS_Attach_or_Detach:
                if ( memcmp( Instance->Response.Value, "+CGATT: 1", UTIL_SizeOfWithoutNull( "+CGATT: 1" ) ) == 0 )
                {
                    // TODO Call PS Network Callback
                    GSM_Debug( "Packet Switched Attached" );
                }
                if ( memcmp( Instance->Response.Value, "+CGATT: 0", UTIL_SizeOfWithoutNull( "+CGATT: 0" ) ) == 0 )
                {
                    // TODO Call PS Network Callback
                    GSM_Debug( "Packet Switched Detached" );
                }
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_SMS_Received_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+CMTI", UTIL_SizeOfWithoutNull( "+CMTI" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_SMS_Received;
                // no break

            case GSM_BC92_ResponseType_SMS_Received:
                GSM_Debug( "SMS Received" );
                // TODO Call SMS Received Callback
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_GPRS_Registration_Status_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+CGREG", UTIL_SizeOfWithoutNull( "+CGREG" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_GPRS_Network_Registration_Status;
                // no break

            case GSM_BC92_ResponseType_GPRS_Network_Registration_Status:
                if ( memcmp( Instance->Response.Value, "+CGREG: 5", UTIL_SizeOfWithoutNull( "+CGGREG: 5" ) ) == 0 )
                {
                    // TODO Call GPRS Network Callback
                    GSM_Debug( "GPRS Network Registered (Roaming)" );
                }
                if ( memcmp( Instance->Response.Value, "+CGREG: 4", UTIL_SizeOfWithoutNull( "+CGGREG: 4" ) ) == 0 )
                {
                    // TODO Call GPRS Network Callback
                    GSM_Debug( "GPRS Network Unknown" );
                }
                if ( memcmp( Instance->Response.Value, "+CGREG: 3", UTIL_SizeOfWithoutNull( "+CGREG: 3" ) ) == 0 )
                {
                    // TODO Call GPRS Network Callback
                    GSM_Debug( "GPRS Network Registration Denied" );
                }
                if ( memcmp( Instance->Response.Value, "+CGREG: 2", UTIL_SizeOfWithoutNull( "+CGREG: 2" ) ) == 0 )
                {
                    // TODO Call GPRS Network Callback
                    GSM_Debug( "GPRS Network Search" );
                }
                if ( memcmp( Instance->Response.Value, "+CGREG: 1", UTIL_SizeOfWithoutNull( "+CGREG: 1" ) ) == 0 )
                {
                    // TODO Call GPRS Network Callback
                    GSM_Debug( "GPRS Network Registered" );
                }
                if ( memcmp( Instance->Response.Value, "+CGREG: 0", UTIL_SizeOfWithoutNull( "+CGREG: 0" ) ) == 0 )
                {
                    // TODO Call GPRS Network Callback
                    GSM_Debug( "GPRS Network Not Registered" );
                }
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

/**
 * @brief Unsolicited Result Code (URC) Handler
 */
static GSM_BC92_Status_t GSM_BC92_Result_Code_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+QIURC", UTIL_SizeOfWithoutNull( "+QIURC" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_Socket_UnsolicitedResultCode;
                // no break

            case GSM_BC92_ResponseType_Socket_UnsolicitedResultCode:
                if ( memcmp( Instance->Response.Value, "+QIURC: \"closed\"", UTIL_SizeOfWithoutNull( "+QIURC: \"closed\"" ) ) == 0 )
                {
                    int32_t socket_id = 0;
                    sscanf( Instance->Response.Value, "+QIURC: \"closed\",%ld", &socket_id );
                    if ( Instance->OnSocketClose.Callback != NULL )
                    {
                        Instance->OnSocketClose.Callback( BC92x, Instance->OnSocketClose.Context );
                    }
                    break;
                }
                if ( memcmp( Instance->Response.Value, "+QIURC: \"recv\"", UTIL_SizeOfWithoutNull( "+QIURC: \"recv\"" ) ) == 0 )
                {
                    bool full_buffer = false;
                    int32_t socket_id = 0;
                    sscanf( Instance->Response.Value, "+QIURC: \"recv\",%ld", &socket_id );
                    full_buffer = sscanf( Instance->Response.Value, "+QIURC: \"recv\",%*ld,\"buff full\"" ) == 0 ? true : false;
                    GSM_Debug( "Received Data Indication %d%s", socket_id, ( char *[] ) { "", ": FULL" }[ full_buffer ] );
                    // TODO Call Socket Data Callback
                    break;
                }
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_GSM_Registration_Status_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+CREG", UTIL_SizeOfWithoutNull( "+CREG" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_GSM_Network_Registration_Status;
                // no break

            case GSM_BC92_ResponseType_GSM_Network_Registration_Status:
                if ( memcmp( Instance->Response.Value, "+CREG: 4", UTIL_SizeOfWithoutNull( "+CREG: 4" ) ) == 0 )
                {
                    // TODO Call GSM Network Callback
                    GSM_Debug( "GSM Network Unknown" );
                }
                if ( memcmp( Instance->Response.Value, "+CREG: 3", UTIL_SizeOfWithoutNull( "+CREG: 3" ) ) == 0 )
                {
                    // TODO Call GSM Network Callback
                    GSM_Debug( "GSM Network Registration Denied" );
                }
                if ( memcmp( Instance->Response.Value, "+CREG: 2", UTIL_SizeOfWithoutNull( "+CREG: 2" ) ) == 0 )
                {
                    // TODO Call GSM Network Callback
                    GSM_Debug( "GSM Network Search" );
                }
                if ( memcmp( Instance->Response.Value, "+CREG: 1", UTIL_SizeOfWithoutNull( "+CREG: 1" ) ) == 0 )
                {
                    // TODO Call GSM Network Callback
                    GSM_Debug( "GSM Network Registered" );
                }
                if ( memcmp( Instance->Response.Value, "+CREG: 0", UTIL_SizeOfWithoutNull( "+CREG: 0" ) ) == 0 )
                {
                    // TODO Call GSM Network Callback
                    GSM_Debug( "GSM Network Not Registered" );
                }
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_SIM_Status_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+CPIN", UTIL_SizeOfWithoutNull( "+CPIN" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_SIM_Status;
                // no break

            case GSM_BC92_ResponseType_SIM_Status:
                if ( memcmp( Instance->Response.Value, "+CPIN: READY", UTIL_SizeOfWithoutNull( "+CPIN: READY" ) ) == 0 )
                {
                    // TODO Call SIM Ready Status Callback
                    GSM_Debug( "SIM Status Ready" );
                }
                if ( memcmp( Instance->Response.Value, "+CPIN: SIM PIN", UTIL_SizeOfWithoutNull( "+CPIN: SIM PIN" ) ) == 0 )
                {
                    // TODO Call SIM Requires PIN Status Callback
                    GSM_Debug( "SIM Status Requires PIN" );
                }
                if ( memcmp( Instance->Response.Value, "+CPIN: SIM PUK", UTIL_SizeOfWithoutNull( "+CPIN: SIM PUK" ) ) == 0 )
                {
                    // TODO Call SIM Requires PUK Status Callback
                    GSM_Debug( "SIM Status Requires PUK" );
                }
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Device_Functionality_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( ( char * ) Instance->Response.Value, "+CFUN", UTIL_SizeOfWithoutNull( "+CFUN" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_Device_Functionality;
                // no break

            case GSM_BC92_ResponseType_Device_Functionality:
                if ( memcmp( Instance->Response.Value, "+CFUN: 0", UTIL_SizeOfWithoutNull( "+CFUN: 0" ) ) == 0 )
                {
                    // TODO Call Device Functionality Minimal Callback
                    GSM_Debug( "Device Functionality Minimal" );
                }
                if ( memcmp( Instance->Response.Value, "+CFUN: 1", UTIL_SizeOfWithoutNull( "+CFUN: 1" ) ) == 0 )
                {
                    // TODO Call Device Functionality Full Callback
                    GSM_Debug( "Device Functionality Full" );
                }
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Device_Reset_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                if ( memcmp( Instance->Response.Value, "RDY", UTIL_SizeOfWithoutNull( "RDY" ) ) != 0 )
                {
                    // Not the right handler, skip
                    break;
                }
                Instance->Response.Type = GSM_BC92_ResponseType_Ready;
                // no break

            case GSM_BC92_ResponseType_Ready:
                GSM_Debug( "Device Powered On / Reset" );
                // TODO Call Power On / Reset Callback
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_UnSolicited_Handler( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        switch ( Instance->Response.Type )
        {
            case GSM_BC92_ResponseType_Unknown:
                // Unsolicited Response(s)
                GSM_BC92_Device_Reset_Handler( BC92x );
                GSM_BC92_Device_Functionality_Handler( BC92x );
                GSM_BC92_SIM_Status_Handler( BC92x );
                GSM_BC92_SMS_Received_Handler( BC92x );
                GSM_BC92_GSM_Registration_Status_Handler( BC92x );
                GSM_BC92_GPRS_Registration_Status_Handler( BC92x );
                GSM_BC92_Result_Code_Handler( BC92x );
                break;

            case GSM_BC92_ResponseType_None:
            default:
                // No or Not Related Response(s)
                break;
        }

        if ( Instance->Response.Type == GSM_BC92_ResponseType_Unknown )
        {
            GSM_Warning( "No Handler" );
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Delay( GSM_BC92_t BC92x, uint32_t time_sec )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, time_sec=%d )", __FUNCTION__, BC92x, time_sec );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( ( TIM_Status = TIM_Timestamp_AddSecond( &Operation->Timeout, time_sec ) ) != TIM_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_IsReady( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( Operation->Type != GSM_BC92_OperationType_None
             || Process->Type != GSM_BC92_ProcessType_None )
        {
            Status = GSM_BC92_Status_Busy;
            break;
        }
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Parse( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( ( Status = GSM_BC92_Read( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        const char delimiter[] = "\r\n";
        if ( strstr( ( char * ) Instance->Response.Value, delimiter ) == ( char * ) Instance->Response.Value )
        {
            // start delimiter remove
            if ( ( BUFFER_Status = BUFFER_PullMemoryFront( &Instance->Receive, NULL, UTIL_StringLength( Instance->Response.Value ) ) ) != BUFFER_Status_Success )
            {
                Status = GSM_BC92_Status_Error;
                break;
            }
            break;
        }

        if ( strstr( ( char * ) Instance->Response.Value, delimiter ) == NULL )
        {
            // end delimiter not yet received
            if ( Instance->Command.Type == GSM_BC92_CommandType_Send_SMS_Message
                 && memcmp( Instance->Response.Value, "> ", UTIL_SizeOfWithoutNull( "> " ) ) == 0 )
            {
                // FIXME SMS Content Handling
                // Note: Consider end delimiter received and continue
            }
            else
            {
                break;
            }
        }

        // Remove Response
        if ( ( BUFFER_Status = BUFFER_PullMemoryFront( &Instance->Receive, NULL, UTIL_StringLength( Instance->Response.Value ) ) ) != BUFFER_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        // end delimiter remove
        Instance->Response.Value[ UTIL_StringLength( Instance->Response.Value ) - UTIL_SizeOfWithoutNull( delimiter ) ] = 0;
        Instance->Response.Type = GSM_BC92_ResponseType_Unknown;

        GSM_Debug( "Received [%d]: %s", UTIL_StringLength( Instance->Response.Value ), Instance->Response.Value );
        if ( Operation->Handler != NULL )
        {
            if ( ( Status = Operation->Handler( BC92x ) ) != GSM_BC92_Status_Success )
            {
                // FIXME Operation Failure handling
                GSM_Warning( "Solicited Response [%d]: %s, Status: %d", UTIL_StringLength( Instance->Response.Value ), Instance->Response.Value, Status );
            }
        }

        if ( Instance->Response.Type == GSM_BC92_ResponseType_Unknown )
        {
            if ( ( Status = GSM_BC92_UnSolicited_Handler( BC92x ) ) != GSM_BC92_Status_Success )
            {
                // FIXME Unknown response handling
                GSM_Warning( "UnSolicited Response [%d]: %s, Status: %d", UTIL_StringLength( Instance->Response.Value ), Instance->Response.Value, Status );
            }
        }

        if ( Process->Handler != NULL )
        {
            if ( ( Status = Process->Handler( BC92x ) ) != GSM_BC92_Status_Success )
            {
                // FIXME Process Failure handling
            }
        }

        // Response Cleanup
        Instance->Response.Type = GSM_BC92_ResponseType_None;
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Read( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    UART_Status_t UART_Status = UART_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        UART_Data_t Data = 0;
        if ( ( UART_Status = UART_Read( Instance->UARTx, &Data, UTIL_SizeOf( Data ) ) ) == UART_Status_Success )
        {
            if ( ( BUFFER_Status = BUFFER_PushMemoryBack( &Instance->Receive, &Data, UTIL_SizeOf( Data ) ) ) != BUFFER_Status_Success )
            {
                GSM_Error( "Reached MAX Supported Size!" );
                Status = GSM_BC92_Status_Error;
                break;
            }

            if ( ( BUFFER_Status = BUFFER_PeekMemoryFront( &Instance->Receive, Instance->Response.Value, Instance->Receive.Length ) ) != BUFFER_Status_Success )
            {
                Status = GSM_BC92_Status_Error;
                break;
            }
        }

        Instance->Response.Value[ Instance->Receive.Length ] = 0; // NULL termination
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Execute( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        if ( ( BUFFER_Status = BUFFER_PushMemoryBack( &Instance->Transmit, ( uint8_t * ) "AT", UTIL_SizeOfWithoutNull( "AT" ) ) ) != BUFFER_Status_Success )
        {
            GSM_Error( "Reached MAX Supported Size!" );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( BUFFER_Status = BUFFER_PushMemoryBack( &Instance->Transmit, Instance->Command.Value, UTIL_StringLength( Instance->Command.Value ) ) ) != BUFFER_Status_Success )
        {
            GSM_Error( "Reached MAX Supported Size!" );
            Status = GSM_BC92_Status_Error;
            break;
        }

        Status = GSM_BC92_Write( BC92x );
    }
    while ( 0 );

    return Status;
}

static GSM_BC92_Status_t GSM_BC92_Write( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;
    UART_Status_t UART_Status = UART_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        const char delimiter[] = "\r";

        if ( ( BUFFER_Status = BUFFER_PushMemoryBack( &Instance->Transmit, ( uint8_t * ) delimiter, UTIL_SizeOfWithoutNull( delimiter ) ) ) != BUFFER_Status_Success )
        {
            GSM_Error( "Reached MAX Supported Size!" );
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( Instance->Transmit.Length >= UTIL_SizeOf( Instance->Command.Value ) )
        {
            GSM_Error( "Reached MAX Supported Size!" );
            Status = GSM_BC92_Status_Error;
            break;
        }

        Instance->Command.Value[ Instance->Transmit.Length ] = 0; // NULL termination
        if ( ( BUFFER_Status = BUFFER_PullMemoryFront( &Instance->Transmit, Instance->Command.Value, Instance->Transmit.Length ) ) != BUFFER_Status_Success )
        {
            GSM_Error( "Reached MAX Supported Size!" );
            Status = GSM_BC92_Status_Error;
            break;
        }

        GSM_Debug( "Execute [%d]: %.*s", UTIL_StringLength( Instance->Command.Value ) - UTIL_SizeOfWithoutNull( delimiter ), UTIL_StringLength( Instance->Command.Value ) - UTIL_SizeOfWithoutNull( delimiter ), Instance->Command.Value );

        if ( ( UART_Status = UART_Write( Instance->UARTx, Instance->Command.Value, UTIL_StringLength( Instance->Command.Value ) ) ) != UART_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }
    }
    while ( 0 );

    return Status;
}

// #############################################################################
// #### Public Method(s) #######################################################
// #############################################################################

GSM_BC92_Status_t GSM_BC92_Bind( GSM_BC92_t BC92x, GSM_BC92_Interface_t Interface )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->UARTx = Interface.UARTx;
        Instance->PowerEnable = Interface.PowerEnable;
        Instance->PowerGood = Interface.PowerGood;
        Instance->PowerKey = Interface.PowerKey;
        Instance->Reset = Interface.Reset;
        Instance->Interrupt = Interface.Interrupt;
        Instance->Indication = Interface.Indication;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Initialize( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    BUFFER_Status_t BUFFER_Status = BUFFER_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        if ( ( BUFFER_Status = BUFFER_Initialize( &Instance->Transmit, Instance->TransmitContent, UTIL_SizeOf( Instance->TransmitContent ) ) ) != BUFFER_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        if ( ( BUFFER_Status = BUFFER_Initialize( &Instance->Receive, Instance->ReceiveContent, UTIL_SizeOf( Instance->ReceiveContent ) ) ) != BUFFER_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        Instance->Command.Type = GSM_BC92_CommandType_None;
        Instance->Response.Type = GSM_BC92_ResponseType_None;

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Initialize ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Cycle( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;
    TIM_Status_t TIM_Status = TIM_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( TIM_Status = TIM_GetTimestamp( GSM_TIM, &GSM_BC92_Context.Timestamp ) ) != TIM_Status_Success )
        {
            Status = GSM_BC92_Status_Error;
            break;
        }

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;
        GSM_BC92_Event_t Event = Instance->Event; // CAUTION: Has to copy events occurred at the early start of the cycle, so as to be cleared at the end of the cycle,
                                                  //          which let events occurs after that for the next cycle call
        Instance->Event &= ~Event;                //          Clear captured events

        if ( ( Status = GSM_BC92_Parse( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
        if ( Operation->Handler != NULL )
        {
            if ( ( Status = Operation->Handler( BC92x ) ) != GSM_BC92_Status_Success )
            {
                // FIXME Operation Failure Handling
            }
        }
        if ( Process->Handler != NULL )
        {
            if ( ( Status = Process->Handler( BC92x ) ) != GSM_BC92_Status_Success )
            {
                // FIXME Process Failure Handling
            }
        }

        if ( ( Event & GSM_BC92_Event_UART_Success ) == GSM_BC92_Event_UART_Success )
        {
            Event &= ~GSM_BC92_Event_UART_Success;
            GSM_Trace( "UART Success: Instance=%p, BC92x=%d", Instance, BC92x );
            // TODO Invoke Callback
        }

        if ( ( Event & GSM_BC92_Event_UART_Error ) == GSM_BC92_Event_UART_Error )
        {
            Event &= ~GSM_BC92_Event_UART_Error;
            GSM_Trace( "UART Error: Instance=%p, BC92x=%d", Instance, BC92x );
            // TODO Invoke Callback
        }

        if ( Event )
        {
            GSM_Warning( "Not handled events %X: BC92x=%d", Event, BC92x );
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_DeInitialize( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_DeInitialize ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_SetOnComplete( GSM_BC92_t BC92x, GSM_BC92_OnComplete_t OnComplete )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->OnComplete = OnComplete;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_SetOnTime( GSM_BC92_t BC92x, GSM_BC92_OnTime_t OnTime )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->OnTime = OnTime;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_SetOnRSSI( GSM_BC92_t BC92x, GSM_BC92_OnRSSI_t OnRSSI )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->OnRSSI = OnRSSI;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_SetOnVoltage( GSM_BC92_t BC92x, GSM_BC92_OnVoltage_t OnVoltage )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->OnVoltage = OnVoltage;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_SetOnSocketOpen( GSM_BC92_t BC92x, GSM_BC92_OnSocketOpen_t OnSocketOpen )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->OnSocketOpen = OnSocketOpen;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_SetOnSocketClose( GSM_BC92_t BC92x, GSM_BC92_OnSocketClose_t OnSocketClose )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];

        Instance->OnSocketClose = OnSocketClose;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Power_Off( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        Status = GSM_BC92_Status_NotSupported;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Power_On( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_OperationPowerOnExecute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Ping( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Ping_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Display_Product_Identification_Information( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Display_Product_Identification_Information_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_Command_Echo_Mode( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_Command_Echo_Mode_t GSM_BC92_Argument_Set_Command_Echo_Mode )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_Command_Echo_Mode_Execute( BC92x, GSM_BC92_Argument_Set_Command_Echo_Mode ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile( GSM_BC92_t BC92x, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile_t GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Store_Current_Parameters_To_User_Defined_Profile_Execute( BC92x, GSM_BC92_Argument_Store_Current_Parameters_To_User_Defined_Profile ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults_t GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Manufacturer_Profile=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_All_Parameters_To_Manufacturer_Defaults_Execute( BC92x, GSM_BC92_Argument_Set_All_Parameters_To_Manufacturer_Profile_Defaults ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Identification( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Request_Manufacturer_Identification_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Request_Model_Identification( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Request_Model_Identification_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Request_Manufacturer_Revision( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Request_Manufacturer_Revision_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Request_Product_Serial_Number( GSM_BC92_t BC92x, GSM_BC92_Argument_Request_Product_Serial_Number_t GSM_BC92_Argument_Request_Product_Serial_Number )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Product_Serial_Number=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Request_Product_Serial_Number );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Request_Product_Serial_Number_Execute( BC92x, GSM_BC92_Argument_Request_Product_Serial_Number ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Report_Mobile_Termination_Error( GSM_BC92_t BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error_t GSM_BC92_Argument_Report_Mobile_Termination_Error )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Report_Mobile_Termination_Error=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Report_Mobile_Termination_Error_Execute( BC92x, GSM_BC92_Argument_Report_Mobile_Termination_Error ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Extended_Error_Report( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Extended_Error_Report_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Fixed_Local_Rate( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate_t GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Local_Rate=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_TE_TA_Fixed_Local_Rate_Execute( BC92x, GSM_BC92_Argument_Set_TE_TA_Fixed_Local_Rate ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Control_Character_Framing( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing_t GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Format=%d, Parity=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing.Format, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing.Parity );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_TE_TA_Control_Character_Framing_Execute( BC92x, GSM_BC92_Argument_Set_TE_TA_Control_Character_Framing ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_TE_TA_Local_Data_Flow_Control( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control_t GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Flow_Control_TE=%d, Flow_Control_TA=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control.TE, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control.TA );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_TE_TA_Local_Data_Flow_Control_Execute( BC92x, GSM_BC92_Argument_Set_TE_TA_Local_Data_Flow_Control ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Enter_PIN( GSM_BC92_t BC92x, GSM_BC92_Argument_Enter_PIN_t GSM_BC92_Argument_Enter_PIN )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PIN=%s )", __FUNCTION__, BC92x, GSM_BC92_Argument_Enter_PIN );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Enter_PIN_Execute( BC92x, GSM_BC92_Argument_Enter_PIN ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Request_International_Mobile_Subscriber_Identity( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Request_International_Mobile_Subscriber_Identity_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_USIM_Card_Identification( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_USIM_Card_Identification_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Signal_Quality_Report( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Signal_Quality_Report_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_GSM_Network_Registration_Status( GSM_BC92_t BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status_t GSM_BC92_Argument_GSM_Network_Registration_Status )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Registration_Status=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_GSM_Network_Registration_Status_Execute( BC92x, GSM_BC92_Argument_GSM_Network_Registration_Status ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_GPRS_Network_Registration_Status( GSM_BC92_t BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status_t GSM_BC92_Argument_GPRS_Network_Registration_Status )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Registration_Status=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_GPRS_Network_Registration_Status_Execute( BC92x, GSM_BC92_Argument_GPRS_Network_Registration_Status ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_PS_Attach_or_Detach( GSM_BC92_t BC92x, GSM_BC92_Argument_PacketSwitched_t GSM_BC92_Argument_PacketSwitched )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PacketSwitched=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_PacketSwitched );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_PS_Attach_or_Detach_Execute( BC92x, GSM_BC92_Argument_PacketSwitched ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_Default_PSD_Connection_Settings( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_Default_PSD_Connection_Settings_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Define_A_PDP_Context( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_t GSM_BC92_Argument_PDP_Context )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PDP_Context=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_PDP_Context );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Define_A_PDP_Context_Execute( BC92x, GSM_BC92_Argument_PDP_Context ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_PDP_Context_Activation_or_Deactivation( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_State_t State )
{
}

GSM_BC92_Status_t GSM_BC92_Show_PDP_Addresses( GSM_BC92_t BC92x, GSM_BC92_Argument_PDP_Context_t GSM_BC92_Argument_PDP_Context )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, PDP_Address=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_PDP_Context );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Show_PDP_Addresses_Execute( BC92x, GSM_BC92_Argument_PDP_Context ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Socket_Open( GSM_BC92_t BC92x, GSM_BC92_Socket_Address_t * Address, GSM_BC92_Socket_Port_t Port )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Address=%s, Port=%d )", __FUNCTION__, BC92x, Address, Port );

        GSM_BC92_Instance_t * Instance = &GSM_BC92_Context.Instance[ BC92x ];
        GSM_BC92_Process_t * Process = &Instance->Process;
        GSM_BC92_Operation_t * Operation = &Process->Context.Operation;

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        // TODO Provide user input to the process
        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_SocketOpen ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        Process->Context.Argument.Address = Address;
        Process->Context.Argument.Port = Port;
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Socket_Close( GSM_BC92_t BC92x )
{
}

GSM_BC92_Status_t GSM_BC92_Socket_Query( GSM_BC92_t BC92x, GSM_BC92_Socket_Status_t * GSM_BC92_Socket_Status )
{
}

GSM_BC92_Status_t GSM_BC92_Socket_Write( GSM_BC92_t BC92x, GSM_BC92_Data_t * Data, GSM_BC92_DataLength_t DataLength )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Data[%d]=%s )", __FUNCTION__, BC92x, DataLength, Data );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Socket_Write_Execute( BC92x, Data, DataLength ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Socket_Read( GSM_BC92_t BC92x, GSM_BC92_Data_t * Data, GSM_BC92_DataLength_t * DataLength )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Data[%d]=%p )", __FUNCTION__, BC92x, *DataLength, Data );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Socket_Read_Execute( BC92x, Data, DataLength ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Set_UE_Functionality( GSM_BC92_t BC92x, GSM_BC92_Argument_Set_UE_Functionality_t GSM_BC92_Argument_Set_UE_Functionality )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, UE_Functionality_Level=%d, UE_Functionality_Reset=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Set_UE_Functionality.Level, GSM_BC92_Argument_Set_UE_Functionality.Reset );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Set_UE_Functionality_Execute( BC92x, GSM_BC92_Argument_Set_UE_Functionality ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Reset_The_Module( GSM_BC92_t BC92x, GSM_BC92_Argument_Reset_The_Module_t GSM_BC92_Argument_Reset_The_Module )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Reset=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Reset_The_Module );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Reset_The_Module_Execute( BC92x, GSM_BC92_Argument_Reset_The_Module ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Power_Off_The_Module( GSM_BC92_t BC92x, GSM_BC92_Argument_Power_Off_The_Module_t GSM_BC92_Argument_Power_Off_The_Module )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Mode=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Power_Off_The_Module );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Power_Off_The_Module_Execute( BC92x, GSM_BC92_Argument_Power_Off_The_Module ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Return_Current_Date_and_Time( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Return_Current_Date_and_Time_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Query_Power_Supply_Voltage( GSM_BC92_t BC92x )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d )", __FUNCTION__, BC92x );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Query_Power_Supply_Voltage_Execute( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Select_SMS_Message_Format( GSM_BC92_t BC92x, GSM_BC92_Argument_Select_SMS_Message_Format_t GSM_BC92_Argument_Select_SMS_Message_Format )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Format=%d )", __FUNCTION__, BC92x, GSM_BC92_Argument_Select_SMS_Message_Format );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Select_SMS_Message_Format_Execute( BC92x, GSM_BC92_Argument_Select_SMS_Message_Format ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

GSM_BC92_Status_t GSM_BC92_Send_SMS_Message( GSM_BC92_t BC92x, GSM_BC92_Argument_Send_SMS_Message_t GSM_BC92_Argument_Send_SMS_Message )
{
    GSM_BC92_Status_t Status = GSM_BC92_Status_Success;

    do
    {
        GSM_Trace( "%s( BC92x=%d, Number=%s, Content=%s )", __FUNCTION__, BC92x, GSM_BC92_Argument_Send_SMS_Message.Number, GSM_BC92_Argument_Send_SMS_Message.Content );

        if ( ( Status = GSM_BC92_IsReady( BC92x ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_SetProcess( BC92x, GSM_BC92_ProcessType_Command ) ) != GSM_BC92_Status_Success )
        {
            break;
        }

        if ( ( Status = GSM_BC92_Send_SMS_Message_Execute( BC92x, GSM_BC92_Argument_Send_SMS_Message ) ) != GSM_BC92_Status_Success )
        {
            break;
        }
    }
    while ( 0 );

    return Status;
}

// #############################################################################
// #### Public Variable(s) #####################################################
// #############################################################################

// #############################################################################
// #### File Guard #############################################################
// #############################################################################

// #############################################################################
// #### END OF FILE ############################################################
// #############################################################################
