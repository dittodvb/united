#pragma once

using	namespace System;
using	namespace System::Runtime::InteropServices;
using	namespace System::Text;

namespace CSmcCLI
{
	//*******************************************************
	//       API-SMC(WDM)
	//       FILE NAME       CSmcCLI.H
	//********************************************************
	/* --------- THESE STRUCTS ARE USED BY USER --------- */
	//-----------------------------
	// API-SMC(WDM) Function List
	//-----------------------------
	[DllImport("CSmc.dll")] long SmcWGetDeviceInfo(String ^Device, short InfoType, int * Param1, int * Param2, int * Param3);
	[DllImport("CSmc.dll")] long SmcWQueryDeviceName(short Index, StringBuilder ^DeviceName, StringBuilder ^Device);

	//---------------------------
	// Initialization Functions
	//---------------------------
	[DllImport("CSmc.dll")] long SmcWInit(String^ DeviceName, short * DevId);
	[DllImport("CSmc.dll")] long SmcWExit(short DevId);
	[DllImport("CSmc.dll")] long SmcWGetErrorString(long ErrorCode, StringBuilder ^ErrorString);

	//---------------------------------------
	// Initial Parameters Setting Functions
	//---------------------------------------
	[DllImport("CSmc.dll")] long SmcWSetPulseType(short DevId, short AxisNo, short PulseMode, short DirTimer);
	[DllImport("CSmc.dll")] long SmcWGetPulseType(short DevId, short AxisNo, short * PulseMode, short * DirTimer);
	[DllImport("CSmc.dll")] long SmcWSetPulseDuty(short DevId, short AxisNo, short Duty);
	[DllImport("CSmc.dll")] long SmcWGetPulseDuty(short DevId, short AxisNo, short *Duty);
	[DllImport("CSmc.dll")] long SmcWSetEncType(short DevId, short AxisNo, short EncType);
	[DllImport("CSmc.dll")] long SmcWGetEncType(short DevId, short AxisNo, short * EncType);
	[DllImport("CSmc.dll")] long SmcWSetCtrlTypeOut(short DevId, short AxisNo, short CtrlOut1, short CtrlOut2, short CtrlOut3);
	[DllImport("CSmc.dll")] long SmcWGetCtrlTypeOut(short DevId, short AxisNo, short * CtrlOut1, short * CtrlOut2, short * CtrlOut3);
	[DllImport("CSmc.dll")] long SmcWSetCtrlTypeIn(short DevId, short AxisNo, short CtrlIn);
	[DllImport("CSmc.dll")] long SmcWGetCtrlTypeIn(short DevId, short AxisNo, short * CtrlIn);
	[DllImport("CSmc.dll")] long SmcWSetOrgLog(short DevId, short AxisNo, short OrgLog);
	[DllImport("CSmc.dll")] long SmcWGetOrgLog(short DevId, short AxisNo, short * OrgLog);
	[DllImport("CSmc.dll")] long SmcWSetCtrlInOutLog(short DevId, short AxisNo, short CtrlInOutLog);
	[DllImport("CSmc.dll")] long SmcWGetCtrlInOutLog(short DevId, short AxisNo, short * CtrlInOutLog);
	[DllImport("CSmc.dll")] long SmcWSetErcMode(short DevId, short AxisNo, short ErcMode);
	[DllImport("CSmc.dll")] long SmcWGetErcMode(short DevId, short AxisNo, short * ErcMode);
	[DllImport("CSmc.dll")] long SmcWSetErcAlmClearTime(short DevId, short AxisNo, short ErcTime, short ErcOffTimer, short AlmTime);
	[DllImport("CSmc.dll")] long SmcWGetErcAlmClearTime(short DevId, short AxisNo, short * ErcTime, short * ErcOffTimer, short * AlmTime);
	[DllImport("CSmc.dll")] long SmcWSetOrgMode(short DevId, short AxisNo, short LimitTurn, short OrgType, short EndDir, short ZCount);
	[DllImport("CSmc.dll")] long SmcWGetOrgMode(short DevId, short AxisNo, short * LimitTurn, short * OrgType, short * EndDir, short * ZCount);
	[DllImport("CSmc.dll")] long SmcWSetSAccelType(short DevId, short AxisNo, short SAccelType);
	[DllImport("CSmc.dll")] long SmcWGetSAccelType(short DevId, short AxisNo, short * SAccelType);
	[DllImport("CSmc.dll")] long SmcWSetInFilterType(short DevId, short AxisNo, short FilterType);
	[DllImport("CSmc.dll")] long SmcWGetInFilterType(short DevId, short AxisNo, short * FilterType);
	[DllImport("CSmc.dll")] long SmcWSetSDMode(short DevId, short AxisNo, short SDMode);
	[DllImport("CSmc.dll")] long SmcWGetSDMode(short DevId, short AxisNo, short * SDMode);
	[DllImport("CSmc.dll")] long SmcWSetCounterMode(short DevId, short AxisNo, short ClrCounterLtc, short LtcMode, short ClrCounterClr, short ClrMode);
	[DllImport("CSmc.dll")] long SmcWGetCounterMode(short DevId, short AxisNo, short * ClrCounterLtc, short * LtcMode, short * ClrCounterClr, short * ClrMode);
	[DllImport("CSmc.dll")] long SmcWSetSoftLimit(short DevId, short AxisNo, short PLimMode, short MLimMode, int PLimCount, int MLimCount);
	[DllImport("CSmc.dll")] long SmcWGetSoftLimit(short DevId, short AxisNo, short * PLimMode, short * MLimMode, int * PLimCount, int * MLimCount);
	[DllImport("CSmc.dll")] long SmcWSetInitParam(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWGetInitParam(short DevId, short AxisNo, short * InitParam);

	//------------------------------------
	// Basic Operation Setting Functions
	//------------------------------------
	[DllImport("CSmc.dll")] long SmcWSetReady(short DevId, short AxisNo, short MotionType, short StartDir);
	[DllImport("CSmc.dll")] long SmcWGetReady(short DevId, short AxisNo, short * MotionType, short * StartDir);
	[DllImport("CSmc.dll")] long SmcWSetResolveSpeed(short DevId, short AxisNo, double ResolveSpeed);
	[DllImport("CSmc.dll")] long SmcWGetResolveSpeed(short DevId, short AxisNo, double * ResolveSpeed);
	[DllImport("CSmc.dll")] long SmcWSetStartSpeed(short DevId, short AxisNo, double StartSpeed);
	[DllImport("CSmc.dll")] long SmcWGetStartSpeed(short DevId, short AxisNo, double * StartSpeed);
	[DllImport("CSmc.dll")] long SmcWSetTargetSpeed(short DevId, short AxisNo, double TargetSpeed);
	[DllImport("CSmc.dll")] long SmcWGetTargetSpeed(short DevId, short AxisNo, double * TargetSpeed);
	[DllImport("CSmc.dll")] long SmcWSetAccelTime(short DevId, short AxisNo, double AccelTime);
	[DllImport("CSmc.dll")] long SmcWGetAccelTime(short DevId, short AxisNo, double * AccelTime);
	[DllImport("CSmc.dll")] long SmcWSetDecelTime(short DevId, short AxisNo, double DecelTime);
	[DllImport("CSmc.dll")] long SmcWGetDecelTime(short DevId, short AxisNo, double * DecelTime);
	[DllImport("CSmc.dll")] long SmcWSetSSpeed(short DevId, short AxisNo, double SSpeed);
	[DllImport("CSmc.dll")] long SmcWGetSSpeed(short DevId, short AxisNo, double * SSpeed);
	[DllImport("CSmc.dll")] long SmcWSetStopPosition(short DevId, short AxisNo, short Coodinate, int StopPosition);
	[DllImport("CSmc.dll")] long SmcWGetStopPosition(short DevId, short AxisNo, short Coodinate, int * StopPosition);
	[DllImport("CSmc.dll")] long SmcWSetSync(short DevId, short SyncAxis, short SyncChip, short SyncBoard);
	[DllImport("CSmc.dll")] long SmcWGetSync(short DevId, short * SyncAxis, short * SyncChip, short * SyncBoard);
	[DllImport("CSmc.dll")] long SmcWSetZCountMotion(short DevId, short AxisNo, short ZMoveCount, short ZLog);
	[DllImport("CSmc.dll")] long SmcWGetZCountMotion(short DevId, short AxisNo, short * ZMoveCount, short * ZLog);

	//----------------------------------------
	//  Extended Operation Setting Functions 
	//----------------------------------------
	[DllImport("CSmc.dll")] long SmcWSetBankNumber(short DevId, short AxisNo, short BankNum);
	[DllImport("CSmc.dll")] long SmcWGetBankNumber(short DevId, short AxisNo, short * BankNum);
	[DllImport("CSmc.dll")] long SmcWSetBankReady(short DevId, short AxisNo, short MotionType);
	[DllImport("CSmc.dll")] long SmcWGetBankReady(short DevId, short AxisNo, short * MotionType);
	[DllImport("CSmc.dll")] long SmcWSetBankDistance(short DevId, short AxisNo, short BankNo, int StopPosition);
	[DllImport("CSmc.dll")] long SmcWGetBankDistance(short DevId, short AxisNo, short BankNo, int * StopPosition);
	[DllImport("CSmc.dll")] long SmcWSetBankResolveSpeed(short DevId, short AxisNo, short BankNo, double ResolveSpeed);
	[DllImport("CSmc.dll")] long SmcWGetBankResolveSpeed(short DevId, short AxisNo, short BankNo, double * ResolveSpeed);
	[DllImport("CSmc.dll")] long SmcWSetBankStartSpeed(short DevId, short AxisNo, short BankNo, double StartSpeed);
	[DllImport("CSmc.dll")] long SmcWGetBankStartSpeed(short DevId, short AxisNo, short BankNo, double * StartSpeed);
	[DllImport("CSmc.dll")] long SmcWSetBankTargetSpeed(short DevId, short AxisNo, short BankNo, double TargetSpeed);
	[DllImport("CSmc.dll")] long SmcWGetBankTargetSpeed(short DevId, short AxisNo, short BankNo, double * TargetSpeed);
	[DllImport("CSmc.dll")] long SmcWSetBankAccelTime(short DevId, short AxisNo, short BankNo, double AccelTime);
	[DllImport("CSmc.dll")] long SmcWGetBankAccelTime(short DevId, short AxisNo, short BankNo, double * AccelTime);
	[DllImport("CSmc.dll")] long SmcWSetBankDecelTime(short DevId, short AxisNo, short BankNo, double DecelTime);
	[DllImport("CSmc.dll")] long SmcWGetBankDecelTime(short DevId, short AxisNo, short BankNo, double * DecelTime);
	[DllImport("CSmc.dll")] long SmcWSetBankSSpeed(short DevId, short AxisNo, short BankNo, double SSpeed);
	[DllImport("CSmc.dll")] long SmcWGetBankSSpeed(short DevId, short AxisNo, short BankNo, double * SSpeed);
	[DllImport("CSmc.dll")] long SmcWSetBankInterpolation(short DevId, short AxisNo, short BankNo, short InterType, short InterAxis, short Reserved);
	[DllImport("CSmc.dll")] long SmcWGetBankInterpolation(short DevId, short AxisNo, short BankNo, short * InterType, short * InterAxis, short * Reserved);
	[DllImport("CSmc.dll")] long SmcWSetBankArcPoint(short DevId, short AxisNo, short BankNo, double ArcSpeed, int Center_X, int Center_Y, int End_X, int End_Y);
	[DllImport("CSmc.dll")] long SmcWGetBankArcPoint(short DevId, short AxisNo, short BankNo, double * ArcSpeed, int * Center_X, int * Center_Y, int * End_X, int * End_Y);
	[DllImport("CSmc.dll")] long SmcWSetBankArcParam(short DevId, short AxisNo, short BankNo, short ArcStrtDir, short AutoEndPointPull);
	[DllImport("CSmc.dll")] long SmcWGetBankArcParam(short DevId, short AxisNo, short BankNo, short * ArcStrtDir, short * AutoEndPointPull);
	[DllImport("CSmc.dll")] long SmcWSetBankContinuation(short DevId, short AxisNo, short BankNo, long ContType);
	[DllImport("CSmc.dll")] long SmcWGetBankContinuation(short DevId, short AxisNo, short BankNo, long *ContType);

	//-----------------------------------
	// Control Signal Setting Functions
	//-----------------------------------
	[DllImport("CSmc.dll")] long SmcWSetAlarmClear(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWSetLimitMask(short DevId, short AxisNo, short LimitMask, short LimitMaskEnable);
	[DllImport("CSmc.dll")] long SmcWGetLimitMask(short DevId, short AxisNo, short * LimitMask);
	[DllImport("CSmc.dll")] long SmcWSetDigitalOut(short DevId, short AxisNo, short OutData, short OutDataEnable);
	[DllImport("CSmc.dll")] long SmcWGetDigitalOut(short DevId, short AxisNo, short * OutData);
	[DllImport("CSmc.dll")] long SmcWGetDigitalIn(short DevId, short AxisNo, short * InData);
	[DllImport("CSmc.dll")] long SmcWSetHoldOff(short DevId, short AxisNo, short HoldOff);
	[DllImport("CSmc.dll")] long SmcWGetHoldOff(short DevId, short AxisNo, short * HoldOff);
	[DllImport("CSmc.dll")] long SmcWSetErcOut(short DevId, short AxisNo, short ErcOn);
	[DllImport("CSmc.dll")] long SmcWGetAlarmCode(short DevId, short AxisNo, short * AlarmCode);

	//----------------------------------
	// Operation Status Read Functions
	//----------------------------------
	[DllImport("CSmc.dll")] long SmcWSetOutPulse(short DevId, short AxisNo, int OutPulse);
	[DllImport("CSmc.dll")] long SmcWGetOutPulse(short DevId, short AxisNo, int * OutPulse);
	[DllImport("CSmc.dll")] long SmcWSetCountPulse(short DevId, short AxisNo, int CountPulse);
	[DllImport("CSmc.dll")] long SmcWGetCountPulse(short DevId, short AxisNo, int * CountPulse);
	[DllImport("CSmc.dll")] long SmcWGetPulseStatus(short DevId, short AxisNo, short * PulseSts);
	[DllImport("CSmc.dll")] long SmcWGetMoveStatus(short DevId, short AxisNo, short * MoveSts);
	[DllImport("CSmc.dll")] long SmcWGetStopStatus(short DevId, short AxisNo, short * StopSts);
	[DllImport("CSmc.dll")] long SmcWGetLimitStatus(short DevId, short AxisNo, short * LimitSts);
	[DllImport("CSmc.dll")] long SmcWGetLatchOutPulse(short DevId, short AxisNo, int * OutPulse);
	[DllImport("CSmc.dll")] long SmcWGetLatchCountPulse(short DevId, short AxisNo, int * CountPulse);
	[DllImport("CSmc.dll")] long SmcWGetBankNo(short DevId, short AxisNo, short * BankNo);
	[DllImport("CSmc.dll")] long SmcWGetMoveSpeed(short DevId, short AxisNo, double *MoveSpeed);
	[DllImport("CSmc.dll")] long SmcWGetZCount(short DevId, short AxisNo, short *MoveZCount);
	[DllImport("CSmc.dll")] long SmcWGetCtrlInOutStatus(short DevId, short AxisNo, short *CtrlSts);

	//-----------------------------
	// Motor Operation Functions
	//-----------------------------
	[DllImport("CSmc.dll")] long SmcWMotionStart(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWMotionStop(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWMotionDecStop(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWMotionChange(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWSetMotionChangeReady(short DevId, short AxisNo, short ChangeType);
	[DllImport("CSmc.dll")] long SmcWGetMotionChangeReady(short DevId, short AxisNo, short * ChangeType);
	[DllImport("CSmc.dll")] long SmcWSyncMotionStart(short DevId, short AxisNo);

	//------------------
	// Event Functions
	//------------------
	[DllImport("CSmc.dll")] long SmcWStopEvent(short DevId, short AxisNo, int hMsgWnd, short EventMode);
	[DllImport("CSmc.dll")] long SmcWBankEvent(short DevId, short AxisNo, int hMsgWnd, short EventMode, short BankNo);
	[DllImport("CSmc.dll")] long SmcWCountEvent(short DevId, short AxisNo, int hMsgWnd, short EventMode, short CountType, int Count);
	[DllImport("CSmc.dll")] long SmcWIrqEvent(short DevId, short AxisNo, int hMsgWnd, short EventMode, short EventType);
	
	//------------------
	// FIFOLatch Functions
	//------------------
	[DllImport("CSmc.dll")] long SmcWResetLatchFIFO(short DevId);
	[DllImport("CSmc.dll")] long SmcWSetFIFOLatchSrc(short DevId, short AxisNo, short LatchAxisNo, short Enable);
	[DllImport("CSmc.dll")] long SmcWGetFIFOLatchSrc(short DevId, short AxisNo, short * LatchAxisNo, short * Enable);
	[DllImport("CSmc.dll")] long SmcWGetLatchDataFromBuffer(short DevId, short BufferNo, short * AxisCounterNo, short * LatchDataCnt, int * LatchDataTable);
	[DllImport("CSmc.dll")] long SmcWGetLatchFIFOLength(short DevId, short AxisNo, short * length);
	[DllImport("CSmc.dll")] long SmcWGetLatchDataFromBufferEx(short DevId, short BufferNo, short * AxisCounterNo, short * LatchDataCnt, int * LatchDataTable, short * UpCnt, short * DownCnt);
	[DllImport("CSmc.dll")] long SmcWResetAxisLatchFIFO( short DevId, short AxisBitNo, short Reserved);
	[DllImport("CSmc.dll")] long SmcWResetFIFOLatchSrc( short DevId, short AxisNo);

	//------------------
	// TriggerOut Functions
	//------------------
	[DllImport("CSmc.dll")] long SmcWSetTrgOutCPWidth(short DevId, short AxisNo, short Width);
	[DllImport("CSmc.dll")] long SmcWGetTrgOutCPWidth(short DevId, short AxisNo, short * Width);
	[DllImport("CSmc.dll")] long SmcWSetTrgOutCPDelay(short DevId, short AxisNo, short DelayTime);
	[DllImport("CSmc.dll")] long SmcWGetTrgOutCPDelay(short DevId, short AxisNo, short * DelayTime);
	[DllImport("CSmc.dll")] long SmcWSetTrgOutData(short DevId, short FifoNo, short CntType, short OutAxisEnable, int FifoData);
	[DllImport("CSmc.dll")] long SmcWTrgOutEvent(short DevId, int hMsgWnd, short EventMode, short EventType);
	[DllImport("CSmc.dll")] long SmcWGetTrgOutStatus(short DevId, short * TrgOutSts, short * TrgOutErrSts);
	[DllImport("CSmc.dll")] long SmcWResetTrgOutStatus(short DevId, short EnableStsReset, short EnableErrStsReset, short * TrgOutSts, short * TrgOutErrSts);
	[DllImport("CSmc.dll")] long SmcWGetTrgOutDataRemainNum(short DevId, short FifoNo, int * DataNum);
	[DllImport("CSmc.dll")] long SmcWResetTrgOutFIFO(short DevId, short FifoBitNo);
	[DllImport("CSmc.dll")] long SmcWSetTrgOutStart(short DevId);
	[DllImport("CSmc.dll")] long SmcWSetTrgOutStop(short DevId);
	[DllImport("CSmc.dll")] long SmcWSetTrgOutAxis(short DevId, short FifoNo, short CmpAxis, short OutAxis);
	[DllImport("CSmc.dll")] long SmcWGetTrgOutAxis(short DevId, short FifoNo, short * CmpAxis, short * OutAxis);
	[DllImport("CSmc.dll")] long SmcWResetTrgOutAxis(short DevId, short FifoBitNo);

	//------------------
	// Manual Pulser Functions
	//------------------
	[DllImport("CSmc.dll")] long SmcWSetPulserType(short DevId, short AxisNo, short InputType, short PulserDir);
	[DllImport("CSmc.dll")] long SmcWGetPulserType(short DevId, short AxisNo, short * InputType, short * PulserDir);
	[DllImport("CSmc.dll")] long SmcWSetPulserParam(short DevId, short AxisNo, double SpeedLimit, int Distance);
	[DllImport("CSmc.dll")] long SmcWGetPulserParam(short DevId, short AxisNo, double * SpeedLimit, int * Distance);
	[DllImport("CSmc.dll")] long SmcWSetPulserRatio(short DevId, short AxisNo, short Magnification, short Division);
	[DllImport("CSmc.dll")] long SmcWGetPulserRatio(short DevId, short AxisNo, short * Magnification, short * Division);
	[DllImport("CSmc.dll")] long SmcWSetPulserReady(short DevId, short AxisNo, short PulserMode);
	[DllImport("CSmc.dll")] long SmcWGetPulserReady(short DevId, short AxisNo, short * PulserMode);
	[DllImport("CSmc.dll")] long SmcWStartPulser(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWStopPulser(short DevId, short AxisNo);
	[DllImport("CSmc.dll")] long SmcWSetPulserLine(short DevId, short AxisNo, short InterAxis);
	[DllImport("CSmc.dll")] long SmcWGetPulserLine(short DevId, short AxisNo, short * InterAxis);
	[DllImport("CSmc.dll")] long SmcWSetPulserArc(short DevId, short AxisNo, short InterAxis, int Center_X, int Center_Y, int End_X, int End_Y, double ArcSpeedLimit, short ArcStrtDir);
	[DllImport("CSmc.dll")] long SmcWGetPulserArc(short DevId, short AxisNo, short * InterAxis, int * Center_X, int * Center_Y, int * End_X, int * End_Y, double * ArcSpeedLimit, short * ArcStrtDir);
}
