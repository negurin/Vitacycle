#pragma once

#include <string>
#include "Modbus.h"
#include "LogDelegate.h"

using namespace System;
using namespace System::Threading;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;

public delegate void UpdateValueDelegate(uint8_t id, int parId, String^ value);

ref class ModbusManager;
ref class Command;

public ref class ModbusManager
{
public:
	ModbusManager();
	~ModbusManager();
	!ModbusManager();

	bool Initialize(String^ portName, int baudRate, BYTE parity, BYTE byteSize, BYTE stopBits);

private:
	void InitCmdTable();

	bool IsValidCmdNum(int num);
	int ValidateCmdNum(int num);
	int NextCmdNum(int num);
	int NextWriteCmdNum(int num);

public:
	void StartPolling(int intervalMs);
	void StopPolling();

	bool ReadRegister(uint16_t regAddr, uint16_t% value);
	bool ReadRegisters(uint8_t slaveId, uint16_t regAddr, uint16_t numRegs, std::vector<uint16_t>% values);

	bool WriteRegister(uint16_t regAddr, uint16_t value);
	bool WriteMultipleRegisters(uint8_t slaveId, uint16_t startAddr, cli::array<uint16_t>^ values);

	event UpdateValueDelegate^ OnValueRead;
	event LogDelegate^ OnLog;

	bool IsPollingActive();

	void DisablePollingExceptOf(int num);
	void EnableAllReadCommands();

private:
	ModbusRTU* rtu_;

	volatile bool isPollingActive_;
	int pollIntervalMs_;
	Thread^ pollingThread_;
	Object^ syncLock_;

	void PollingWorker();

	void Log(String^ message);
	void UpdateValue(uint8_t id, int parId, String^ value);

public:
	List<Command^>^ commands;

	static int cmdNumber = 0;

	// Humidity and aeration unit (¡”¿)
	static const int WriteBuaValve1Cmd = 0;
	static const int WriteBuaValve2Cmd = 1;
	static const int WriteBuaValve3Cmd = 2;
	static const int WriteBuaValve4Cmd = 3;
	static const int WriteBuaPump1Cmd = 4;
	static const int WriteBuaPump2Cmd = 5;
	static const int WriteBuaPump3Cmd = 6;
	static const int WriteBuaPump4Cmd = 7;
	static const int WriteBuaPump5Cmd = 8;
	static const int WriteBuaPipelineCmd = 9;
	static const int WriteBuaHiThresholdCmd = 10;
	static const int WriteBuaLoThresholdCmd = 11;
	static const int WriteBuaDelayImpCmd = 12;
	static const int ReadBuaRegsCmd = 13;

	// Light and fan unit (Œ—¬)
	static const int WriteWhiteLight1Cmd = 14;
	static const int WriteWhiteLight2Cmd = 15;
	static const int WriteWhiteLight3Cmd = 16;
	static const int WriteWhiteLight4Cmd = 17;
	static const int WriteWhiteLight5Cmd = 18;
	static const int WriteWhiteLight6Cmd = 19;
	static const int WriteWhiteLight7Cmd = 10;
	static const int WriteWhiteLight8Cmd = 21;
	static const int WriteWhiteLight9Cmd = 22;
	static const int WriteWhiteLight10Cmd = 23;
	static const int WriteWhiteLight11Cmd = 24;
	static const int WriteWhiteLight12Cmd = 25;
	static const int WriteRedLight1Cmd = 26;
	static const int WriteRedLight2Cmd = 27;
	static const int WriteRedLight3Cmd = 28;
	static const int WriteRedLight4Cmd = 29;
	static const int WriteRedLight5Cmd = 20;
	static const int WriteRedLight6Cmd = 31;
	static const int WriteRedLight7Cmd = 32;
	static const int WriteRedLight8Cmd = 33;
	static const int WriteRedLight9Cmd = 34;
	static const int WriteRedLight10Cmd = 35;
	static const int WriteRedLight11Cmd = 36;
	static const int WriteRedLight12Cmd = 37;
	static const int WriteFanBlow1Cmd = 38;
	static const int WriteFanBlow2Cmd = 39;
	static const int WriteFanBlow3Cmd = 30;
	static const int WriteFanBlow4Cmd = 41;
	static const int WriteFanBlow5Cmd = 42;
	static const int WriteFanBlow6Cmd = 43;
	static const int WriteFanBlow7Cmd = 44;
	static const int WriteFanBlow8Cmd = 45;
	static const int WriteFanBlow9Cmd = 46;
	static const int WriteFanBlow10Cmd = 47;
	static const int WriteFanBlow11Cmd = 48;
	static const int WriteFanBlow12Cmd = 49;
	static const int ReadLightCmd = 50;

	// Roots modules unit (¡ Ã)
	static const int WriteRootPump1Cmd = 51;
	static const int WriteRootPump2Cmd = 52;
	static const int WriteRootPump3Cmd = 53;
	static const int WriteRootPump4Cmd = 54;
	static const int WriteRootPump5Cmd = 55;
	static const int WriteRootPump6Cmd = 56;
	static const int WriteRootValve1Cmd = 57;
	static const int WriteRootValve2Cmd = 58;
	static const int WriteRootValve3Cmd = 59;
	static const int WriteRootValve4Cmd = 60;
	static const int WriteRootValve5Cmd = 61;
	static const int WriteRootValve6Cmd = 62;
	static const int WriteRootResetCmd = 63;
	static const int ReadRootCmd = 64;
	static const int ReadRootDebugCmd = 65;

	// Air filter unit (¬‘)
	static const int WriteAirFilterFanBlowerCmd = 66;
	static const int ReadAirFilterCmd = 67;

	// Vegetation module microcontroller unit (Ã  ¬Ã)
	static const int ReadMkVmCmd = 68;

private:
	static const int DefaultPollIntervalMs = 1000; // DefaultPollIntervalMs_
	static const int DelayOnStart = 1000; // DelayOnStartMs_
	static const int DelayOnWrite = 10; // DelayOnWriteMs_
	static const int MaxAttempts = 3;

	static int MaxCmdNum;
};

public ref class Command
{
public:
	Command(uint8_t cmdNum, bool enabled, uint8_t slaveId, uint8_t funcId, uint16_t regAddr, uint16_t numRegs, uint16_t value)
	{
		CmdNumber = cmdNum;
		Enabled = enabled;
		SlaveId = slaveId;
		FuncId = funcId;
		RegAddr = regAddr;
		NumRegs = numRegs;
		Value = value;
		AttemptCount = 0;
	}

public:
	uint8_t CmdNumber;
	bool Enabled;
	uint8_t SlaveId;
	uint8_t FuncId;
	uint16_t RegAddr;
	uint16_t NumRegs;
	uint16_t Value;
	int AttemptCount;
};

public ref class VtcRegisters
{
public:
	// BUA State Registers
	static const int buaCond = 1;
	static const int buaPres1 = 2;
	static const int buaPres2 = 3;
	static const int buaValve1Stt = 4;
	static const int buaValve2Stt = 5;
	static const int buaValve3Stt = 6;
	static const int buaValve4Stt = 7;
	static const int buaPump1Stt = 8;
	static const int buaPump2Stt = 9;
	static const int buaPump3Stt = 10;
	static const int buaPump4Stt = 11;
	static const int buaPump5Stt = 12;
	static const int buaPipelineStt = 13;
	// BUA Control Registers
	static const int buaValve1Cmd = 21;
	static const int buaValve2Cmd = 22;
	static const int buaValve3Cmd = 23;
	static const int buaValve4Cmd = 24;
	static const int buaPump1Cmd = 25;
	static const int buaPump2Cmd = 26;
	static const int buaPump3Cmd = 27;
	static const int buaPump4Cmd = 28;
	static const int buaPump5Cmd = 29;
	static const int buaPump3Imp = 30;
	static const int buaCondHi = 31;
	static const int buaCondLo = 32;
	static const int buaPipeline = 33;
	static const int buaDelayImp = 34;

public:
	// ROOTS State Registers
	static const int rootsPress1 = 20;
	static const int rootsValv1Stt = 21;
	static const int rootsPump1Stt = 22;
	static const int rootsPress2 = 23;
	static const int rootsValv2Stt = 24;
	static const int rootsPump2Stt = 25;
	static const int rootsPress3 = 26;
	static const int rootsValv3Stt = 27;
	static const int rootsPump3Stt = 28;
	static const int rootsPress4 = 29;
	static const int rootsValv4Stt = 30;
	static const int rootsPump4Stt = 31;
	static const int rootsPress5 = 32;
	static const int rootsValv5Stt = 33;
	static const int rootsPump5Stt = 34;
	static const int rootsPress6 = 35;
	static const int rootsValv6Stt = 36;
	static const int rootsPump6Stt = 37;
	static const int rootsXCoord = 38;
	static const int rootsYCoord = 39;
	static const int rootsZCoord = 40;
	// ROOTS Control Registers
	static const int rootsValv1Cmd = 51;
	static const int rootsPump1Cmd = 52;
	static const int rootsValv2Cmd = 54;
	static const int rootsPump2Cmd = 55;
	static const int rootsValv3Cmd = 57;
	static const int rootsPump3Cmd = 58;
	static const int rootsValv4Cmd = 60;
	static const int rootsPump4Cmd = 61;
	static const int rootsValv5Cmd = 63;
	static const int rootsPump5Cmd = 64;
	static const int rootsValv6Cmd = 66;
	static const int rootsPump6Cmd = 67;
	static const int rootsResetCmd = 68;

	// AIR FILTER State Registers
	static const int AirFilterTemperature = 1;
	static const int AirFilterHumidity = 2;
	static const int AirFilterFanBlower = 3;
	// AIR FILTER Control Registers
	static const int AirFilterFanBlowerCmd = 10;

	// MK VM State Registers
	static const int MkVmTemperature = 1;
	static const int MkVmHumidity = 2;

public:
	// DEBUG: For debug out only...
	static const int DebugOutReg1 = 68;
	static const int DebugOutReg2 = 69;
	static const int DebugOutReg3 = 70;
	static const int DebugOutReg4 = 71;
	static const int DebugOutReg5 = 72;
	static const int DebugOutReg6 = 73;
	static const int DebugOutReg7 = 74;
};
