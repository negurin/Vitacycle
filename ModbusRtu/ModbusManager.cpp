#include <msclr/marshal_cppstd.h>

#include "ModbusManager.h"
#include "VtcData.h"

using namespace msclr::interop;

ModbusManager::ModbusManager() : rtu_(nullptr), isPollingActive_(false), pollIntervalMs_(DefaultPollIntervalMs)
{
	rtu_ = new ModbusRTU();
	syncLock_ = gcnew Object();
	commands = gcnew List<Command^>();

	InitCmdTable();
}

ModbusManager::~ModbusManager()
{
	this->!ModbusManager();
}

ModbusManager::!ModbusManager()
{
	StopPolling();
	delete rtu_;
	rtu_ = nullptr;
	commands->Clear();
}

void ModbusManager::InitCmdTable()
{
	// Commands table: CommandId, Enabled, SlaveId, FunctionId, StartAddr, Quant, Data
	commands->Add(gcnew Command(WriteBuaValve1Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaValve1Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaValve2Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaValve2Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaValve3Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaValve3Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaValve4Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaValve4Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaPump1Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaPump1Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaPump2Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaPump2Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaPump3Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaPump3Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaPump4Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaPump4Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaPump5Cmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaPump5Cmd, 1, 0));
	commands->Add(gcnew Command(WriteBuaPipelineCmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaPipeline, 1, 0));
	commands->Add(gcnew Command(WriteBuaHiThresholdCmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaCondHi, 1, 0));
	commands->Add(gcnew Command(WriteBuaLoThresholdCmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaCondLo, 1, 0));
	commands->Add(gcnew Command(WriteBuaDelayImpCmd, false, BuaData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::buaDelayImp, 1, 0));
	commands->Add(gcnew Command(ReadBuaRegsCmd, true, BuaData::ModuleAddress, rtu_->FuncReadHoldingRegisters, 1, 14, 0));

	// Commands table: CommandId, Enabled, SlaveId, FunctionId, StartAddr, Quant, Data
	int cmdCnt = commands->Count;
	int adr = 1;

	for (int i = commands->Count; i < cmdCnt + 12; i++)
		commands->Add(gcnew Command(i, false, adr++, rtu_->FuncWriteMultipleRegisters, 11, 1, 0));

	cmdCnt = commands->Count;
	adr = 1;

	for (int i = commands->Count; i < cmdCnt + 12; i++)
		commands->Add(gcnew Command(i, false, adr++, rtu_->FuncWriteMultipleRegisters, 12, 1, 0));

	cmdCnt = commands->Count;
	adr = 1;

	for (int i = commands->Count; i < cmdCnt + 12; i++)
		commands->Add(gcnew Command(i, false, adr++, rtu_->FuncWriteMultipleRegisters, 13, 1, 0));

	commands->Add(gcnew Command(ReadLightCmd, true, 1, rtu_->FuncReadHoldingRegisters, 1, 5, 0));

	// Commands table: CommandId, Enabled, SlaveId, FunctionId, StartAddr, Quant, Data
	commands->Add(gcnew Command(WriteRootPump1Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsPump1Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootPump2Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsPump2Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootPump3Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsPump3Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootPump4Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsPump4Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootPump5Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsPump5Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootPump6Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsPump6Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootValve1Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsValv1Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootValve2Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsValv2Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootValve3Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsValv3Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootValve4Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsValv4Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootValve5Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsValv5Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootValve6Cmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsValv6Cmd, 1, 0));
	commands->Add(gcnew Command(WriteRootResetCmd, false, RootsData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::rootsResetCmd, 1, 0));
	commands->Add(gcnew Command(ReadRootCmd, true, RootsData::ModuleAddress, rtu_->FuncReadHoldingRegisters, 20, 21, 0));
	commands->Add(gcnew Command(ReadRootDebugCmd, true, RootsData::ModuleAddress, rtu_->FuncReadHoldingRegisters, 68, 7, 0)); // DEBUG: For debug out only...

	// Commands table: CommandId, Enabled, SlaveId, FunctionId, StartAddr, Quant, Data
	commands->Add(gcnew Command(WriteAirFilterFanBlowerCmd, false, AirFilterData::ModuleAddress, rtu_->FuncWriteMultipleRegisters, VtcRegisters::AirFilterFanBlowerCmd, 1, 0));
	commands->Add(gcnew Command(ReadAirFilterCmd, true, AirFilterData::ModuleAddress, rtu_->FuncReadHoldingRegisters, 1, 3, 0));

	// Commands table: CommandId, Enabled, SlaveId, FunctionId, StartAddr, Quant, Data
	commands->Add(gcnew Command(ReadMkVmCmd, true, MkVmData::ModuleAddress, rtu_->FuncReadHoldingRegisters, 1, 2, 0));

	MaxCmdNum = commands->Count;
}

bool ModbusManager::Initialize(String^ portName, int baudRate, BYTE parity, BYTE byteSize, BYTE stopBits)
{
	marshal_context ctx;
	std::string stdPortName = ctx.marshal_as<std::string>(portName);
	return rtu_->OpenPort(stdPortName, baudRate, parity, byteSize, stopBits);
}

void ModbusManager::StartPolling(int intervalMs)
{
	if (isPollingActive_)
		return;

	pollIntervalMs_ = intervalMs;
	isPollingActive_ = true;

	pollingThread_ = gcnew Thread(gcnew ThreadStart(this, &ModbusManager::PollingWorker));
	pollingThread_->IsBackground = true;
	pollingThread_->Start();
}

void ModbusManager::StopPolling()
{
	isPollingActive_ = false;

	if (pollingThread_ != nullptr && pollingThread_->IsAlive)
	{
		pollingThread_->Join(2000);

		if (pollingThread_->IsAlive)
			pollingThread_->Abort();

		rtu_->ClosePort();

		pollingThread_ = nullptr;
	}
}

bool ModbusManager::IsPollingActive()
{
	return isPollingActive_;
}

//
bool ModbusManager::IsValidCmdNum(int num)
{
	return (num >= 0) && (num < MaxCmdNum);
}

int ModbusManager::ValidateCmdNum(int num)
{
	return IsValidCmdNum(num) ? num : 0;
}

int ModbusManager::NextCmdNum(int num)
{
	int i = 0;

	while (i < MaxCmdNum)
	{
		num = ValidateCmdNum(num + 1);

		if (commands[num]->Enabled)
		{
			break;
		}

		i++;
	}

	return num;
}

int ModbusManager::NextWriteCmdNum(int num)
{
	int i = 0;

	while (i < MaxCmdNum)
	{
		num = ValidateCmdNum(num + 1);

		if (commands[num]->Enabled && commands[num]->FuncId == ModbusRTU::FuncWriteMultipleRegisters)
			break;

		i++;
	}

	return NextCmdNum(num);
}

void ModbusManager::PollingWorker()
{
	Stopwatch^ sw = Stopwatch::StartNew();
	long long nextPollMs = 0;

	while (isPollingActive_)
	{
		try
		{
			if (commands == nullptr || commands->Count == 0)
			{
				Thread::Sleep(100);
				continue;
			}

			long long now = sw->ElapsedMilliseconds;

			if (now < nextPollMs)
			{
				int wait = (int)Math::Min(100LL, nextPollMs - now);
				Thread::Sleep(wait);
				continue;
			}

			Command^ cmd = nullptr;

			cmdNumber = ValidateCmdNum(cmdNumber);

			if (!commands[cmdNumber]->Enabled)
			{
				cmdNumber = NextCmdNum(cmdNumber);
			}

			cmd = commands[cmdNumber];

			if (cmd->Enabled)
			{
				if (cmd->FuncId == ModbusRTU::FuncReadHoldingRegisters)
				{
					std::vector<uint16_t> values;

					if (ReadRegisters(cmd->SlaveId, cmd->RegAddr, cmd->NumRegs, values))
					{
						for (size_t i = 0; i < values.size(); i++)
						{
							UpdateValue(cmd->SlaveId, cmd->RegAddr + i, values[i].ToString());
						}
					}

					cmdNumber = NextCmdNum(cmdNumber);
					nextPollMs = sw->ElapsedMilliseconds + pollIntervalMs_;
				}
				else if (cmd->FuncId == ModbusRTU::FuncWriteMultipleRegisters)
				{
					cli::array<uint16_t>^ values = gcnew cli::array<uint16_t>(1);

					values[0] = cmd->Value;

					bool isOk = WriteMultipleRegisters(cmd->SlaveId, cmd->RegAddr, values);

					if (isOk)
					{
						cmd->Enabled = false;
						cmd->AttemptCount = 0;
					}
					else
					{
						if (cmd->AttemptCount < MaxAttempts)
							cmd->AttemptCount++;
						else
						{
							cmd->Enabled = false;
							cmd->AttemptCount = 0;
						}
					}

					cmdNumber = NextCmdNum(cmdNumber);
					nextPollMs = sw->ElapsedMilliseconds + DelayOnWrite; // delayOnWriteMs_;
				}
			}
		}
		catch (Exception^ ex)
		{
			Log("PollingWorker exception: " + ex->Message);
			nextPollMs = sw->ElapsedMilliseconds + pollIntervalMs_;
		}
	}
}

bool ModbusManager::ReadRegister(uint16_t regAddr, uint16_t% value)
{
	Monitor::TryEnter(syncLock_);

	try
	{
		std::vector<uint16_t> values;
		bool ok = rtu_->ReadHoldingRegisters(1, regAddr, 1, values);

		if (ok && values.size() == 1)
		{
			value = values[0];
			return true;
		}

		return false;
	}
	finally
	{
		Monitor::Exit(syncLock_);
	}
}

bool ModbusManager::ReadRegisters(uint8_t slaveId, uint16_t regAddr, uint16_t numRegs, std::vector<uint16_t>% values)
{
	Monitor::TryEnter(syncLock_);
	std::vector<uint16_t> registers;

	try
	{
		bool ok = rtu_->ReadHoldingRegisters(slaveId, regAddr, numRegs, registers);

		if (ok && registers.size() >= numRegs)
		{
			values = registers;
			return true;
		}

		return false;
	}
	finally
	{
		registers.clear();
		Monitor::Exit(syncLock_);
	}
}

bool ModbusManager::WriteRegister(uint16_t regAddr, uint16_t value)
{
	Monitor::TryEnter(syncLock_);

	try
	{
		return rtu_->WriteSingleRegister(1, regAddr, value);
	}
	finally
	{
		Monitor::Exit(syncLock_);
	}
}

bool ModbusManager::WriteMultipleRegisters(uint8_t slaveId, uint16_t startAddr, cli::array<uint16_t>^ values)
{
	Monitor::TryEnter(syncLock_);
	std::vector<uint16_t> nativeValues;

	try
	{
		for each (uint16_t v in values)
			nativeValues.push_back(v);

		return rtu_->WriteMultipleRegisters(slaveId, startAddr, nativeValues);
	}
	finally
	{
		nativeValues.clear();
		Monitor::Exit(syncLock_);
	}
}

void ModbusManager::DisablePollingExceptOf(int num)
{
	if (isPollingActive_)
	{
		for (int i = 0; i < MaxCmdNum; i++)
		{
			commands[i]->Enabled = false;
		}

		commands[num]->Enabled = true;
	}
}

void ModbusManager::EnableAllReadCommands()
{
	if (isPollingActive_)
	{
		for (int i = 0; i < MaxCmdNum; i++)
		{
			if (commands[i]->FuncId == ModbusRTU::FuncReadHoldingRegisters)
			{
				commands[i]->Enabled = true;
			}
		}
	}
}

void ModbusManager::Log(String^ message)
{
	OnLog(message);
}

void ModbusManager::UpdateValue(uint8_t id, int parId, String^ value)
{
	OnValueRead(id, parId, value);
}
